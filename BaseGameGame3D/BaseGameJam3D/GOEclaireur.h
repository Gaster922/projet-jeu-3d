#pragma once

#include "GOEnnemi.h"

namespace LE
{
	class GOEclaireur : public GOEnnemi {
	public:
		GOEclaireur(Vector3 position);
		//virtual void PreUpdate() override;
	};
}