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
    SetTargetFPS(90);

    RenderTexture2D canvas= LoadRenderTexture(GameConfig::BASE_W,GameConfig::BASE_H);
    SetTextureFilter(canvas.texture,TEXTURE_FILTER_BILINEAR);
    
    Image collision_Map = LoadImage("map3_collision.png");
    Texture2D background = LoadTexture("map3.png");
    Texture2D playtex = LoadTexture("hero.png");
    Texture2D collision_tex = LoadTextureFromImage(collision_Map);

    std::ifstream assets("assets.json");
    if(!assets.is_open()){std::cerr<<"unable to open grass2.png"; return;}
    json parsed = json::parse(assets);

    std::unordered_map<int,std::string> Pathlookup;
    for(const auto& item : parsed)
    {
        int id = item.at("ID").get<int>();
        Pathlookup[id] = item.at("path").get<std::string>();
    }

    // switching to tile based system layer-by-layer
    //layer 1
    std::vector<std::vector<int>>layer1 ;
    layer1.assign(GameConfig::tilex,std::vector<int>(GameConfig::tiley,GameConfig::defaultTile));
    for(int row = 0; row < GameConfig::tiley; ++row)
    {
        for(int col = 0; col < GameConfig::tilex; ++col)
        {
            RM::get().load_tex(Pathlookup[layer1[row][col]],layer1[row][col]);        
        }
    }

    //layer2
    std::vector<std::vector<int>>layer2 ;
    layer2.assign(GameConfig::tiley,std::vector<int>(GameConfig::tiley,GameConfig::defaultTile));
    for(int row = 0; row < GameConfig::tiley; ++row)
    {
        for(int col = 0; col < GameConfig::tilex; ++col)
        {
            RM::get().load_tex(Pathlookup[layer2[row][col]],layer2[row][col]);        
        }
    }
    std::vector<std::vector<int>,int>collision_layer (GameConfig::tilex,GameConfig::tiley);

    float HALF_W = GameConfig::BASE_W*0.5f;         
    float HALF_H = GameConfig::BASE_H*0.5f;

    float HALF_TILEX = (GameConfig::tilex)*0.5f;  // HALF_W ka replacement
    float HALF_TILEY = (GameConfig::tilex)*0.5f;  

    float MAP_W = static_cast<float>(background.width);          // i will remove these later
    float MAP_H = static_cast<float>(background.height);

    player player_obj(&playtex, 16, 16, 3, SPRITES_ID::HERO);   //using magic numbers for the moment
    player_obj.set_player_position( {870,650} );
    SetTextureFilter(playtex, TEXTURE_FILTER_POINT);

    collision collision_obj;
    collision_obj.Init( &collision_Map );

    player_obj.set_collision_map(&collision_obj);
    Camera2D camera = {};
    camera.zoom = 2.0f;
    camera.offset = {HALF_W,HALF_H};
    camera.target = player_obj.get_player_position();

    while(!WindowShouldClose())
    {
        float dt = GetFrameTime();

        GI::get().update();

        player_obj.update(dt);
        camera.target=player_obj.get_player_position();
        camera.target.x = std::clamp(camera.target.x, HALF_W, 16*HALF_TILEX-HALF_W);
        camera.target.y = std::clamp(camera.target.y, HALF_H, 16*HALF_TILEY-HALF_H);

        float scale= std::min(static_cast<float>(GetScreenHeight())/GameConfig::BASE_H,static_cast<float>(GetScreenWidth())/GameConfig::BASE_W);
        float offset_x = (GetScreenWidth()- GameConfig::BASE_W* scale)*0.5f;
        float offset_y = (GetScreenHeight()- GameConfig::BASE_H*scale)*0.5f;

        Rectangle src = {0,0,static_cast<float>(GameConfig::BASE_W),-static_cast<float>(GameConfig::BASE_H)};
        Rectangle des = {offset_x,offset_y,GameConfig::BASE_W*scale,GameConfig::BASE_H*scale};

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

