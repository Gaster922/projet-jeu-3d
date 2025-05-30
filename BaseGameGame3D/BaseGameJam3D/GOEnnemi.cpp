#include "GOEnnemi.h"

LE::GOEnnemi::GOEnnemi(Vector3 position, string modelPath, string texturePath)
	: GO3DModel(modelPath, texturePath)
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
}

void LE::GOEnnemi::MoveLeft()
{
	Vector3 currentPosition = GetPosition3D();
	Vector3 newPosition = { currentPosition.x + 1.f, currentPosition.y, currentPosition.z };
	SetPosition3D(newPosition);
	SetRotationAngle(90.0f);
}

void LE::GOEnnemi::MoveRight()
{
	Vector3 newPosition = { GetPosition3D().x - 1.f, GetPosition3D().y, GetPosition3D().z };
	SetPosition3D(newPosition);
	SetRotationAngle(270.0f);
}

void LE::GOEnnemi::MoveForward()
{
	Vector3 newPosition = { GetPosition3D().x, GetPosition3D().y, GetPosition3D().z + 1.f };
	SetPosition3D(newPosition);
	SetRotationAngle(0);
}

void LE::GOEnnemi::MoveBackward()
{
	Vector3 newPosition = { GetPosition3D().x, GetPosition3D().y, GetPosition3D().z - 1.f };
	SetPosition3D(newPosition);
	SetRotationAngle(180.0f);
}