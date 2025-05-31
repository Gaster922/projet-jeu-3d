#include "GOMap.h"
#include "LoopEngine/GameObject/GO3DModel.h"
#include "LoopEngine/Global.h"
#include <fstream>
#include <algorithm>
#include "LoopEngine/Engine.h"
#include "GOMur.h"
#include "GOPlancher.h"
#include "GOCaseArrivee.h"
#include "GOCaseDepart.h"
#include "GOZombie.h"
#include "GOPatrouilleur.h"
#include "GOEclaireur.h"
#include "GOCourseur.h"
#include "GOTourette.h"
#include <random>

using namespace LE;

GOMap::GOMap(const std::string& InMapFileName, const std::string& InLevelName)
    : GOComposite("Map_" + InLevelName),
    _FilePathToLoad(InMapFileName),
    _LevelName(InLevelName)
{
}

GOMap::~GOMap()
{
    Unload();
}

void GOMap::Load()
{
    LoadLevelFromFile();
    Create3DLevel();
    GOComposite::Load();
}

void GOMap::Unload()
{
    GOComposite::Unload();
    _levelData.clear();
}

void GOMap::LoadLevelFromFile()
{
    std::ifstream file(_FilePathToLoad);
    if (!file.is_open())
    {
        LOG("Erreur : impossible d'ouvrir le fichier de niveau : " + _FilePathToLoad, TLevel::eERROR);
        return;
    }

    _levelData.clear();
    std::string line;
    while (std::getline(file, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
        if (line.empty()) continue;

        if (!_levelData.empty() && line.size() != _levelData[0].size()) {
            LOG("Erreur : lignes de largeur incoh�rente dans le niveau (" + std::to_string(line.size()) + " au lieu de " + std::to_string(_levelData[0].size()) + ")", TLevel::eERROR);
            return;
        }

        _levelData.push_back(line);
    }

    _height = static_cast<int>(_levelData.size());
    _width = (_height > 0) ? static_cast<int>(_levelData[0].size()) : 0;

    if (_width == 0 || _height == 0) {
        LOG("Erreur : le fichier de niveau est vide ou invalide (" + std::to_string(_width) + "x" + std::to_string(_height) + ")", TLevel::eERROR);
        return;
    }

    bool playerStartFound = false;

    for (int z = 0; z < _height; z++)
    {
        for (int x = 0; x < _width; x++)
        {
            char tile = _levelData[z][x];
            if (tile == 's')
            {
                _playerStartPosition = GridToWorldPosition(x, z);
                playerStartFound = true;
            }
            else if (tile == 'f')
            {
                _exitPositions.push_back(GridToWorldPosition(x, z));
            }
        }
    }

    if (!playerStartFound) {
        LOG("Attention : aucune position de d�part 's' trouv�e dans la carte !", TLevel::eWARNING);
    }

    LOG("Carte charg�e avec succ�s : " + std::to_string(_width) + "x" + std::to_string(_height), TLevel::eINFO);
}


void GOMap::Create3DLevel()
{
    if (_levelData.empty()) return;

    for (int z = 0; z < _height; z++)
    {
        for (int x = 0; x < _width; x++)
        {
            char tile = _levelData[z][x];

            switch (tile)
            {
            case '.': 
                CreateFloorTile(x, z);
                break;

            case '=': 
                CreateWallTile(x, z);
                CreateFloorTile(x, z);
                break;

            case 's': 
                CreateStartTile(x, z);
				_Player = AddNew<GOPlayer>(GridToWorldPosition(x, z));
				_Player->SetRotationAngle(90.0f);
                CreateFloorTile(x, z);
                break;

            case 'f': 
                CreateExitTile(x, z);
                CreateFloorTile(x, z);
                break;

            case 'd': 
            case 'g': 
                CreateCourseurTile(x, z);
                CreateFloorTile(x, z);
                break;

            case 'h': 
            case 'v': 
                CreatePatrouilleurTile(x, z);
                CreateFloorTile(x, z);
                break;

			      case 'i': 
            case 'l': 
			      case 'k': 
            case 'j': 
                CreateEclaireurTile(x, z);
                CreateFloorTile(x, z);
                break;
                
            case '+':
                CreateTouretteTile(x, z, false);
                CreateFloorTile(x, z);
                break;
            case '-': 
                CreateTouretteTile(x, z, true);
                CreateFloorTile(x, z);
                break;
                
            case 'z': 
                CreateZombieTile(x, z);
                CreateFloorTile(x, z);
                break;

            default:
                CreateFloorTile(x, z);
                break;
            }
        }
    }

    LOG("Création du niveau 3D termin�e.", TLevel::eINFO);
}

void GOMap::CreateFloorTile(int x, int z)
{
    std::string name = "Floor_" + std::to_string(x) + "_" + std::to_string(z);
    auto floor = AddNew<GOPlancher>(GridToWorldPosition(x, z));
    floor->SetPosition3D(GridToWorldPosition(x, z));
    floor->SetScale({ 0.5f, 0.5f, 0.5f });
    floor->SetName(name);
    _tileMap[name] = floor; // Enregistrement dans la map
}

void GOMap::CreateWallTile(int x, int z)
{
    std::string name = "Wall_" + std::to_string(x) + "_" + std::to_string(z);
    auto wall = AddNew<GOMur>(GridToWorldPosition(x, z));

    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    wall->SetPosition3D(pos);
    wall->SetScale({ 1.f, 1.0f, 1.0f });
    wall->SetName(name);
    _tileMap[name] = wall; // Enregistrement dans la map

    // Logique d'orientation des murs
    bool wallLeft = (x > 0) && (_levelData[z][x - 1] == '=');
    bool wallRight = (x < _width - 1) && (_levelData[z][x + 1] == '=');
    bool wallUp = (z > 0) && (_levelData[z - 1][x] == '=');
    bool wallDown = (z < _height - 1) && (_levelData[z + 1][x] == '=');

    if (wallUp || wallDown) {
        wall->SetRotationAngle(90.0f);
        wall->SetRotationAxis({ 0.0f, 90.0f, 0.0f });
    }
}

void GOMap::CreateStartTile(int x, int z)
{
    std::string name = "Start_" + std::to_string(x) + "_" + std::to_string(z);
    auto start = AddNew<GOCaseDepart>(GridToWorldPosition(x, z));
    start->SetPosition3D(GridToWorldPosition(x, z));
    start->SetScale({ 1.0f, 1.0f, 1.0f });
    start->SetName(name);
    _tileMap[name] = start;
}

void GOMap::CreateExitTile(int x, int z)
{
    std::string name = "Exit_" + std::to_string(x) + "_" + std::to_string(z);
    auto exit = AddNew<GOCaseArrivee>(GridToWorldPosition(x, z));
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    exit->SetPosition3D(pos);
    exit->SetScale({ 1.0f, 1.0f, 1.0f });
    exit->SetName(name);
    _tileMap[name] = exit;
}

void GOMap::CreateCourseurTile(int x, int z)
{
    std::string name = "Courseur_" + std::to_string(x) + "_" + std::to_string(z);
    auto courseur = AddNew<GOCourseur>(GridToWorldPosition(x, z));
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    courseur->SetPosition3D(pos);
    courseur->SetScale({ 2.0f, 2.0f, 2.0f });
    courseur->SetName(name);
    courseur->SetRotationAngle(GetRandomRotationAngle());
    courseur->SetMap(std::dynamic_pointer_cast<GOMap>(shared_from_this()));

   // _tileMap[name] = courseur;
    _Enemies.push_back(courseur);
}

void GOMap::CreatePatrouilleurTile(int x, int z)
{
    std::string name = "Patrouilleur_" + std::to_string(x) + "_" + std::to_string(z);
    auto patrouilleur = AddNew<GOPatrouilleur>(GridToWorldPosition(x, z));
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    patrouilleur->SetPosition3D(pos);
    patrouilleur->SetScale({ 1.0f, 1.0f, 1.0f });
    patrouilleur->SetName(name);
    float initialAngle = GetRandomPatrouilleurAngle();
    patrouilleur->SetRotationAngle(initialAngle);
    patrouilleur->SetMap(std::dynamic_pointer_cast<GOMap>(shared_from_this()));
    _Enemies.push_back(patrouilleur);
    CreateFloorTile(x, z);
}

void GOMap::CreateEclaireurTile(int x, int z)
{
    std::string name = "Eclaireur_" + std::to_string(x) + "_" + std::to_string(z);

    char direction = _levelData[z][x];


    auto eclaireur = AddNew<GOEclaireur>(GridToWorldPosition(x, z), direction);
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    eclaireur->SetPosition3D(pos);
    eclaireur->SetScale({ 0.1f, 0.1f, 0.1f });
    eclaireur->SetName(name);
    eclaireur->SetMap(std::dynamic_pointer_cast<GOMap>(shared_from_this()));


    char tileChar = _levelData[z][x];
    switch (tileChar) {
    case 'i': eclaireur->SetRotationAngle(0.0f); break;
    case 'l': eclaireur->SetRotationAngle(90.0f); break;
    case 'k': eclaireur->SetRotationAngle(180.0f); break;
    case 'j': eclaireur->SetRotationAngle(270.0f); break;
    }

   // _tileMap[name] = eclaireur;
    _Enemies.push_back(eclaireur);
}

void GOMap::CreateTouretteTile(int x, int z, bool turnClockWise)
{
    std::string name = "Tourette_" + std::to_string(x) + "_" + std::to_string(z);
    auto tourette = AddNew<GOTourette>(GridToWorldPosition(x, z), turnClockWise);
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    tourette->SetPosition3D(pos);
    tourette->SetScale({ 0.2f, 0.2f, 0.2f });
    tourette->SetName(name);
    tourette->SetRotationAxis({ 0.0f, 120.0f, 0.0f });
   // _tileMap[name] = tourette;
    _Enemies.push_back(tourette);

	tourette->SetMap(std::dynamic_pointer_cast<GOMap>(shared_from_this()));
}

void GOMap::CreateZombieTile(int x, int z)
{
    std::string name = "Zombie_" + std::to_string(x) + "_" + std::to_string(z);
    auto zombie = AddNew<GOZombie>(GridToWorldPosition(x, z));
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    zombie->SetPosition3D(pos);
    zombie->SetScale({ 1.0f, 1.0f, 1.0f });
    zombie->SetName(name);
    zombie->SetRotationAngle(GetRandomRotationAngle());

    zombie->SetMap(std::dynamic_pointer_cast<GOMap>(shared_from_this()));

   // _tileMap[name] = zombie;
    _Enemies.push_back(zombie);
}

Vector3 GOMap::GridToWorldPosition(int x, int z) const
{
    float offsetX = -_width / 2.0f + 0.5f;
    float offsetZ = -_height / 2.0f + 0.5f;

    return Vector3{ x + offsetX, 0.0f, z + offsetZ };
}

Vector2 LE::GOMap::WorldToGridPosition(const Vector3& position) const
{
    return Vector2{ position.x + _width / 2.0f - 0.5f, position.z + _height / 2.0f - 0.5f };
}

float GOMap::GetRandomRotationAngle() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 3);

    switch (dis(gen)) {
    case 0: return 0.0f;    // Nord
    case 1: return 90.0f;   // Est
    case 2: return 180.0f;  // Sud
    case 3: return 270.0f;  // Ouest
    default: return 0.0f;   
    }
}

