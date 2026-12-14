#pragma once
#include "raylib.h"
#include "movementstate.hpp"
#include <cstdint>
#include <unordered_map>
#include <string>
//#include <unordered_map>

namespace GameConfig
{
    //map
    constexpr int BASE_H = 1000;
    constexpr int BASE_W = 1000;

    //collsion
    constexpr uint8_t WALKABLE_THRESHOLD = 200;

    //player_setting
    // player scale
    constexpr float player_scale =0.3f;
    constexpr float player_speed =150.0f;
    constexpr float AIM_SENSTIVITY = 1.0f;
}

class ResourceManager
{
public:
    static ResourceManager& instance()
    {
        static ResourceManager inst;
        return inst;
    }
    ResourceManager& operator=(const ResourceManager&) = delete; // deleting the assignment operator 
    ResourceManager (const ResourceManager&) = delete;  // deleting the copy constructor
    void load_tex(std::string path);
    void unloadtex();
    void loadImage(Image* img);
    void unloadImg();


private:
    std::unordered_map<std::string,Texture2D> texture_container;
    ResourceManager() = default; // so that constructor can't be used to create another instance of this class 
};

namespace RM
{
    inline ResourceManager& get(){ return ResourceManager::instance();} // inline keyword ? tells the complier to merge defination of other function of same name 
    // still did n't get why use inline here cuz we are not going to create other function with same name 

}