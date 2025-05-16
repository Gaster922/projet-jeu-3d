#pragma once

#include <string>
#include <functional>
#include <vector>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"
#include <LoopEngine/Global.h>

using namespace std;
namespace LE
{
	class GO3DBase: public GOComposite
	{
		protected:
			float _z = 0.f;
			float _Rotation = 0.f;
			Vector3 _Scale{LE::One3};
			Vector3 _RotationAxis = LE::Y3;
			Color _Color = WHITE;
			 
		public:
			GO3DBase(const string& InName = "GO3DBase");
			virtual ~GO3DBase();

			void SetPosition3D(const Vector3& InPosition);
			Vector3 GetPosition3D() const;
			Vector3 GetWorldPosition3D() const;

			void SetRotationAxis(const Vector3& InRotationAxis);
			Vector3 GetRotationAxis() const;

			void SetRotationAngle(float InRotationInDegree);
			float GetRotationAngle() const;

			void SetScale(const Vector3& InScale);
			Vector3 GetScale() const;
	};
}
