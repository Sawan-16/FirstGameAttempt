
#include "resourcesmanager.hpp"
#include "raylib.h"


void ResourceManager::load_tex(std::string path)
{
    texture_container[path] = LoadTexture(path.c_str());
}

void ResourceManager::unloadtex()
{
    for (const auto& [name, tex] : texture_container) {
        UnloadTexture(tex);
    }

}
void loadImage(Image* img);
void unloadImg();