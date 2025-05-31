#pragma once

#include "GOEnnemi.h"
#include "GOMap.h"

namespace LE
{
	class GOTourette : public GOEnnemi
	{
	public:
		GOTourette(Vector3 position, bool turnClockWise);

		float GetRandomRotationAngle();
		virtual void ExecuteTurn() override;
		void SetMap(std::shared_ptr<GOMap> map) { _Map = map; }
		bool IsWallAtPosition(const Vector3& position);
		bool IsSamePosition(const Vector3& a, const Vector3& b);
		Vector3 _getDirectionVector() const;
		bool _canSeePlayer(float angle);
		void _fireLaser();
		void Rotate();
		std::vector<Vector3> GetLaserAffectedTiles();
		bool ShouldFireLaser() const { return _ShouldFireLaser; }
		
	protected:
		std::shared_ptr<GOMap> _Map;

	private:
		bool _TurnClockWise;
		bool _ShouldFireLaser = false;
	};
}