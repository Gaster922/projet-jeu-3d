#pragma once

#include "LoopEngine/GameObject/GO.h"

using namespace std;

namespace LE
{
	class GameObject;
	class GOGameDirector : public GameObject {
		public :
			enum class GameState {
				MENU,
				SELECT_LEVEL,
				IN_GAME,
				GAME_OVER_WIN,
				GAME_OVER_LOSE
			};

			GOGameDirector();

			void InitLevel(const string& levelName);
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

			GameState _CurrentState = GameState::MENU;

			int _CurrentTurn = 0;
			int _MaxTurns = 100;
			string _LevelName;

			std::shared_ptr<GameObject> _Player;
			std::vector<shared_ptr<GameObject>> _Enemies;
			//std::vector<shared_ptr<GameObject>> _Lasers;

			void ShowMouvementCursors();
			void ShowAttackCursors();
			void HideAllCursors();
	};
}