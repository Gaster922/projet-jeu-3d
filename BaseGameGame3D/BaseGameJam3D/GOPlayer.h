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

		//virtual void PreUpdate() override;
	};
}