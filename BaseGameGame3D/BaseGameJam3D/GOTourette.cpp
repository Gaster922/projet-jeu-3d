#include "GOTourette.h"

LE::GOTourette::GOTourette(Vector3 position)
	: GOEnnemi(position, "3D/Turret.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Tourette");
}