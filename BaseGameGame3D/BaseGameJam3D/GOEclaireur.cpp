#include "GOEclaireur.h"
#include "GOMAP.h"
#include "GOPlayer.h"
#include "LoopEngine/Global.h"
#include "GOLaser.h"



LE::GOEclaireur::GOEclaireur(Vector3 position, char direction)
	: GOEnnemi(position, "3D/Archer.glb"),_direction(direction), _shouldFireLaser(false)
{
    SetPosition3D(position);
    SetScale({ 1.f, 1.f, 1.f });
    SetName("Eclaireur");

    switch (_direction) {
    case 'i': SetRotationAngle(0.0f); break;    
    case 'j': SetRotationAngle(270.0f); break;  
    case 'k': SetRotationAngle(180.0f); break;  
    case 'l': SetRotationAngle(90.0f); break;  
    }
}

Vector3 LE::GOEclaireur::_getDirectionVector() const
{
    switch (_direction) {
    case 'i': return Vector3{ 0.0f, 0.0f, 1.0f };   
    case 'j': return Vector3{ -1.0f, 0.0f, 0.0f };  
    case 'k': return Vector3{ 0.0f, 0.0f, -1.0f };  
    case 'l': return Vector3{ 1.0f, 0.0f, 0.0f };  
    default: return Vector3{ 0.0f, 0.0f, 1.0f };
    }
}

bool LE::GOEclaireur::IsWallAtPosition(const Vector3& position)
{
    if (!_Map) return false;

    Vector2 gridPos = _Map->WorldToGridPosition(position);
    int gridX = static_cast<int>(gridPos.x);
    int gridZ = static_cast<int>(gridPos.y);

    return _Map->IsWallAt(gridX, gridZ);
}


bool LE::GOEclaireur::_canSeePlayer()
{
    if (!_Map) return false;

    auto player = _Map->GetPlayer();
    if (!player) return false;

    Vector3 myPos = GetPosition3D();
    Vector3 playerPos = player->GetPosition3D();
    Vector3 direction = _getDirectionVector();

    bool inLine = false;

    if (_direction == 'i' || _direction == 'k') {
        if (std::abs(myPos.x - playerPos.x) < 0.1f) {
            float diff = playerPos.z - myPos.z;
            inLine = (_direction == 'i' && diff > 0) || (_direction == 'k' && diff < 0);
        }
    }
    else { 
        if (std::abs(myPos.z - playerPos.z) < 0.1f) {
            float diff = playerPos.x - myPos.x;
            inLine = (_direction == 'l' && diff > 0) || (_direction == 'j' && diff < 0);
        }
    }

    if (!inLine) return false;

    Vector3 checkPos = myPos;
    checkPos.x += direction.x; 
    checkPos.z += direction.z;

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

        checkPos.x += direction.x;
        checkPos.z += direction.z;

        if (std::abs(checkPos.x) > 50 || std::abs(checkPos.z) > 50) {
            return false;
        }
    }
}

void LE::GOEclaireur::_fireLaser()
{
    LOG("Eclaireur tire un laser dans la direction " + std::string(1, _direction), TLevel::eINFO);

    Vector3 startPos = GetPosition3D();
    Vector3 direction = _getDirectionVector();
    Vector3 currentPos = startPos;
    currentPos.x += direction.x;
    currentPos.z += direction.z;

    Vector3 endPos = currentPos;

    while (true) {
        if (IsWallAtPosition(currentPos)) break;

        bool hitEnemy = false;
        auto enemies = _Map->GetEnemies();
        for (const auto& enemy : enemies) {
            if (enemy.get() != this) {
                Vector3 enemyPos = enemy->GetPosition3D();
                if (std::abs(currentPos.x - enemyPos.x) < 0.1f &&
                    std::abs(currentPos.z - enemyPos.z) < 0.1f) {
                    hitEnemy = true;
                    break;
                }
            }
        }

        if (hitEnemy) break;

        auto player = _Map->GetPlayer();
        if (player) {
            Vector3 playerPos = player->GetPosition3D();
            if (std::abs(currentPos.x - playerPos.x) < 0.5f &&
                std::abs(currentPos.z - playerPos.z) < 0.5f) {
                player->SetHitByLaser(true);
                LOG("Le joueur a été touché par le laser de l'éclaireur!", TLevel::eWARNING);
                break;
            }
        }

        endPos = currentPos;

        currentPos.x += direction.x;
        currentPos.z += direction.z;

        if (std::abs(currentPos.x) > 50 || std::abs(currentPos.z) > 50) {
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


std::vector<Vector3> LE::GOEclaireur::GetLaserAffectedTiles() {
    std::vector<Vector3> affectedTiles;

    if (!_Map || !_shouldFireLaser) return affectedTiles;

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

        bool hitObstacle = false;
        auto enemies = _Map->GetEnemies();
        for (const auto& enemy : enemies) {
            if (enemy.get() != this) {
                Vector3 enemyPos = enemy->GetPosition3D();
                if (std::abs(nextPos.x - enemyPos.x) < 0.1f &&
                    std::abs(nextPos.z - enemyPos.z) < 0.1f) {
                    hitObstacle = true;
                    break;
                }
            }
        }

        if (hitObstacle) break;

        currentPos = nextPos;

        if (std::abs(currentPos.x) > 50 || std::abs(currentPos.z) > 50) {
            break;
        }
    }

    return affectedTiles;
}

 

void LE::GOEclaireur::ExecuteTurn()
{
    if (_shouldFireLaser) {
        _fireLaser();
        _shouldFireLaser = false;
    }
    else {
        if (_canSeePlayer()) {

            _shouldFireLaser = true;
        }
    }
}

