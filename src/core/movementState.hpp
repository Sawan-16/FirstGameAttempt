#pragma once
#include "raylib.h"

enum class dir
{
    left,
    right,
    forward,
    backward

};
enum class movement_state
{
    running,
    idle
};
struct MovementState 
{
    Vector2 movedir ={ 0.0f, 0.0f};
    dir dir_facing = dir::forward;
    movement_state state = movement_state::idle;

};