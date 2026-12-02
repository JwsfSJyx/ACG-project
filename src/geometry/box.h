#pragma once
#include "core/ray.h"
struct Box { Vec3 minimum, maximum; int material; };
struct Hit { double distance; Vec3 position, normal; int material; };
