#include "LoopEngine/Logger.h"
#include "LoopEngine/Engine.h"
#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GOBackground.h"

LE::GOBackground::GOBackground(const std::string& InImageFileName, const std::string& InName)
	:_FilePathToLoad(InImageFileName)
	,GOComposite(InName)
{
	if (InImageFileName.empty())
	{
		LOG("GOBackground nomme " + _Name + " a un nom de fichier image vide à charger.", TLevel::eERROR);
	}

	if (!FileExists(InImageFileName.c_str()))
	{
		LOG("GOBackground nomme " + _Name + " a un nom vers un fichier qui n'existe pas.", TLevel::eWARNING);
	}
}

LE::GOBackground::~GOBackground()
{
	if (_IsLoaded)
	{
		Unload();
	}
}


void LE::GOBackground::SetScale(float InScale)
{
	_Scale = InScale;
}

float LE::GOBackground::GetScale() const
{
	return _Scale;
}

void LE::GOBackground::SetColorTint(const Color& InColorTint)
{
	_Tint = InColorTint;
}

const Color& LE::GOBackground::GetColorTint() const
{
	return _Tint;
}

void LE::GOBackground::Load()
{
	GOComposite::Load();
	if (_IsLoaded)
	{
		LOG("GOSimpleTexture nomme " + _Name + " est deja charge.", TLevel::eWARNING);
		return;
	}
	_Texture = LE::LoadTexture(_FilePathToLoad);
	_IsLoaded = true;
}

void LE::GOBackground::Unload()
{
	if (_IsLoaded)
	{
		_IsLoaded = false;
	}
	else
	{
		LOG("GOSimpleTexture nomme " + _Name + " n'est pas charge et ne peut etre dechargee.", TLevel::eWARNING);
	}
	GOComposite::Unload();
}

void LE::GOBackground::Draw2DBackground()
{
	GOComposite::Draw2D();
	Rectangle source = { 0, 0, (float)_Texture.width, (float)_Texture.height };
	Rectangle dest = { GetWorldPosition().x, GetWorldPosition().y, _CollisionBox.width * _Scale, _CollisionBox.height * _Scale };
	Vector2 pivot = { _CollisionBox.width * 0.5f * _Scale, _CollisionBox.height * 0.5f * _Scale };

	if (_IsLoaded)
	{
		DrawTexturePro(_Texture, source, dest, pivot, 0.f, WHITE);
	}
	else
	{
		DrawRectanglePro(_CollisionBox, pivot,0.f, _Tint);
	}
}