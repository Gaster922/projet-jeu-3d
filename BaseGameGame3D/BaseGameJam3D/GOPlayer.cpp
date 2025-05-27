#include "GOPlayer.h"

LE::GOPlayer::GOPlayer(Vector3 position)
	: GO3DModel("3D/Punk.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Player");
}