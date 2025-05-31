#include "GOTourette.h"
#include "GOLaser.h"

LE::GOTourette::GOTourette(Vector3 position, bool turnClockWise)
	: GOEnnemi(position, "3D/Turret.glb"),
	_TurnClockWise(turnClockWise)
{
	SetPosition3D(position);
	SetName("Tourette");
	SetRotationAngle(GetRandomRotationAngle());
}

float LE::GOTourette::GetRandomRotationAngle()
{
	int randomChoice = GetRandomValue(0, 3);

	switch (randomChoice) {
	case 0: return 0.0f;    // Nord
	case 1: return 90.0f;   // Est
	case 2: return 180.0f;  // Sud
	case 3: return 270.0f;  // Ouest
	default: return 0.0f;
	}
}

bool LE::GOTourette::IsWallAtPosition(const Vector3& position)
{
	if (!_Map) return false;

	Vector2 gridPos = _Map->WorldToGridPosition(position);
	int gridX = static_cast<int>(gridPos.x);
	int gridZ = static_cast<int>(gridPos.y);

	return _Map->IsWallAt(gridX, gridZ);
}

bool LE::GOTourette::IsSamePosition(const Vector3& a, const Vector3& b) {
	return a.x == b.x && a.z == b.z;
}

// x : left right
// z : up down
/*
bool LE::GOTourette::IsPlayerInSight()
{
	if (_Map) {
		Vector3 playerPosition = _Map->GetPlayer()->GetPosition3D();
		Vector3 turretPosition = GetPosition3D();
		float rotationAngle = GetRotationAngle();
		int mapWidth = _Map->GetWidth();
		int mapHeight = _Map->GetHeight();

		switch (int(rotationAngle)) {
			case 0:
				for (float z = turretPosition.z; z < _Map->GetHeight(); z++) {
					if (IsWallAtPosition({ turretPosition.x, 0, z })) {
						return false;
					}
					else if (IsSamePosition({ turretPosition.x, 0, z }, { playerPosition.x, 0, playerPosition.z })) {
						return true;
					}
				}
		}
	}

	return false;
}
*/

Vector3 LE::GOTourette::_getDirectionVector() const
{
	switch (int(GetRotationAngle())) {
	case 0: return Vector3{ 0.0f, 0.0f, 1.0f };
	case 90: return Vector3{ -1.0f, 0.0f, 0.0f };
	case 180: return Vector3{ 0.0f, 0.0f, -1.0f };
	case 270: return Vector3{ 1.0f, 0.0f, 0.0f };
	default: return Vector3{ 0.0f, 0.0f, 1.0f };
	}
}

bool LE::GOTourette::_canSeePlayer(float direction)
{
	if (!_Map) return false;

	auto player = _Map->GetPlayer();
	if (!player) return false;

	Vector3 myPos = GetPosition3D();
	Vector3 playerPos = player->GetPosition3D();
	Vector3 directionVector = _getDirectionVector();
	float angle = GetRotationAngle();

	bool inLine = false;

	if (direction == 0.f || direction == 180.f) {
		if (std::abs(myPos.x - playerPos.x) < 0.1f) {
			float diff = playerPos.z - myPos.z;
			inLine = (direction == 0.f && diff > 0) || (direction == 180.f && diff < 0);
		}
	}
	else {
		if (std::abs(myPos.z - playerPos.z) < 0.1f) {
			float diff = playerPos.x - myPos.x;
			inLine = (direction == 90.f && diff < 0) || (direction == 270.f && diff > 0);
		}
	}

	if (!inLine) return false;

	Vector3 checkPos = myPos;
	checkPos.x += directionVector.x;
	checkPos.z += directionVector.z;

	while (true) {
		if (std::abs(checkPos.x - playerPos.x) < 0.1f &&
			std::abs(checkPos.z - playerPos.z) < 0.1f) {
			return true;
		}

		if (IsWallAtPosition(checkPos)) {
			return false;
		}

		auto enemies = _Map->GetEnemies();
		for (const auto& enemy : enemies) {
			if (enemy.get() != this) {
				Vector3 enemyPos = enemy->GetPosition3D();
				if (std::abs(checkPos.x - enemyPos.x) < 0.1f &&
					std::abs(checkPos.z - enemyPos.z) < 0.1f) {
					return false;
				}
			}
		}

		checkPos.x += directionVector.x;
		checkPos.z += directionVector.z;

		if (std::abs(checkPos.x) > 50 || std::abs(checkPos.z) > 50) {
			return false;
		}
	}
}

void LE::GOTourette::_fireLaser()
{
	//LOG("Tourette tire un laser dans la direction " + std::string(1, _direction), TLevel::eINFO);

	Vector3 startPos = GetPosition3D();
	Vector3 direction = _getDirectionVector();
	startPos.x += direction.x;
	startPos.z += direction.z;

	Vector3 endPos = startPos;

	while (true) {
		Vector3 nextPos = endPos;
		nextPos.x += direction.x;
		nextPos.z += direction.z;

		if (IsWallAtPosition(nextPos)) {
			break;
		}

		bool hitEnemy = false;
		auto enemies = _Map->GetEnemies();
		for (const auto& enemy : enemies) {
			if (enemy.get() != this) {
				Vector3 enemyPos = enemy->GetPosition3D();
				if (std::abs(nextPos.x - enemyPos.x) < 0.1f &&
					std::abs(nextPos.z - enemyPos.z) < 0.1f) {
					hitEnemy = true;
					break;
				}
			}
		}

		if (hitEnemy) break;

		auto player = _Map->GetPlayer();
		if (player) {
			Vector3 playerPos = player->GetPosition3D();
			if (std::abs(nextPos.x - playerPos.x) < 0.5f &&
				std::abs(nextPos.z - playerPos.z) < 0.5f) {
				player->SetHitByLaser(true);
				LOG("Le joueur a été touché par le laser de l'éclaireur!", TLevel::eWARNING);
				break;
			}
		}

		endPos = nextPos;

		if (std::abs(endPos.x) > 50 || std::abs(endPos.z) > 50) {
			break;
		}
	}

	if (_Map) {
		auto laser = std::make_shared<GOLaser>(startPos, endPos, 0.5f);

		SendCommand([laser](LE::Engine& engine) {
			if (auto scene = engine.GetCurrentActiveScene().lock()) {
				scene->AddGameObject2D(laser);
				laser->Load();
				laser->SetLoaded(true);
			}
			});
	}
}

void LE::GOTourette::ExecuteTurn()
{
	if (!_canSeePlayer(GetRotationAngle())) {
		if (_TurnClockWise)
		{
			float newAngle = GetRotationAngle() + 90.f;
			if (newAngle >= 360.f) {
				newAngle = 0.f;
			}
			SetRotationAngle(newAngle);
		}
		else
		{
			float newAngle = GetRotationAngle() - 90.f;
			if (newAngle < 0.f) {
				newAngle = 270.f;
			}
			SetRotationAngle(newAngle);
		}
	}
	else {
		_fireLaser();
		cout << "Player in sight, turret does not turn." << endl;
	}
}