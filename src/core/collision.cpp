#include "collision.hpp"
#include <algorithm>

bool collision::isWalkable(float _x,float _y)const
{
    if(!Img || !Img->data)
    {
        return false;
    }

    int px = static_cast<int>(_x);
    int py = static_cast<int>(_y);
    
    if( px < 0 || px >= Img->width || py < 0 || py >= Img->height ) return false ;

    Color col = GetImageColor(*Img,px,py);
    return (std::min({col.r,col.b,col.g}) >= GameConfig::WALKABLE_THRESHOLD );
}

void collision::Init(const Image* _image)
{
    Img={_image};
}