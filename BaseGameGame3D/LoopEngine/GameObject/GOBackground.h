#pragma once
#include <functional>
#include <memory>
#include <string>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"

namespace LE
{
	class GOBackground : public GOComposite
	{
		protected:
			Texture _Texture{};
			Color _Tint = WHITE;
			float _Scale = 1.0f;
			std::string _FilePathToLoad;

		public:
			GOBackground(const std::string& InImageFileName,const std::string& InName = "GOBackground");
			virtual ~GOBackground();

			void SetScale(float InScale);
			float GetScale() const;

			void SetColorTint(const Color& InColorTint);
			const Color& GetColorTint() const;

			virtual void Load();
			virtual void Unload();

			virtual void Draw2DBackground() override;
	};
}

