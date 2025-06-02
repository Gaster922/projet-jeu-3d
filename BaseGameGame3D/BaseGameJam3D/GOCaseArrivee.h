#pragma once

#include "GOPlancher.h"

using namespace std;

namespace LE
{
	class GOCaseArrivee : public GO3DModel {
	public:

		GOCaseArrivee(Vector3 position);

		virtual void PreUpdate() override; // TODO update spin coord
	};
}