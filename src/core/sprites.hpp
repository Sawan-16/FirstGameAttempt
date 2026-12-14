#pragma once
#include "raylib.h"
#include <iterator>
#include "transform2D.hpp"

enum class SPRITES_ID 
{
    HERO,
    NPC,
    HOUSE,
    EMENY,
    MASTER,
    LEADER,
    RIVAL,
    FINAL_BOSS
};
namespace SPRITES_CONFIG
{ 
    inline constexpr int walkCycle[4] = { 1, 0, 1, 2 };
    inline constexpr int walkCycle_size = std::size(walkCycle);
}
struct sprites
{
    const Texture2D* texture = nullptr;
    int totalframes = 0;
    int framecount = 0 ;
    float frameheight = 0;
    float framewidth = 0;
    float frameduration = 0;

    int col = 0;
    float timer = 0;
    int index = 0;
    SPRITES_ID sprites_id = SPRITES_ID::NPC;
    Vector2 drawlocation = {0,0};
    Vector2 pivot ={0.5f,0.5f};

    void Init(Texture2D* tex );
    void Init(Texture2D* tex , float fh, float fw, int fcount, Vector2 pos, SPRITES_ID id);
    void Draw(const transform2D& trans)const;
    void update(const transform2D& trans, float dt);

};