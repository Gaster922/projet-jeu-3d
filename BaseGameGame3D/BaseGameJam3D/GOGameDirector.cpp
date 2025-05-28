#include "GOGameDirector.h"
#include <iostream>

LE::GOGameDirector::GOGameDirector()
{
	_CurrentTurn = 0;
	_CurrentState = GameState::PLAYER_TURN;
	_Enemies.clear();
	_MaxTurns = 100;
}


void LE::GOGameDirector::HandlePlayerInput()
{
	if (_CurrentState != GameState::PLAYER_TURN) return;

	switch (GetKeyPressed()) {
		case KEY_K:
			_CurrentState = GameState::GAME_OVER_LOSE;
			break;

		case KEY_P:
			EndTurn();
			break;

		case KEY_A:
			_Player->MoveLeft();
			EndTurn();
			break;
		
		case KEY_D:
			_Player->MoveRight();
			EndTurn();
			break;

		case KEY_W: 
			_Player->MoveForward();
			EndTurn();
			break;

		case KEY_S: 
			_Player->MoveBackward();
			EndTurn();
			break;
	}
}

void LE::GOGameDirector::EndTurn()
{
	_CurrentTurn++;
	if (_CurrentTurn >= _MaxTurns)
	{
		_CurrentState = GameState::GAME_OVER_LOSE;
	}
	else
	{
		_CurrentState = GameState::ENNEMI_TURN;
	}
}

void LE::GOGameDirector::PreUpdate()
{
	if (!_Initialized) {
		if (_Map) {
			_Player = _Map->GetPlayer();
			/*
				auto enemies = _Map->GetEnemies();
				for (const auto& enemy : enemies) {
					AddEnemy(enemy);
				}
			*/
		_Initialized = true;
		}
	}

	CheckGameOverConditions();
	HandlePlayerInput();
	if (_CurrentState == GameState::ENNEMI_TURN) {
		EnnemyTurn();
	}
}

void LE::GOGameDirector::Draw2D()
{
	DrawText(TextFormat("Tour: %d / %d", _CurrentTurn, _MaxTurns), 10, 10, 20, DARKGRAY);
}

void LE::GOGameDirector::LateUpdate()
{
}

void LE::GOGameDirector::CheckGameOverConditions()
{
	if (_CurrentState == GameState::GAME_OVER_LOSE)
	{
		// RESET LA GAME TODO
		SendCommand([](LE::Engine& engine) {
			engine.SwitchScene("GameOverScene");
		});
	}
}

void LE::GOGameDirector::EnnemyTurn()
{
	// TODO : ENNEMY LOGIC
	_CurrentState = GameState::PLAYER_TURN;
}
