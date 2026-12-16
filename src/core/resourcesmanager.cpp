
#include "resourcesmanager.hpp"
#include "raylib.h"


void ResourceManager::load_tex(std::string path, int textureID)
{
    if(isTexLoaded(textureID))
    {
        return;
    }
    else
    {
        texture_container[textureID] = LoadTexture(path.c_str());
    }
}
Texture2D ResourceManager::get_tex(const int id)
{
    return texture_container[id];
}
Image ResourceManager::get_img(const int id)
{
    return Image_container[id];
}
void ResourceManager::unloadtex()
{
    for (const auto& [name, tex] : texture_container) {
        UnloadTexture(tex);
    }
}
bool ResourceManager::isTexLoaded(int textureId)
{
    return (texture_container.contains(textureId));
}
bool ResourceManager::isImgLoaded(int ImgID)
{
    return(Image_container.contains(ImgID));
}
void ResourceManager::loadimage(const std::string& path, int ImgID)
{
    if(isImgLoaded(ImgID))
    {
        return;
    }else
    {
        Image_container[ImgID] = LoadImage(path.c_str());
    }
}
void ResourceManager::unloadimg()
{
    for(const auto& [id,image] : Image_container)
    {
        UnloadImage(image);
    }
}
ResourceManager::~ResourceManager()
{
    unloadtex();
    unloadimg();
}

