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
			void InitLevel(const string& levelPath);
			void Update();
			void Draw();
			void HandleInput();
			void EndTurn();

		private:
			void CheckGameOverConditions();
			void UpdateEnemies();
			void ProcessTurn();
			void ResetGame();

			GameState _CurrentState = GameState::MENU;
			int _CurrentTurn = 0;
			int _MaxTurns = 0;

			std::shared_ptr<GameObject> _Player;
			std::vector<shared_ptr<GameObject>> _Enemies;
			std::vector<shared_ptr<GameObject>> _Lasers;

			void ShowMouvementCursors();
			void ShowAttackCursors();
			void HideAllCursors();

			void DrawHUD();
	};
}