#include "GOMap.h"
#include "LoopEngine/GameObject/GO3DModel.h"
#include "LoopEngine/Global.h"
#include <fstream>
#include <algorithm>
#include "LoopEngine/Engine.h"
using namespace LE;

GOMap::GOMap(const std::string& InMapFileName, const std::string& InLevelName)
    : GOComposite("Map_" + InLevelName),
    _FilePathToLoad(InMapFileName),
    _LevelName(InLevelName)
{
    SetupModelPaths();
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

        // Vérification de la cohérence de la largeur
        if (!_levelData.empty() && line.size() != _levelData[0].size()) {
            LOG("Erreur : lignes de largeur incohérente dans le niveau (" + std::to_string(line.size()) + " au lieu de " + std::to_string(_levelData[0].size()) + ")", TLevel::eERROR);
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
        LOG("Attention : aucune position de départ 's' trouvée dans la carte !", TLevel::eWARNING);
    }

    LOG("Carte chargée avec succès : " + std::to_string(_width) + "x" + std::to_string(_height), TLevel::eINFO);
}


void GOMap::SetupModelPaths()
{

    _modelPaths['.'] = "../common/3D/plane.obj"s;
    _texturePaths['.'] = "../common/3D/plane_diffuse.png"s;
    _modelPaths['='] =  "../common/3D/plane.obj"s;
    _texturePaths['='] =  "../common/3D/plane_diffuse.png"s;

    // Add error checking for file existence
    for (auto& [key, path] : _modelPaths) {
        if (!FileExists(path.c_str())) {
            LOG("Error: Model file not found: " + path, TLevel::eERROR);
        }
    }
    for (auto& [key, path] : _texturePaths) {
        if (!FileExists(path.c_str())) {
            LOG("Error: Texture file not found: " + path, TLevel::eERROR);
        }
    }
}

void GOMap::Create3DLevel()
{
    if (_levelData.empty()) return;

    for (int z = 0; z < _height; z++)
    {
        for (int x = 0; x < _width; x++)
        {
            char tile = _levelData[z][x];

            // Affiche un sol à chaque case
            CreateFloorTile(x, z);

            // Affiche un mur uniquement si caractère '='
            if (tile == '=')
            {
                CreateWallTile(x, z);
            }
        }
    }

    LOG("Création des murs et sols terminée.", TLevel::eINFO);
}


void GOMap::CreateFloorTile(int x, int z)
{
    auto floor = AddNew<GO3DModel>(_modelPaths['.'], _texturePaths['.']);
    floor->Load();
    floor->SetPosition3D(GridToWorldPosition(x, z));
    floor->SetScale({ 1.0f, 1.0f, 1.0f });
    floor->SetName("Floor_" + std::to_string(x) + "_" + std::to_string(z));

}

void GOMap::CreateWallTile(int x, int z)
{
    auto wall = AddNew<GO3DModel>(_modelPaths['='], _texturePaths['=']);
    wall->Load();
    Vector3 pos = GridToWorldPosition(x, z);
    pos.y += 0.5f; 
    wall->SetPosition3D(pos);
    wall->SetScale({ 1.0f, 1.0f, 1.0f });
    wall->SetName("Wall_" + std::to_string(x) + "_" + std::to_string(z));
}

void GOMap::CreateSpecialTile(int x, int z, char tileType)
{
    if (_modelPaths.find(tileType) == _modelPaths.end()) return;

    auto special = AddNew<GO3DModel>(_modelPaths[tileType], _texturePaths[tileType]);
    Vector3 pos = GridToWorldPosition(x, z);

    
    if (tileType == 'd' || tileType == 'g') 
    {
        pos.y += 0.25f;
    }
    else // Ennemis
    {
        pos.y += 0.5f;
    }

    special->SetPosition3D(pos);
    special->SetScale({ 1.0f, 1.0f, 1.0f });
    special->SetName(std::string("Special_") + tileType + "_" + std::to_string(x) + "_" + std::to_string(z));
}

Vector3 GOMap::GridToWorldPosition(int x, int z) const
{
    
    
    float offsetX = -_width / 2.0f + 0.5f;
    float offsetZ = -_height / 2.0f + 0.5f;

    return Vector3{ x + offsetX, 0.0f, z + offsetZ };
}