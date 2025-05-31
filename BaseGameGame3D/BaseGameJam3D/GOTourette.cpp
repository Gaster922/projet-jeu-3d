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

bool LE::GOTourette::_canSeePlayer(float angle)
{
	auto player = _Map->GetPlayer();
    if (!_Map || !player) return false;

    Vector3 pos = GetPosition3D();
    Vector3 dir = { 0, 0, 0 };

	if (angle == 0.0f)       dir = { 0, 0, 1 };   // Sud
	else if (angle == 90.0f) dir = { 1, 0, 0 };   // Est
	else if (angle == 180.0f)dir = { 0, 0, -1 };  // Nord
	else if (angle == 270.0f)dir = { -1, 0, 0 };  // Ouest


    Vector3 checkPos = pos;
    Vector3 playerPos = player->GetPosition3D();

    // Regarde dans la direction jusqu'à rencontrer un mur
    while (!IsWallAtPosition(checkPos)) {
        if (IsSamePosition(playerPos, checkPos)) {
            return true;
        }

        checkPos.x += dir.x;
        checkPos.z += dir.z;
    }

    return false;
}

Vector3 LE::GOTourette::_getDirectionVector() const
{
	switch (int(GetRotationAngle())) {
	case 0:   return Vector3{ 0.0f, 0.0f, 1.0f };   // Sud
	case 90:  return Vector3{ 1.0f, 0.0f, 0.0f };   // Est
	case 180: return Vector3{ 0.0f, 0.0f, -1.0f };  // Nord
	case 270: return Vector3{ -1.0f, 0.0f, 0.0f };  // Ouest
	default:  return Vector3{ 0.0f, 0.0f, 1.0f };   // Par défaut : Sud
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

void LE::GOTourette::Rotate()
{
	if (_TurnClockWise) {
		float newAngle = GetRotationAngle() + 90.f;
		if (newAngle >= 360.f) newAngle = 0.f;
		SetRotationAngle(newAngle);
	}
	else {
		float newAngle = GetRotationAngle() - 90.f;
		if (newAngle < 0.f) newAngle = 270.f;
		SetRotationAngle(newAngle);
	}
}



void LE::GOTourette::ExecuteTurn()
{
    if (_ShouldFireLaser) {
        _fireLaser();
        _ShouldFireLaser = false;
        return;
    }

	Rotate();

    if (_canSeePlayer(GetRotationAngle())) {
        _ShouldFireLaser = true;
    }
}

std::vector<Vector3> LE::GOTourette::GetLaserAffectedTiles() 
{
	std::vector<Vector3> affectedTiles;

	if (!_ShouldFireLaser || !_Map)
		return affectedTiles;

	Vector3 startPos = GetPosition3D();
	Vector3 direction = _getDirectionVector();
	startPos.x += direction.x;
	startPos.z += direction.z;

	Vector3 currentPos = startPos;

	while (true) {
		affectedTiles.push_back(currentPos);

		Vector3 nextPos = currentPos;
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
		currentPos = nextPos;
		if (std::abs(currentPos.x) > 50 || std::abs(currentPos.z) > 50) {
			break;
		}
	}

	return affectedTiles;
}
