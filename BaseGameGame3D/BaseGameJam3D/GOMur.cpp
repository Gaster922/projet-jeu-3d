#include "GOMur.h"

LE::GOMur::GOMur(Vector3 position)
	: GO3DModel("3D/wall.mtl", "3D/Tex_Wall.png")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
}
