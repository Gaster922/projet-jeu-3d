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
		//bool IsPlayerInSight();
		bool _canSeePlayer(float direction);
		Vector3 _getDirectionVector() const;
		void _fireLaser();
		
	protected:
		std::shared_ptr<GOMap> _Map;

	private:
		bool _TurnClockWise;
	};
}