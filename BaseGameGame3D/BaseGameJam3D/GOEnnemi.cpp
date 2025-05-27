#include "GOEnnemi.h"

LE::GOEnnemi::GOEnnemi(Vector3 position, string modelPath, string texturePath)
	: GO3DModel(modelPath, texturePath)
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
}
