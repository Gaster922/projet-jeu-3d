#pragma once

#include <string>
#include <functional>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"

using namespace std;
namespace LE
{
	class GOCamera3D : public GOComposite
	{
		protected:
			Camera3D _Camera;

		public:
			GOCamera3D();
			GOCamera3D(const Camera3D& InCamera);
			virtual ~GOCamera3D() {}

			Camera3D& GetCameraRef();

			virtual void PreUpdate() override;
			virtual void DrawDebug() override;
	};
}
