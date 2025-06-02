#include "GOCaseArrivee.h"

LE::GOCaseArrivee::GOCaseArrivee(Vector3 position)
	: GOPlancher(position)
{
	SetColor(RED); // NOT SHOWING
	SetRotationAxis({ 0.f, 1.f, 0.f });
}

void LE::GOCaseArrivee::PreUpdate()
{
	SetRotationAngle(GetRotationAngle() + 1);
}
