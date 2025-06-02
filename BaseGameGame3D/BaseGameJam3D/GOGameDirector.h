#pragma once

#include "LoopEngine/GameObject/GO.h"
#include "GOPlayer.h"
#include "GOEnnemi.h"
#include "GOMap.h"
#include <string>


using namespace std;

namespace LE
{
	class GameObject;
	class GOGameDirector : public GameObject {
		public :
			enum class GameState {
				ENNEMI_TURN,
				PLAYER_TURN,
				GAME_OVER_WIN,
				GAME_OVER_LOSE
			};

			static bool _LastGameWon;
			static int _LastTurnCount;
			static int _LastMaxTurns;
			static std::string _LastCauseOfDeath;

			GOGameDirector();

			void SetMap(std::shared_ptr<GOMap> map) { _Map = map; }
			
			virtual void PreUpdate() override;
			virtual void Draw2D() override; // HUD
			virtual void LateUpdate() override;

		private:
			void HandlePlayerInput();
			void EndTurn();
			void ExecuteEnemyLogic();
			void CheckIfGameOver();
			void EnnemyTurn();
			void CheckCollisions();
			bool IsWallAtPosition(const Vector3& position);
			void ResetGame();

			GameState _CurrentState;

			int _CurrentTurn = 1;
			int _MaxTurns = 100;
			bool _Initialized = false;
			Texture2D _TileBarTexture;

			std::shared_ptr<GOPlayer> _Player;
			std::vector<shared_ptr<GOEnnemi>> _Enemies;
			std::shared_ptr<GOMap> _Map;
			//std::vector<shared_ptr<GameObject>> _Lasers;
			std::vector<std::shared_ptr<GameObject>> _movementTiles; 
			void UpdateMovementTiles(); 
			void ShowMouvementCursors();
			void ShowAttackCursors();
			void HideAllCursors();
	};
}