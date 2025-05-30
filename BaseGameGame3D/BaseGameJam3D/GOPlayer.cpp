#include "GOPlayer.h"

LE::GOPlayer::GOPlayer(Vector3 position)
	: GO3DModel("3D/Punk.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Player");
}

void LE::GOPlayer::MoveLeft()
{
	Vector3 currentPosition = GetPosition3D();
	Vector3 newPosition = { currentPosition.x + 1.f, currentPosition.y, currentPosition.z };
	SetPosition3D(newPosition);
	SetRotationAngle(90.0f);
}

void LE::GOPlayer::MoveRight()
{
	Vector3 newPosition = { GetPosition3D().x - 1.f, GetPosition3D().y, GetPosition3D().z };
	SetPosition3D(newPosition);
	SetRotationAngle(270.0f);
}

void LE::GOPlayer::MoveForward()
{
	Vector3 newPosition = { GetPosition3D().x, GetPosition3D().y, GetPosition3D().z + 1.f };
	SetPosition3D(newPosition);
	SetRotationAngle(0);
}

void LE::GOPlayer::MoveBackward()
{
	Vector3 newPosition = { GetPosition3D().x, GetPosition3D().y, GetPosition3D().z - 1.f };
	SetPosition3D(newPosition);
	SetRotationAngle(180.0f);
}