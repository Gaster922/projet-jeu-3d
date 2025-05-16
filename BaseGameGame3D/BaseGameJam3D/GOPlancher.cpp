#include "GOPlancher.h"

LE::GOPlancher::GOPlancher(Vector3 position)
	: GO3DModel("3D/floor.mtl", "3D/cube_diffuse.png")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
}
