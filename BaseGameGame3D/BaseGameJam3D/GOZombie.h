#pragma once

#include "GOEnnemi.h"
#include "GOMAP.h"
#include "LoopEngine/Global.h"
#include <memory>
#include <vector>


namespace LE
{
    class GOZombie : public GOEnnemi {
    private:
        bool _shouldMove = false; // Alterne entre tourner et bouger

    protected:
        std::shared_ptr<GOMap> _Map;


    public:
        GOZombie(Vector3 position);

        virtual void PreUpdate() override;
        bool IsPositionFree(const Vector3& position);
        float GetRandomRotationAngle();
        Vector3 GetNextPositionFromRotation(const Vector3& currentPos);

        void SetMap(std::shared_ptr<GOMap> map) { _Map = map; }
        std::shared_ptr<GOMap> GetMap() const { return _Map; }
        bool IsWallAtPosition(const Vector3& position);

        virtual void ExecuteTurn();



    };
}