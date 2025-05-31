#pragma once

#include "LoopEngine/GameObject/GO3DBase.h"
#include "raylib.h"

namespace LE
{
    class GOLaser : public GO3DBase
    {
    private:
        Vector3 _startPos;
        Vector3 _endPos;
        float _lifeTime;
        float _maxLifeTime;
        Color _color;
        float _radius;

    public:
        GOLaser(const Vector3& startPos, const Vector3& endPos, float lifeTime = 0.5f);
        virtual ~GOLaser();

        virtual void PreUpdate() override;
        virtual void Draw3D() override;

        bool IsExpired() const { return _lifeTime <= 0; }
    };
}