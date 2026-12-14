#include "GameInput.hpp"
#include "raymath.h"
#include "resourcesmanager.hpp"

void GameInput::update()
{
   Vector2 d = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_D))      { d.x =  1.0f; _state.dir_facing = dir::right   ; _state.state = movement_state::running;}
    else if (IsKeyDown(KEY_A)) { d.x = -1.0f; _state.dir_facing = dir::left    ; _state.state = movement_state::running;}
    else if (IsKeyDown(KEY_S)) { d.y =  1.0f; _state.dir_facing = dir::backward; _state.state = movement_state::running;}
    else if (IsKeyDown(KEY_W)) { d.y = -1.0f; _state.dir_facing = dir::forward ; _state.state = movement_state::running;}

    _state.movedir = d;
    _state.state = (d.x != 0.0f || d.y != 0.0f) ? movement_state::running : movement_state::idle;

}