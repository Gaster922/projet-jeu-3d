#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"
#include "GOPlayer.h"
#include "GOEnnemi.h"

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

        // Mod�les et textures pour les �l�ments du niveau
        std::unordered_map<char, std::string> _modelPaths;
        std::unordered_map<char, std::string> _texturePaths;

        // Dimensions du niveau


        // �l�ments du niveau
        std::vector<std::string> _levelData;
        Vector3 _playerStartPosition;
        std::vector<Vector3> _exitPositions;

    public:
        GOMap(const std::string& InMapFileName, const std::string& InLevelName);
        virtual ~GOMap();

        int _width = 0;
        int _height = 0;

        virtual void Load() override;
        virtual void Unload() override;

        Vector3 GetPlayerStartPosition() const { return _playerStartPosition; }
        const std::vector<Vector3>& GetExitPositions() const { return _exitPositions; }

        std::shared_ptr<GOPlayer> GetPlayer() const { return _Player; }
		std::vector<std::shared_ptr<GOEnnemi>> GetEnemies() const { return _Enemies; }

        Vector3 GridToWorldPosition(int x, int z) const;
        Vector2 WorldToGridPosition(const Vector3& position) const;

        int GetWidth() const { return _width; }
        int GetHeight() const { return _height; }
        bool IsWallAt(int x, int z) const
        {
            if (x < 0 || x >= _width || z < 0 || z >= _height)
                return true;
            return _levelData[z][x] == '=';
        }

        std::shared_ptr<GO3DModel> GetTileAt(int x, int z) const;
        std::shared_ptr<GO3DModel> GetTileAt(const Vector2& gridPos) const {
            return GetTileAt(static_cast<int>(gridPos.x), static_cast<int>(gridPos.y));
        }
        void HighlightMovableTiles();
        void ResetTileColors();

    private:
        void LoadLevelFromFile();
        void Create3DLevel();
        void CreateFloorTile(int x, int z);
        void CreateWallTile(int x, int z);
		void CreateStartTile(int x, int z);
		void CreateExitTile(int x, int z);
        void CreateCourseurTile(int x, int z);    
        void CreatePatrouilleurTile(int x, int z); 
        void CreateEclaireurTile(int x, int z);    
        void CreateTouretteTile(int x, int z, bool turnClockWise);
        void CreateZombieTile(int x, int z);

        float GetRandomRotationAngle();
        float GetRandomPatrouilleurAngle();
        void HighlightEnemyPosition(const std::shared_ptr<GO3DModel>& enemy);
        void HighlightLaserTiles(const std::shared_ptr<GO3DModel>& enemy);
        bool IsLaserTile(int x, int z);
        bool IsOccupied(int x, int z);

		std::shared_ptr<GOPlayer> _Player;
	    std::vector<std::shared_ptr<GOEnnemi>> _Enemies;
        std::unordered_map<std::string, std::shared_ptr<GO3DModel>> _tileMap;
    };
}