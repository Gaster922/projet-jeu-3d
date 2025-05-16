#pragma once

#include "GOPlancher.h"

using namespace std;

namespace LE
{
	class GOCaseArrivee : public GOPlancher {
	public:

		GOCaseArrivee(Vector3 position);

		virtual void PreUpdate() override; // TODO update spin coord
	};
}