#include "GOCourseur.h"

LE::GOCourseur::GOCourseur(Vector3 position)
	: GOEnnemi(position, "3D/Amogus.glb")
{
	SetPosition3D(position);
	SetScale({ 5.f, 5.f, 5.f });
	SetName("Courseur");
	SetRotationAxis(Vector3{ 0.f, 1.f, 0.f }); // marche pas...
	SetRotationAngle(180.f);
}
