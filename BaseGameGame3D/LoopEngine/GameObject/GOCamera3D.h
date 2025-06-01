#pragma once

#include <string>
#include <functional>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"
#include "../BaseGameGame3D/BaseGameJam3D/GOPlayer.h"
#include "../BaseGameGame3D/BaseGameJam3D/GOMap.h"

using namespace std;
namespace LE
{
	class GOCamera3D : public GOComposite
	{
		private:
			shared_ptr<GOPlayer> _TargetPlayer = nullptr;
			bool _PlayerLinked = false;
			shared_ptr<GOMap> _Map = nullptr;
			Vector3 _Offset = { 15.f, 15.f, -8.f };

		protected:
			Camera3D _Camera;

		public:
			GOCamera3D();
			GOCamera3D(const Camera3D& InCamera);
			virtual ~GOCamera3D() {}

			Camera3D& GetCameraRef();

			virtual void PreUpdate() override;
			virtual void DrawDebug() override;

			void SetTargetPlayer(shared_ptr<GOPlayer> target) { _TargetPlayer = target; }
			void SetMap(shared_ptr<GOMap> map) { _Map = map; }
	};
}
