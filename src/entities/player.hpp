#pragma once
#include "raylib.h"
#include "resourcesmanager.hpp"
#include "movement.hpp"
#include "GameInput.hpp"
#include "entity.hpp"

class player : public entity
{
public:
    player(Texture2D* _tex);
    player(Texture2D* _tex, float fh, float fw, int fc ,SPRITES_ID sprites);
    void draw();
    Vector2 get_player_position();
    void set_player_position(Vector2 vec);
    void update( float delta );
    void set_collision_map(const collision* _collision);
private:
    movement m_movement;                // all entity private obj have m_ naming 
    const collision* m_collision_map;  
};
