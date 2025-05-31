#include "GOTourette.h"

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


void LE::GOTourette::ExecuteTurn()
{
	if (!IsPlayerInSight()) {
		if (_TurnClockWise)
		{
			SetRotationAngle(GetRotationAngle() + 90.f);
		}
		else
		{
			SetRotationAngle(GetRotationAngle() - 90.f);
		}
	}
	else {
		cout << "Player in sight, turret does not turn." << endl;
	}
}