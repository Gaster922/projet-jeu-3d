#pragma once

#include "GOEnnemi.h"

namespace LE
{
	class GOCourseur : public GOEnnemi {
	public:
		GOCourseur(Vector3 position);
		//virtual void PreUpdate() override;
	};
}