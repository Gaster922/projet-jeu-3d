#include "GOCourseur.h"

LE::GOCourseur::GOCourseur(Vector3 position)
	: GOEnnemi(position, "3D/Amogus.glb")
{
	SetPosition3D(position);
	SetName("Courseur");
}

Vector3 LE::GOCourseur::GetNextPositionFromRotation(const Vector3& currentPos) {
    Vector3 newPos = currentPos;
    float angle = GetRotationAngle();

    if (angle == 0.0f) { // Nord
        newPos.z -= 1.0f;
    }
    else if (angle == 90.0f) { // Est  
        newPos.x -= 1.0f;
    }
    else if (angle == 180.0f) { // Sud
        newPos.z += 1.0f;
    }
    else if (angle == 270.0f) { // Ouest
        newPos.x += 1.0f;
    }

    return newPos;
}


float LE::GOCourseur::GetRandomRotationAngle()
{
    float currentAngle = GetRotationAngle();
    int randomChoice = GetRandomValue(0, 1); // 0: left, 1: right

    switch (int(currentAngle))
    {
    case 0:
		return (randomChoice == 0) ? 270.0f : 90.0f; // Nord -> Ouest ou Est
	case 90:
		return (randomChoice == 0) ? 0.0f : 180.0f; // Est -> Nord ou Sud
	case 180:
		return (randomChoice == 0) ? 90.0f : 270.0f; // Sud -> Est ou Ouest
	case 270:
		return (randomChoice == 0) ? 180.0f : 0.0f; // Ouest -> Sud ou Nord
    }
}


bool LE::GOCourseur::IsWallAtPosition(const Vector3& position)
{
    if (!_Map) return false;

    Vector2 gridPos = _Map->WorldToGridPosition(position);
    int gridX = static_cast<int>(gridPos.x);
    int gridZ = static_cast<int>(gridPos.y);

    return _Map->IsWallAt(gridX, gridZ);
}

void LE::GOCourseur::ExecuteTurn()
{
    Vector3 currentPos = GetPosition3D();
    Vector3 nextPos = GetNextPositionFromRotation(currentPos);
    if (!IsWallAtPosition(nextPos)) {
        SetPosition3D(nextPos);
    }
    else {
        SetRotationAngle(GetRandomRotationAngle());
	}
}