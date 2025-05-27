#include "GOZombie.h"

LE::GOZombie::GOZombie(Vector3 position)
	: GOEnnemi(position, "3D/Zombie.glb")
{
	SetPosition3D(position);
	SetScale({ 1.f, 1.f, 1.f });
	SetName("Zombie");
}