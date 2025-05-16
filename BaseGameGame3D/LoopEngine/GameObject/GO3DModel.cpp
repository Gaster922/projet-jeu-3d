#include <numeric>

#include "LoopEngine/Logger.h"
#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GO3DModel.h"

LE::GO3DModel::GO3DModel(const string& InModelPath, const string& InDiffusePath)
	:GO3DBase(InModelPath)
	,_ModelPath(InModelPath)
{
	_texturePaths[MATERIAL_MAP_DIFFUSE] = InDiffusePath;
}

LE::GO3DModel::GO3DModel(const string& InModelPath, const string IntexturePaths[kMaterialChannel])
	:GO3DBase(InModelPath)
{
	for (int i = 0; i < kMaterialChannel; ++i)
	{
		_texturePaths[i] = IntexturePaths[i];
	}
}

LE::GO3DModel::~GO3DModel()
{
}

void LE::GO3DModel::Load()

{
	if (!_ModelPath.empty())
	{
		_Model = LE::LoadModel(_ModelPath,true);
		for (int i = 0; i < kMaterialChannel; ++i)
		{
			if (!_texturePaths[i].empty())
			{
				_firstMaterialChannels[i] = LE::LoadTexture(_texturePaths[i]);
				_Model.materials[0].maps[i].texture = _firstMaterialChannels[i];
			}
		}
	}
}

void LE::GO3DModel::Unload()
{
}

void LE::GO3DModel::Draw3D()
{
	GOComposite::Draw3D();
	if (IsLoaded())
	{
		const Vector3 worldPos = GetWorldPosition3D();
		DrawModelEx(_Model, worldPos, _RotationAxis, _Rotation, _Scale, _Color);
	}
}

void LE::GO3DModel::DrawDebug3D()
{
	GOComposite::DrawDebug3D();
	if (IsLoaded())
	{
		DrawModelWiresEx(_Model, GetWorldPosition3D(), _RotationAxis, _Rotation, _Scale, _Color);
		DrawCoordinateSystem(GetWorldPosition3D(), 1.f);
	}
}
