#pragma once

#include "GOEnnemi.h"
#include <memory>
#include "GOMap.h"

namespace LE
{
   class GOEclaireur : public GOEnnemi {
   private:
       char _direction;
       bool _canSeePlayer();
       void _fireLaser();
       Vector3 _getDirectionVector() const;
       bool IsWallAtPosition(const Vector3& position);

   public:
       GOEclaireur(Vector3 position, char direction);

       virtual void ExecuteTurn() override;
       void SetDirection(char direction) { _direction = direction; }
       char GetDirection() const { return _direction; }
       void SetMap(std::shared_ptr<GOMap> map) { _Map = map; }
       std::vector<Vector3> GetLaserAffectedTiles();
       bool _shouldFireLaser;
       bool ShouldFireLaser() const { return _shouldFireLaser; }


   protected:
       std::shared_ptr<GOMap> _Map;

   };
}