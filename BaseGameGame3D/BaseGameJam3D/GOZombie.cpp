#include "GOZombie.h"
#include <random>

LE::GOZombie::GOZombie(Vector3 position)
    : GOEnnemi(position, "3D/Zombie.glb")
{
    SetPosition3D(position);
    SetScale({ 1.f, 1.f, 1.f });
    SetName("Zombie");

    // Face dans une direction au hasard au départ
    SetRotationAngle(GetRandomRotationAngle()); 
}

void LE::GOZombie::PreUpdate()
{

   
}



bool LE::GOZombie::IsPositionFree(const Vector3& position)
{
    // Vérifier si la position est un mur
    if (IsWallAtPosition(position)) {
        return false;
    }

    // Vérifier s'il y a un autre ennemi à cette position
    auto enemies = GetMap()->GetEnemies();
    for (const auto& enemy : enemies) {
        if (enemy.get() != this) { // Ne pas vérifier contre soi-même
            Vector3 enemyPos = enemy->GetPosition3D();
            if (std::abs(enemyPos.x - position.x) < 0.1f &&
                std::abs(enemyPos.z - position.z) < 0.1f) {
                return false;
            }
        }
    }

    // Vérifier s'il y a le joueur à cette position
    auto player = GetMap()->GetPlayer();
    if (player) {
        Vector3 playerPos = player->GetPosition3D();
        if (std::abs(playerPos.x - position.x) < 0.1f &&
            std::abs(playerPos.z - position.z) < 0.1f) {
            return false;
        }
    }

    return true;
}

float LE::GOZombie::GetRandomRotationAngle()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 3);

    switch (dis(gen)) {
    case 0: return 0.0f;    // Nord
    case 1: return 90.0f;   // Est
    case 2: return 180.0f;  // Sud
    case 3: return 270.0f;  // Ouest
    default: return 0.0f;
    }
}

Vector3 LE::GOZombie::GetNextPositionFromRotation(const Vector3& currentPos)
{
    Vector3 newPos = currentPos;
    float angle = GetRotationAngle();

    if (angle == 0.0f) { // Nord
        newPos.z += 1.0f;
    }
    else if (angle == 90.0f) { // Est  
        newPos.x -= 1.0f;
    }
    else if (angle == 180.0f) { // Sud
        newPos.z -= 1.0f;
    }
    else if (angle == 270.0f) { // Ouest
        newPos.x += 1.0f;
    }

    return newPos;
}

bool LE::GOZombie::IsWallAtPosition(const Vector3& position)
{
    if (!_Map) return false;

    Vector2 gridPos = _Map->WorldToGridPosition(position);
    int gridX = static_cast<int>(gridPos.x);
    int gridZ = static_cast<int>(gridPos.y);

    return _Map->IsWallAt(gridX, gridZ);
}

void LE::GOZombie::ExecuteTurn()
{
    if (!_shouldMove) {
        SetRotationAngle(GetRandomRotationAngle());
        _shouldMove = true;
    }
    else {
        Vector3 currentPos = GetPosition3D();
        Vector3 newPos = GetNextPositionFromRotation(currentPos);

        if (IsPositionFree(newPos)) {
            SetPosition3D(newPos);
        }
        _shouldMove = false;
    }
}
