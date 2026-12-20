#include "ui/effects/animation_value.h"

#include <cmath>

namespace anim {

transition materialSpatial = [](float64 delta, float64 dt) {
	if (dt >= 1.) {
		return delta;
	}
	constexpr auto damping = 7.;
	constexpr auto frequency = 9.;
	return delta * (1. - std::exp(-damping * dt) * (
		std::cos(frequency * dt)
		+ (damping / frequency) * std::sin(frequency * dt)));
};

}
