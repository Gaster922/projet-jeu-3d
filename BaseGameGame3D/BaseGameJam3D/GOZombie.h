#pragma once

#include "GOEnnemi.h"

namespace LE
{
	class GOZombie : public GOEnnemi {
	public:
		GOZombie(Vector3 position);

		//virtual void PreUpdate() override;
	};
}