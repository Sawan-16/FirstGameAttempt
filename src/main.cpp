#include "header_files.hpp"
#include "raylib.h"
#include "resourcesmanager.hpp"
#include "raymath.h" 
#include "collision.hpp"
#include "player.hpp"


/*          
----------------------------------------------------------------------------------------------------------------------------------------------------------------
*/



int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(GameConfig::BASE_W,GameConfig::BASE_H,"retero");
    ChangeDirectory(TextFormat("%s/../assets/Images",GetApplicationDirectory()));
    SetTargetFPS(70);

    RenderTexture2D canvas= LoadRenderTexture(GameConfig::BASE_W,GameConfig::BASE_H);
    SetTextureFilter(canvas.texture,TEXTURE_FILTER_BILINEAR);
    
    Image collision_Map = LoadImage("map3_collision.png");
    Texture2D background = LoadTexture("map3.png");
    Texture2D playtex = LoadTexture("hero.png");
    Texture2D collision_tex = LoadTextureFromImage(collision_Map);

    SetTextureFilter(playtex, TEXTURE_FILTER_POINT);

    float HALF_W = GameConfig::BASE_W*0.5f;
    float HALF_H = GameConfig::BASE_H*0.5f;

    // float MAP_W = static_cast<float>(background.width);
    // float MAP_H = static_cast<float>(background.height);

    player player_obj(&playtex, 16, 16, 3, SPRITES_ID::HERO);
    player_obj.set_player_position( {870,650} );

    collision collision_obj;
    collision_obj.Init( &collision_Map );

    player_obj.set_collision_map(&collision_obj);
    Camera2D camera = {};
    camera.zoom = 2.0f;
    camera.offset = {HALF_W,HALF_H};
    camera.target=player_obj.get_player_position();

    while(!WindowShouldClose())
    {
        float dt= GetFrameTime();

        GI::get().update();

        player_obj.update(dt);
        camera.target=player_obj.get_player_position();

        float scale= std::min(static_cast<float>(GetScreenHeight())/GameConfig::BASE_H,static_cast<float>(GetScreenWidth())/GameConfig::BASE_W);
        float offset_x=(GetScreenWidth()- GameConfig::BASE_W* scale)*0.5f;
        float offset_y=(GetScreenHeight()- GameConfig::BASE_H*scale)*0.5f;

        Rectangle src= {0,0,static_cast<float>(GameConfig::BASE_W),-static_cast<float>(GameConfig::BASE_H)};
        Rectangle des={offset_x,offset_y,GameConfig::BASE_W*scale,GameConfig::BASE_H*scale};

        BeginTextureMode(canvas);
        ClearBackground(BLACK);
        BeginMode2D(camera);

        DrawTexture(background,0,0,WHITE);
        player_obj.draw();
        static bool show_collision = false;
        if (IsKeyPressed(KEY_F1)) show_collision = !show_collision;
        if (show_collision) DrawTexture(collision_tex, 0, 0, Fade(WHITE, 0.4f));

        EndMode2D();
        EndTextureMode();

        BeginDrawing();

            ClearBackground(BLACK);
            DrawTexturePro(canvas.texture,src,des,{0,0},0.0f,WHITE);

        EndDrawing();
    }
    RM::get().unloadtex();
    UnloadRenderTexture(canvas);
    UnloadTexture(playtex);
    UnloadTexture(background);
    UnloadImage(collision_Map);
    UnloadTexture(collision_tex);
    CloseWindow();
    return 0;
}

