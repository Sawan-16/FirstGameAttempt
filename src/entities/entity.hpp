#pragma once
#include "resourcesmanager.hpp"
#include "sprites.hpp"

// later I will have player class, npc class and emney class etc inhert from here 

class entity
{
    protected:
        sprites m_sprites;
        transform2D m_transform;

    public:
        entity(Texture2D* tex);   //constructor
        Vector2 get_entity_position();

};