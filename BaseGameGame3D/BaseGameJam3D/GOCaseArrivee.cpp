#include "GOCaseArrivee.h"

LE::GOCaseArrivee::GOCaseArrivee(Vector3 position)
	: GOPlancher(position)
{
	SetColor(BLUE);
	SetRotationAxis({ 1.f, 0.f, 0.f });
	// TODO changer aussi son modele
}

void LE::GOCaseArrivee::PreUpdate()
{
	//Get delta time and update rotation angle
	SetRotationAngle(15.f);
}
