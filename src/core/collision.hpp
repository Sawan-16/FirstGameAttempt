#pragma once 
#include "raylib.h"
#include "resourcesmanager.hpp"

class collision
{
    public:
        bool isWalkable (float _x,float _y) const;
        void Init (const Image* _image);

    private:
        const Image* Img{};
};