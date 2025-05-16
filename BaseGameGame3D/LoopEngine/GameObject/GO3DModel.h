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
			float _z = 0.f;
			float _Rotation = 0.f;
			//Vector3 _Scale{LE::One3};
			//Vector3 _RotationAxis = LE::Y3;
			Vector3 _Scale{ 1.0f, 1.0f, 1.0f };
			Vector3 _RotationAxis{ 0.0f, 1.0f, 0.0f };
			Color _Color = WHITE;
			 

		public:

			GO3DModel(const string& InModelPath = "", const string& InDiffusePath = ""s);
			GO3DModel(const string& InModelPath, const string IntexturePaths[kMaterialChannel]);
			virtual ~GO3DModel();

			void SetPosition3D(const Vector3& InPosition);
			Vector3 GetPosition3D() const;
			Vector3 GetWorldPosition3D() const;

			void SetRotationAxis(const Vector3& InRotationAxis);
			Vector3 GetRotationAxis() const;

			void SetRotationAngle(float InRotationInDegree);
			float GetRotationAngle() const;

			void SetScale(const Vector3& InScale);
			Vector3 GetScale() const;

			void SetColor(Color color);

			virtual void Load() override;
			virtual void Unload() override;
			virtual void Draw3D() override;
			virtual void DrawDebug3D() override;
			virtual void DrawDebug() override {}
	};
}
