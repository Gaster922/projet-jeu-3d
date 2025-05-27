#pragma once

#include "GOEnnemi.h"

namespace LE
{
	class GOPatrouilleur : public GOEnnemi {
	public:
		GOPatrouilleur(Vector3 position);

		//virtual void PreUpdate() override;
	};
}