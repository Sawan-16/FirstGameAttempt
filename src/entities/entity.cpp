#include "entity.hpp"
#include "resourcesmanager.hpp"
#include "GameInput.hpp"

entity::entity(Texture2D* tex)
{
    m_sprites.texture = tex;
}
Vector2 entity::get_entity_position()
{
    return m_transform.position;
}
