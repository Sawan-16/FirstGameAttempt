#pragma once
#include "header_files.hpp"
#include "raylib.h"
#include <cstdint>

//#include <unordered_map>
namespace GameConfig
{
    //map
    constexpr int BASE_H = 800;   // constexpr tries compiles time initialization 
    constexpr int BASE_W = 800;

    //tile based map
    constexpr int tilex = 120;
    constexpr int tiley = 120;
    constexpr int defaultTile = 0;

    //collsion
    constexpr uint8_t WALKABLE_THRESHOLD = 200;

    //player_setting
    constexpr float player_scale   = 0.3f;
    constexpr float player_speed   = 150.0f;
    constexpr float AIM_SENSTIVITY = 1.0f;    // copied this from my tutorial file but don't think i will use this so remove this later 

    //camera settings 
    constexpr float EDITORCAMZOOM = 0.5f;

    // collision ids 
    constexpr uint8_t cm3 = 1;

    // texture ID
    constexpr uint8_t mp3 = 1;
    constexpr uint8_t hero = 2;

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
    void load_tex(std::string path, int textureID);
    bool isTexLoaded(int textureID);
    Texture2D get_tex(int id);
    Image get_img(int id);
    void unloadtex();
    void loadimage(const std::string& path, int ImgID);
    void unloadimg();
    bool isImgLoaded(int ImgID);
    ~ResourceManager();


private:
    std::unordered_map<int ,Texture2D> texture_container;
    std::unordered_map<int , Image> Image_container; 
    ResourceManager() = default; // so that constructor can't be used to create another instance of this class 
};

namespace RM
{
    inline ResourceManager& get(){ return ResourceManager::instance();} // inline keyword ? tells the complier to merge defination of other function of same name 
}