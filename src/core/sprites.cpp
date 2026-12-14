#include "sprites.hpp"
#include "transform2D.hpp"
#include "movementState.hpp"

void sprites::Init(Texture2D* tex )
{
    texture = tex;

}
void sprites::Init(Texture2D* tex ,float fh, float fw, int fcount,Vector2 pos, SPRITES_ID id)
{
    texture = tex;
    framecount = fcount ;
    frameheight = fh;
    framewidth = fw;
    drawlocation = pos;
    frameduration = 0.15f;
    sprites_id = id;

}

void sprites::update(const transform2D& trans, float dt)
{
    if(trans.state == movement_state::running)
    {
        timer += dt;
        if((timer)>frameduration)
        {
            timer-=frameduration;
            index = (index+1)%SPRITES_CONFIG::walkCycle_size;
            col = SPRITES_CONFIG::walkCycle[index];
        } 
    }   
    else 
    {
        index = 0;
        timer = 0;
        col = 1;
    }
}
void sprites::Draw(const transform2D& transform)const{

    if (!texture)
    {
        return;
    }
    if(framecount<=1)
    {
        float h1 = texture->height* transform.scale;
        float w1 = texture->width* transform.scale;

        Rectangle source = {
            0,0,(float)texture->width ,(float) texture->height,
        };

        Rectangle destination = {
            transform.position.x,transform.position.y,w1,h1
        };
        
        Vector2 origin = 
        {
            pivot.x * w1,
            pivot.y * h1
        };
        
        DrawTexturePro(*texture,source,destination,origin,0.0f,WHITE);
    }
    if(framecount>1)
    { 
        int row = 0;
        int di = 1;
        switch (transform.dir_facing)
        {
            case dir::forward:  row = 1; di = 1; break;
            case dir::left:     row = 0; di = 1; break;
            case dir::right:    row = 0; di = -1; break;
            case dir::backward: row = 2; di = 1; break;
        }

        float h1 = frameheight* transform.scale;
        float w1 = framewidth* transform.scale;

        Rectangle source = {
            framewidth*col, frameheight*row, framewidth*di, frameheight //col is short for column here 
        };

        Rectangle destination = {
            transform.position.x,transform.position.y,w1,h1
        };
        
        Vector2 origin = 
        {
            pivot.x * w1,
            pivot.y * h1
        };
        
        DrawTexturePro(*texture,source,destination,origin,0.0f,WHITE);


    }

}