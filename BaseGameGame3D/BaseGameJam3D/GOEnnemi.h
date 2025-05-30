#pragma once

#include "LoopEngine/GameObject/GO3DModel.h"


using namespace std;

namespace LE
{
	class GOEnnemi : public GO3DModel{


	public:
		GOEnnemi(Vector3 position, string modelPath, string texturePath = "");

		void MoveLeft();
		void MoveRight();
		void MoveForward();
		void MoveBackward();

		virtual void ExecuteTurn() {};
	};
}