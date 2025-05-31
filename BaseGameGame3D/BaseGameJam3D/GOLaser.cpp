#include "GOLaser.h"
#include "LoopEngine/Global.h"
#include "raymath.h"

LE::GOLaser::GOLaser(const Vector3& startPos, const Vector3& endPos, float lifeTime)
    : GO3DBase("Laser"),
    _startPos(startPos),
    _endPos(endPos),
    _lifeTime(lifeTime),
    _maxLifeTime(lifeTime),
    _color(RED),
    _radius(0.1f)
{
    _startPos.y = 0.5f;
    _endPos.y = 0.5f;
}

LE::GOLaser::~GOLaser()
{
}

void LE::GOLaser::PreUpdate()
{
    GO3DBase::PreUpdate();

    _lifeTime -= GetFrameTime();

    if (_lifeTime <= 0) {
        Destroy();
    }
}

void LE::GOLaser::Draw3D()
{
    GO3DBase::Draw3D();

    float alpha = (_lifeTime / _maxLifeTime);
    Color laserColor = _color;
    laserColor.a = (unsigned char)(255 * alpha);

    float pulse = sinf(GetTime() * 10.0f) * 0.02f + 1.0f;
    float currentRadius = _radius * pulse;

    DrawCylinderEx(_startPos, _endPos, currentRadius, currentRadius * 0.8f, 8, laserColor);

    Color glowColor = laserColor;
    glowColor.a = (unsigned char)(100 * alpha);
    DrawCylinderEx(_startPos, _endPos, currentRadius * 2.0f, currentRadius * 1.8f, 8, glowColor);

    DrawSphere(_startPos, currentRadius * 1.5f, laserColor);
    DrawSphere(_endPos, currentRadius * 1.5f, laserColor);

    if (alpha > 0.5f) {
        Vector3 direction = Vector3Subtract(_endPos, _startPos);
        float length = Vector3Length(direction);
        direction = Vector3Normalize(direction);

        int numParticles = (int)(length * 2);
        for (int i = 0; i < numParticles; i++) {
            float t = (float)i / numParticles;
            Vector3 pos = Vector3Lerp(_startPos, _endPos, t);

            pos.x += (GetRandomValue(-10, 10) / 1000.0f) * pulse;
            pos.z += (GetRandomValue(-10, 10) / 1000.0f) * pulse;

            DrawSphere(pos, currentRadius * 0.3f, laserColor);
        }
    }
}