float GOMap::GetRandomPatrouilleurAngle()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);

    if (dis(gen) == 0)
        return 0.0f;    // Nord
    else
        return 180.0f;  // Sud
}

std::shared_ptr<GO3DModel> GOMap::GetTileAt(int x, int z) const
{
    if (x < 0 || x >= _width || z < 0 || z >= _height)
        return nullptr;

    std::string key = "Floor_" + std::to_string(x) + "_" + std::to_string(z);
    auto it = _tileMap.find(key);
    if (it != _tileMap.end()) return it->second;

    key = "Start_" + std::to_string(x) + "_" + std::to_string(z);
    it = _tileMap.find(key);
    if (it != _tileMap.end()) return it->second;

    key = "Exit_" + std::to_string(x) + "_" + std::to_string(z);
    it = _tileMap.find(key);
    if (it != _tileMap.end()) return it->second;

    return nullptr;
}


void GOMap::HighlightMovableTiles() {
    if (!_Player) return;

    // 1. Marquer toutes les cases ennemies en rouge
    for (const auto& enemy : _Enemies) {
        Vector2 gridPos = WorldToGridPosition(enemy->GetPosition3D());
        int ex = static_cast<int>(gridPos.x);
        int ez = static_cast<int>(gridPos.y);

        auto tile = GetTileAt(ex, ez);
        if (tile) {
            tile->SetColor(RED);
        }

        // 2. Marquer les zones de laser des éclaireurs
        if (auto eclaireur = std::dynamic_pointer_cast<GOEclaireur>(enemy)) {
            if (eclaireur->ShouldFireLaser()) {
                auto laserTiles = eclaireur->GetLaserAffectedTiles();
                for (const auto& tilePos : laserTiles) {
                    Vector2 gridPos = WorldToGridPosition(tilePos);
                    auto tile = GetTileAt(gridPos);
                    if (tile) {
                        tile->SetColor(RED);
                    }
                }
            }
        }

        // 3. Marquer les zones de laser des tourelles (nouveau code)
        if (auto tourette = std::dynamic_pointer_cast<GOTourette>(enemy)) {
            if (tourette->ShouldFireLaser()) {
                auto laserTiles = tourette->GetLaserAffectedTiles();
                for (const auto& tilePos : laserTiles) {
                    Vector2 gridPos = WorldToGridPosition(tilePos);
                    auto tile = GetTileAt(gridPos);
                    if (tile) {
                        tile->SetColor(RED);
                    }
                }
            }
        }
    }

    // 4. Colorier les cases autour du joueur (déplacement possible)
    Vector2 playerGrid = WorldToGridPosition(_Player->GetPosition3D());
    int px = static_cast<int>(playerGrid.x);
    int pz = static_cast<int>(playerGrid.y);

    std::vector<std::pair<int, int>> directions = {
        { 0, -1 }, // haut
        { 0, 1 },  // bas
        { -1, 0 }, // gauche
        { 1, 0 }   // droite
    };

    for (const auto& dir : directions) {
        int nx = px + dir.first;
        int nz = pz + dir.second;

        if (nx < 0 || nx >= _width || nz < 0 || nz >= _height)
            continue;

        if (_levelData[nz][nx] == '=')
            continue;

        bool occupied = false;
        for (const auto& enemy : _Enemies) {
            Vector2 enemyPos = WorldToGridPosition(enemy->GetPosition3D());
            if ((int)enemyPos.x == nx && (int)enemyPos.y == nz) {
                occupied = true;
                break;
            }
        }

        auto tile = GetTileAt(nx, nz);
        if (tile) {
            // Vérifier si la case est dans une zone de laser (éclaireur ou tourette)
            bool isLaserTile = false;
            for (const auto& enemy : _Enemies) {
                // Vérification pour les éclaireurs
                if (auto eclaireur = std::dynamic_pointer_cast<GOEclaireur>(enemy)) {
                    if (eclaireur->ShouldFireLaser()) {
                        auto laserTiles = eclaireur->GetLaserAffectedTiles();
                        for (const auto& tilePos : laserTiles) {
                            Vector2 gridPos = WorldToGridPosition(tilePos);
                            if ((int)gridPos.x == nx && (int)gridPos.y == nz) {
                                isLaserTile = true;
                                break;
                            }
                        }
                    }
                }
                // Vérification pour les tourelles (nouveau code)
                if (auto tourette = std::dynamic_pointer_cast<GOTourette>(enemy)) {
                    if (tourette->ShouldFireLaser()) {
                        auto laserTiles = tourette->GetLaserAffectedTiles();
                        for (const auto& tilePos : laserTiles) {
                            Vector2 gridPos = WorldToGridPosition(tilePos);
                            if ((int)gridPos.x == nx && (int)gridPos.y == nz) {
                                isLaserTile = true;
                                break;
                            }
                        }
                    }
                }
                if (isLaserTile) break;
            }

            if (isLaserTile && !occupied) {
                tile->SetColor(Color{ 128, 0, 128, 255 }); // Mauve
            }
            else if (isLaserTile) {
                // Case laser mais occupée = reste rouge
                tile->SetColor(RED);
            }
            else if (occupied) {
                // Case occupée mais pas laser = violet
                tile->SetColor(Color{ 128, 0, 255, 255 }); // Violet
            }
            else {
                // Case libre = bleu
                tile->SetColor(BLUE);
            }
        }
    }
}

void GOMap::ResetTileColors()
{
    for (auto& pair : _tileMap)
    {
        if (pair.second) {
            pair.second->SetColor(WHITE);
        }
    }
}



