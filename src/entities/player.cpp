#include <player.hpp>
#include <raylib.h>


player::player(Texture2D* _tex)
:entity(_tex)
{
}
player::player(Texture2D* _tex, float fh, float fw, int fc ,SPRITES_ID sprites)
:entity(_tex)
{
    m_sprites.Init(_tex, fh, fw, fc,(Vector2){0,0}, sprites );
}

void player::draw()
{
    entity::m_sprites.Draw(m_transform);
}
Vector2 player::get_player_position()
{
    return get_entity_position();
}
void player::set_player_position(Vector2 vec)
{
    m_transform.position = vec;
}
void player::update( float delta )
{
    m_movement.update(&m_transform, GI::get().get_state() , delta ,m_collision_map);  // movement and collision
    m_sprites.sprites::update(m_transform , delta );  // updates the animation 
}
void player::set_collision_map(const collision* _collision)
{
    m_collision_map = _collision;
}