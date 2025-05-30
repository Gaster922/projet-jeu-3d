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
			_Player->SetRotationAngle(90.0f);
			EndTurn();
			break;
		
		case KEY_D:
			_Player->MoveRight();
			_Player->SetRotationAngle(270.0f);
			EndTurn();
			break;

		case KEY_W: 
			_Player->MoveForward();
			_Player->SetRotationAngle(0);
			EndTurn();
			break;

		case KEY_S: 
			_Player->MoveBackward();
			_Player->SetRotationAngle(180.0f);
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
			//std::cout<<_Map.
			_Player = _Map->GetPlayer();
			
			auto enemies = _Map->GetEnemies();
			for (const auto& enemy : enemies) {
				_Enemies.push_back(enemy);
			}
			
		_Initialized = true;
		}
	}
	CheckCollisions();
	CheckIfGameOver();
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

void LE::GOGameDirector::CheckIfGameOver()
{
	if (_CurrentState == GameState::GAME_OVER_LOSE)
	{
		// TODO : RESET LA GAME
		SendCommand([](LE::Engine& engine) {
			engine.SwitchScene("GameOverScene");
		});
	}
	else if (_CurrentState == GameState::GAME_OVER_WIN)
	{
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

bool IsSamePosition(const Vector3& a, const Vector3& b) {
	return a.x == b.x && a.z == b.z;
}

void LE::GOGameDirector::CheckCollisions()
{
	Vector3 playerPosition = _Player->GetPosition3D();
	for (const auto& enemy : _Enemies) {
		Vector3 enemyPosition = enemy->GetPosition3D();
		if (IsSamePosition(playerPosition, enemyPosition)) {
			_CurrentState = GameState::GAME_OVER_LOSE;
			return;
		}
	}
	
	for (Vector3 exit : _Map->GetExitPositions()) {
		if (IsSamePosition(playerPosition, exit)) {
			_CurrentState = GameState::GAME_OVER_WIN;
			return;
		}
	}
}
