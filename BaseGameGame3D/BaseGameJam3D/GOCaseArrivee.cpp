#include "GOCaseArrivee.h"

LE::GOCaseArrivee::GOCaseArrivee(Vector3 position)
	: GO3DModel("3D/Finish.glb")
{
	SetPosition3D(position);
	SetColor(BLUE);
	SetName("CaseArrivee");

}

void LE::GOCaseArrivee::PreUpdate()
{
	float currentAngle = GetRotationAngle();
	SetRotationAngle(currentAngle + 15.f * GetFrameTime());
}
