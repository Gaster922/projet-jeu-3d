#include "GOPatrouilleur.h"
#include <cmath>

LE::GOPatrouilleur::GOPatrouilleur(Vector3 position)
    : GOEnnemi(position, "3D/Patroller.glb")
{
    SetPosition3D(position);
    SetName("Patrouilleur");
}

Vector3 LE::GOPatrouilleur::GetNextPositionFromRotation(const Vector3& currentPos)
{
    Vector3 newPos = currentPos;
    float angle = GetRotationAngle();

    if (angle == 0.0f || angle == 360.0f) {     // Vise Sud
        newPos.z += 1.0f;
    }
    else if (angle == 90.0f) {                  // Vise Ouest
        newPos.x += 1.0f;
    }
    else if (angle == 180.0f) {                 // Vise Nord
        newPos.z -= 1.0f;
    }
    else if (angle == 270.0f) {                 // Vise Est
        newPos.x -= 1.0f;
    }

    return newPos;
}

bool LE::GOPatrouilleur::IsWallAtPosition(const Vector3& position)
{
    if (!_Map) return false;

    Vector2 gridPos = _Map->WorldToGridPosition(position);
    int gridX = static_cast<int>(gridPos.x);
    int gridZ = static_cast<int>(gridPos.y);

    return _Map->IsWallAt(gridX, gridZ);
}

void LE::GOPatrouilleur::ExecuteTurn()
{
    Vector3 currentPos = GetPosition3D();
    Vector3 nextPos = GetNextPositionFromRotation(currentPos);

    if (!IsWallAtPosition(nextPos)) {
        SetPosition3D(nextPos);
    }
    else {
        float newAngle = fmod(GetRotationAngle() + 180.0f, 360.0f);
        SetRotationAngle(newAngle);
    }
}
