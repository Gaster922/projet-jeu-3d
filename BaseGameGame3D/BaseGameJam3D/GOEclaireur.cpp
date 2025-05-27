#include "GOEclaireur.h"

LE::GOEclaireur::GOEclaireur(Vector3 position)
	: GOEnnemi(position, "3D/Archer.glb")
{
	SetPosition3D(position);
	SetScale({ 0.25f, 0.25f, 0.25f }); // marche pas
	SetName("Eclaireur");
}