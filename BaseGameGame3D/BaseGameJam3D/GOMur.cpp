#include "GOMur.h"

LE::GOMur::GOMur(Vector3 position)
	: GO3DModel("3D/Wall.glb")
{
	SetPosition3D(position);
	SetScale({ 100.f, 100.f, 100.f });
	SetName("Mur");
}
