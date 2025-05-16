#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"

namespace LE
{
    class GOMap : public GOComposite
    {
    protected:
        Texture _Texture{};
        Color _Tint = WHITE;
        float _Scale = 1.0f;
        std::string _FilePathToLoad;
        std::string _LevelName;

        // Modèles et textures pour les éléments du niveau
        std::unordered_map<char, std::string> _modelPaths;
        std::unordered_map<char, std::string> _texturePaths;

        // Dimensions du niveau
        int _width = 0;
        int _height = 0;

        // Éléments du niveau
        std::vector<std::string> _levelData;
        Vector3 _playerStartPosition;
        std::vector<Vector3> _exitPositions;

    public:
        GOMap(const std::string& InMapFileName, const std::string& InLevelName);
        virtual ~GOMap();

        virtual void Load() override;
        virtual void Unload() override;

        Vector3 GetPlayerStartPosition() const { return _playerStartPosition; }
        const std::vector<Vector3>& GetExitPositions() const { return _exitPositions; }

    private:
        void LoadLevelFromFile();
        void SetupModelPaths();
        void Create3DLevel();
        void CreateFloorTile(int x, int z);
        void CreateWallTile(int x, int z);
        void CreateSpecialTile(int x, int z, char tileType);
        Vector3 GridToWorldPosition(int x, int z) const;
    };
}