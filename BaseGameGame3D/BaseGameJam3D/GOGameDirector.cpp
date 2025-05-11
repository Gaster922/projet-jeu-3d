#include "GOGameDirector.h"
#include <iostream>

LE::GOGameDirector::GOGameDirector()
{
}

void LE::GOGameDirector::InitLevel(const string& levelName)
{
	_LevelName = levelName;
	_CurrentTurn = 0;
	_CurrentState = GameState::IN_GAME;
	_Enemies.clear();
	_MaxTurns = 100;
}

void LE::GOGameDirector::HandlePlayerInput()
{
	if (_CurrentState != GameState::IN_GAME) return;

	if (IsKeyPressed(KEY_K))
	{
		_CurrentState = GameState::GAME_OVER_LOSE;
	}
	else if (IsKeyPressed(KEY_P))
	{
		EndTurn();
	}
	else if (IsKeyPressed(KEY_A)) {
		//_Player.moveLeft();
		cout << "Left" << endl;
	}
	else if (IsKeyPressed(KEY_D)) {
		//_Player.moveRight();
	}
	else if (IsKeyPressed(KEY_W)) {
		//_Player.moveForward();
	}
	else if (IsKeyPressed(KEY_S)) {
		//_Player.moveBackward();
	}
}

void LE::GOGameDirector::EndTurn()
{
	//...
	_CurrentTurn++;
}

void LE::GOGameDirector::PreUpdate()
{
	if (_CurrentState != GameState::IN_GAME) return;
	HandlePlayerInput();
}

void LE::GOGameDirector::Draw2D()
{
	DrawText(TextFormat("Tour: %d / %d", _CurrentTurn, _MaxTurns), 10, 10, 20, DARKGRAY);
}

void LE::GOGameDirector::LateUpdate()
{
	if (_CurrentState != GameState::IN_GAME) return;

	//ExecuteEnemyLogic();
	CheckGameOverConditions();
	EndTurn();
}

void LE::GOGameDirector::CheckGameOverConditions()
{
	if (_CurrentState != GameState::IN_GAME) return;

	if (_CurrentTurn >= _MaxTurns)
	{
		_CurrentState = GameState::GAME_OVER_LOSE;
	}
}
