#include "GOGameDirector.h"
#include <iostream>

bool LE::GOGameDirector::_LastGameWon = false;
int LE::GOGameDirector::_LastTurnCount = 0;
int LE::GOGameDirector::_LastMaxTurns = 0;
std::string LE::GOGameDirector::_LastCauseOfDeath = "";

LE::GOGameDirector::GOGameDirector()
{
	ResetGame();
	_TileBarTexture = LoadTexture("../common/resources/green.jpg");
	_CurrentTurn = 1;
}

bool LE::GOGameDirector::IsWallAtPosition(const Vector3& position)
{
	if (!_Map) return false;

	
	int gridX = static_cast<int>(position.x + _Map->GetWidth() / 2.0f - 0.5f);
	int gridZ = static_cast<int>(position.z + _Map->GetHeight() / 2.0f - 0.5f);

	if (gridX < 0 || gridX >= _Map->GetWidth() || gridZ < 0 || gridZ >= _Map->GetHeight()) {
		return true;
	}

	return _Map->IsWallAt(gridX, gridZ);
}


void LE::GOGameDirector::HandlePlayerInput()
{
	if (_CurrentState != GameState::PLAYER_TURN) return;

	Vector3 currentPosition = _Player->GetPosition3D();
	_Map->ResetTileColors();
	_Map->HighlightMovableTiles();
	Vector3 newPosition = currentPosition;
	bool shouldMove = false;

	switch (GetKeyPressed()) {
		case KEY_K:
			_CurrentState = GameState::GAME_OVER_LOSE;
			break;

		// DEBUG TEMPORAIRE POUR WIN!!!
		/*case KEY_L:
			_CurrentState = GameState::GAME_OVER_WIN;
			break;*/

		case KEY_P:
			EndTurn();
			break;

		case KEY_A:
			newPosition = { currentPosition.x + 1.f, currentPosition.y, currentPosition.z };
			if (!IsWallAtPosition(newPosition)) {
				_Player->MoveLeft();
				shouldMove = true;
			}
			break;

		case KEY_D:
			newPosition = { currentPosition.x - 1.f, currentPosition.y, currentPosition.z };
			if (!IsWallAtPosition(newPosition)) {
				_Player->MoveRight();
				shouldMove = true;
			}
			break;

		case KEY_W:
			newPosition = { currentPosition.x, currentPosition.y, currentPosition.z + 1.f };
			if (!IsWallAtPosition(newPosition)) {
				_Player->MoveForward();
				shouldMove = true;
			}
			break;

		case KEY_S:
			newPosition = { currentPosition.x, currentPosition.y, currentPosition.z - 1.f };
			if (!IsWallAtPosition(newPosition)) {
				_Player->MoveBackward();
				shouldMove = true;
			}
			break;

	}

	if (shouldMove) {
		EndTurn();
	}
}

void LE::GOGameDirector::EndTurn()
{
	_CurrentTurn++;
	if (_CurrentTurn >= _MaxTurns)
	{
		_LastCauseOfDeath = "Hors de Tours";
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
			
			auto enemies = _Map->GetEnemies();
			for (const auto& enemy : enemies) {
				_Enemies.push_back(enemy);
			}
			
			_MaxTurns = (_Map->_width + _Map->_height) * 2;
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

	// Définition du rectangle de la barre
	int barX = 10;
	int barY = 40;
	int barWidth = 200;
	int barHeight = 30;

	DrawRectangleLines(barX, barY, barWidth, barHeight, DARKGRAY);

	float ratio = static_cast<float>(_CurrentTurn) / _MaxTurns;
	int filledWidth = static_cast<int>(barWidth * ratio);


	for (int x = 0; x < filledWidth; x += _TileBarTexture.width) {
		int remainingWidth = filledWidth - x;
		int drawWidth = (remainingWidth < _TileBarTexture.width) ? remainingWidth : _TileBarTexture.width;

		Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(drawWidth), static_cast<float>(_TileBarTexture.height) };
		Rectangle destRec = { static_cast<float>(barX + x), static_cast<float>(barY), static_cast<float>(drawWidth), static_cast<float>(barHeight) };
		Vector2 origin = { 0, 0 };

		DrawTexturePro(_TileBarTexture, sourceRec, destRec, origin, 0.0f, WHITE);
	}
}

void LE::GOGameDirector::LateUpdate()
{
}

void LE::GOGameDirector::CheckIfGameOver()
{
	if (_CurrentState == GameState::GAME_OVER_LOSE)
	{
		_LastGameWon = false;
		_LastTurnCount = _CurrentTurn;
		_LastMaxTurns = _MaxTurns;
		if (_LastCauseOfDeath.empty()) {
			_LastCauseOfDeath = "Inconnu";
		}

		SendCommand([](LE::Engine& engine) {
			engine.SwitchScene("GameOverScene");
		});
	}
	else if (_CurrentState == GameState::GAME_OVER_WIN)
	{
		_LastGameWon = true;
		_LastTurnCount = _CurrentTurn;
		_LastMaxTurns = _MaxTurns;
		_LastCauseOfDeath = "";

		SendCommand([](LE::Engine& engine) {
			engine.SwitchScene("GameOverScene");
		});
	}
}

void LE::GOGameDirector::EnnemyTurn()
{
		for (auto& enemy : _Enemies) {
			if (enemy) {
				enemy->ExecuteTurn();
			}
		}
		CheckCollisions();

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
			_LastCauseOfDeath = enemy->GetName();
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

	if (_Player && _Player->IsHitByLaser()) {  
		_LastCauseOfDeath = "Laser";
		_CurrentState = GameState::GAME_OVER_LOSE;
		return;
	}
}

void LE::GOGameDirector::ResetGame()
{
	_CurrentTurn = 0;
	_CurrentState = GameState::PLAYER_TURN;
	_Enemies.clear();
	_MaxTurns = 100;
	_Initialized = false;
	_Player = nullptr;
	_Map = nullptr;
}

