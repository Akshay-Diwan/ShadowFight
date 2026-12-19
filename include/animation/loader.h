#pragma once

#include "animation/Animation.h"
#include "glm/glm.hpp"
#include <string>

AnimationFrame loadInitialIdleFrame();
AnimationFrame createAbsoluteFrame(const AnimationFrame& idleFrame, const AnimationFrame& deltaFrame, const glm::vec3 offset);
Animation loadAnimation(const std::string& filename, const AnimationFrame& idleFrame);