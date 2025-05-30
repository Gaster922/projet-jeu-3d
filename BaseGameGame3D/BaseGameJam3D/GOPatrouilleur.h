#pragma once

#include "GOEnnemi.h"
#include "GOMap.h"

namespace LE
{
    class GOPatrouilleur : public GOEnnemi
    {
    public:
        GOPatrouilleur(Vector3 position);
        Vector3 GetNextPositionFromRotation(const Vector3& currentPos);
        virtual void ExecuteTurn() override;
        bool IsWallAtPosition(const Vector3& position);
        float TurnAround();
        void SetMap(std::shared_ptr<GOMap> map) { _Map = map; }

    protected:
        std::shared_ptr<GOMap> _Map;
    };
}
