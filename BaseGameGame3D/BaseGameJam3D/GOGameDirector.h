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

			void SetPlayer(std::shared_ptr<GameObject> player) { _Player = player; }
			void AddEnemy(std::shared_ptr<GameObject> enemy) { _Enemies.push_back(enemy); }
			

			virtual void PreUpdate() override;
			virtual void Draw2D() override; // HUD
			virtual void LateUpdate() override;

		private:
			void HandlePlayerInput();
			void EndTurn();
			//void ExecuteEnemyLogic();
			void CheckGameOverConditions();
			void ProcessTurn();
			void ResetGame();

			GameState _CurrentState;;

			int _CurrentTurn = 0;
			int _MaxTurns = 100;

			std::shared_ptr<GOPlayer> _Player;
			std::vector<shared_ptr<GOEnnemi>> _Enemies;
			std::shared_ptr<GOMap> _Map;
			//std::vector<shared_ptr<GameObject>> _Lasers;

			void ShowMouvementCursors();
			void ShowAttackCursors();
			void HideAllCursors();
	};
}