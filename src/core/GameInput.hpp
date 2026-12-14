#pragma once
#include "raylib.h"
#include "movementstate.hpp"

class GameInput
{
public:
    static GameInput& instance()
    {
        static GameInput inst;
        return inst;
    }
    GameInput& operator=(const GameInput&) = delete; // deleting the assignment operator 
    GameInput (const GameInput&) = delete;  // deleting the copy constructor

    MovementState& get_state(){ return _state;}
    void update();

private:
    GameInput() = default; // so that constructor can't be used to create another instance of this class 
    MovementState _state = {}; 
};

namespace GI
{
    inline GameInput& get(){ return GameInput::instance();} // inline keyword ? tells the complier to merge defination of other function of same name 
    // still did n't get why use inline here cuz we are not going to create other function with same name 
}
