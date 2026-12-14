#pragma once
#include "raylib.h"
#include "transform2D.hpp"
#include "movementstate.hpp"

class collision;

struct movement
{
    float speed {150.0f};

    void update(transform2D *_transform, const MovementState& _movementstate , float delta ,const collision* _collision_map );
};