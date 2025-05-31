#pragma once

#include "LoopEngine/GameObject/GO3DModel.h"

using namespace std;

namespace LE
{
	class GOPlayer : public GO3DModel {
	public:
		GOPlayer(Vector3 position);

		void MoveLeft();
		void MoveRight();
		void MoveForward();
		void MoveBackward();
		bool IsHitByLaser() const { return _isHitByLaser; }
		void SetHitByLaser(bool hit) { _isHitByLaser = hit; }

	private:
		bool _isHitByLaser = false;

		//virtual void PreUpdate() override;
	};
}