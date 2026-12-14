#pragma once
#include "resourcesmanager.hpp"
#include "sprites.hpp"

class entity
{
    protected:
        sprites m_sprites;
        transform2D m_transform;

    public:
        entity(Texture2D* tex);   //constructor
        Vector2 get_entity_position();

};