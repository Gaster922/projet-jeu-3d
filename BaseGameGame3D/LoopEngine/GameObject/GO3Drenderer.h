#pragma once

#include <string>
#include <functional>
#include <vector>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/TimerCallback.h"
#include "LoopEngine/GameObject/GOSimpleTexture.h"
#include "LoopEngine/GameObject/GO3DBase.h"

using namespace std;
namespace LE
{
	class GO3DRenderer: public GO3DBase
	{
		protected:
			std::function<void(GO3DRenderer& self)> _RenderingCallback = nullptr;

		public:

			GO3DRenderer(const string& InObjectName, std::function<void(GO3DRenderer& self)> In3DRenderingCallback);
			virtual ~GO3DRenderer();

			virtual void Draw3D() override;
			virtual void DrawDebug() override {}
	};
}
