#pragma once
#include <functional>
#include <memory>
#include <string>
#include "raylib.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/GameObject/GOComposite.h"

namespace LE
{
	class GOMap : public GOComposite
	{
	protected:
		Texture _Texture{};
		Color _Tint = WHITE;
		float _Scale = 1.0f;
		std::string _FilePathToLoad;

	public:
		GOMap(const std::string& InMapFileName, const std::string& InLevelName );
		virtual ~GOMap();

		virtual void Load();
		virtual void Unload();
	};
}

