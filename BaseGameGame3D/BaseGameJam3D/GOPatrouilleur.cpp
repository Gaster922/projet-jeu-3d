#include "GOPatrouilleur.h"

LE::GOPatrouilleur::GOPatrouilleur(Vector3 position)
	: GOEnnemi(position, "3D/Patroller.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Patrouilleur");
}
