#pragma once

#include <string>
#include <functional>
#include <vector>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GO3DBase.h"
#include "LoopEngine/GameObject/GOComposite.h"

using namespace std;
namespace LE
{
	class GO3DModel: public GO3DBase
	{
		protected:
			static constexpr unsigned int kMaterialChannel = 10;

			string _ModelPath = ""s;
			Model _Model{};
			string _texturePaths[kMaterialChannel] {""s};
			Texture _firstMaterialChannels[kMaterialChannel]{ {} };

		public:

			GO3DModel(const string& InModelPath = "", const string& InDiffusePath = ""s);
			GO3DModel(const string& InModelPath, const string IntexturePaths[kMaterialChannel]);
			virtual ~GO3DModel();

			virtual void Load() override;
			virtual void Unload() override;
			virtual void Draw3D() override;
			virtual void DrawDebug3D() override;
			virtual void DrawDebug() override {}
	};
}
