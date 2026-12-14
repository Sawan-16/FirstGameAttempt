#include "movement.hpp"
#include "collision.hpp"
#include "movementState.hpp"


void movement::update(transform2D *_transform,const MovementState& _movementstate , float delta, const collision* _collision_map){

     float Newx = _transform->position.x + _movementstate.movedir.x *speed *delta ;
     float NewY = _transform->position.y + _movementstate.movedir.y *speed *delta ;

    // _transform->rotation = _movementstate.aimAngle;
    _transform->dir_facing = _movementstate.dir_facing;
    _transform->state = _movementstate.state;

    if( _collision_map )
    {
        if( _collision_map->isWalkable(Newx,_transform->position.y))
        {
            _transform->position.x =Newx ;
        }

        if(_collision_map->isWalkable(_transform->position.x,NewY))
        {
            _transform->position.y = NewY ;
        }
    }
    else{
        _transform->position.x = Newx;
        _transform->position.y = NewY;
    }
}
