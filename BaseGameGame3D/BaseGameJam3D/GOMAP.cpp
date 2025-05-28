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
            case '.': // Plancher normal
                CreateFloorTile(x, z);
                break;

            case '=': // Mur
                CreateWallTile(x, z);
                break;

            case 's': // Point de d�part
                CreateStartTile(x, z);
				_Player = AddNew<GOPlayer>(GridToWorldPosition(x, z));
				_Player->Load();
                break;

            case 'f': // Sortie
                CreateExitTile(x, z);
                break;

            case 'd': // Courseur
            case 'g': // Courseur
                CreateCourseurTile(x, z);
                break;

            case 'h': // Patrouilleur
            case 'v': // Patrouilleur
                CreatePatrouilleurTile(x, z);
                break;

            case 'l': // �claireur
            case 'j': // �claireur
                CreateEclaireurTile(x, z);
                break;

            case '+': // Tourette
            case '-': // Tourette
                CreateTouretteTile(x, z);
                break;

            default:
                // Pour les caract�res non reconnus, on cr�e un plancher par d�faut
                CreateFloorTile(x, z);
                break;
            }
        }
    }

    LOG("Cr�ation du niveau 3D termin�e.", TLevel::eINFO);
}




void GOMap::CreateFloorTile(int x, int z)
{
    auto floor = AddNew<GOPlancher>(GridToWorldPosition(x, z));
    floor->Load();
    floor->SetPosition3D(GridToWorldPosition(x, z));
    floor->SetScale({ 1.0f, 1.0f, 1.0f });
    floor->SetName("Floor_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateWallTile(int x, int z)
{
    auto wall = AddNew<GOMur>(GridToWorldPosition(x, z));
    wall->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f; 
    wall->SetPosition3D(pos);
    wall->SetScale({ 1.0f, 1.0f, 1.0f });
    wall->SetName("Wall_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateStartTile(int x, int z)
{
    auto start = AddNew<GOCaseDepart>(GridToWorldPosition(x, z));
    start->Load();
    start->SetPosition3D(GridToWorldPosition(x, z));
    start->SetScale({ 1.0f, 1.0f, 1.0f });
    start->SetName("Start_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateExitTile(int x, int z)
{
    auto exit = AddNew<GOCaseArrivee>(GridToWorldPosition(x, z));
    exit->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f; 
    exit->SetPosition3D(pos);
    exit->SetScale({ 1.0f, 1.0f, 1.0f });
    exit->SetName("Exit_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateCourseurTile(int x, int z)
{
    auto courseur = AddNew<GOCourseur>(GridToWorldPosition(x, z));
    courseur->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f; 
    courseur->SetPosition3D(pos);
    courseur->SetScale({ 1.0f, 1.0f, 1.0f });
    courseur->SetName("Courseur_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreatePatrouilleurTile(int x, int z)
{
    auto patrouilleur = AddNew<GOPatrouilleur>(GridToWorldPosition(x, z));
    patrouilleur->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    patrouilleur->SetPosition3D(pos);
    patrouilleur->SetScale({ 1.0f, 1.0f, 1.0f });
    patrouilleur->SetName("Patrouilleur_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateEclaireurTile(int x, int z)
{
    auto eclaireur = AddNew<GOEclaireur>(GridToWorldPosition(x, z));
    eclaireur->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f;
    eclaireur->SetPosition3D(pos);
    eclaireur->SetScale({ 1.0f, 1.0f, 1.0f });
    eclaireur->SetName("Eclaireur_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateTouretteTile(int x, int z)
{
    auto tourette = AddNew<GOTourette>(GridToWorldPosition(x, z));
    tourette->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.1f; 
    tourette->SetScale({ 0.1f, 0.1f, 0.1f });
    tourette->SetPosition3D(pos);
    tourette->SetName("Tourette_" + std::to_string(x) + "_" + std::to_string(z));
}




Vector3 GOMap::GridToWorldPosition(int x, int z) const
{
    float offsetX = -_width / 2.0f + 0.5f;
    float offsetZ = -_height / 2.0f + 0.5f;

    return Vector3{ x + offsetX, 0.0f, z + offsetZ };
}
