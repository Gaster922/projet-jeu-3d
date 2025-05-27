#include "GOPlancher.h"

LE::GOPlancher::GOPlancher(Vector3 position)
	: GO3DModel("3D/FloorTile.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Plancher");
}
