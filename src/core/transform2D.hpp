#pragma once 
#include "raylib.h"
#include "movementState.hpp"

enum class dir;
enum class movement_state;
struct transform2D{

    public:
    Vector2 position={ 0, 0};
    float scale = 1.0f;
    dir dir_facing = dir::forward;
    movement_state state = movement_state::idle;
    
};