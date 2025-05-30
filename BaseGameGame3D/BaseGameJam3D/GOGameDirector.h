#pragma once

#include "LoopEngine/GameObject/GO.h"
#include "GOPlayer.h"
#include "GOEnnemi.h"
#include "GOMap.h"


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
			void ResetGame();
			void CheckCollisions();
			bool IsWallAtPosition(const Vector3& position);

			GameState _CurrentState;

			int _CurrentTurn = 0;
			int _MaxTurns = 100;
			bool _Initialized = false;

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