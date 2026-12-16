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

    std::ifstream assets("assets.json");
    if(!assets.is_open()){std::cerr<<"unable to open assets.json"; return 0;}
    json parsed = json::parse(assets);

    RenderTexture2D canvas= LoadRenderTexture(GameConfig::BASE_W,GameConfig::BASE_H);
    SetTextureFilter(canvas.texture,TEXTURE_FILTER_BILINEAR);
    
    RM::get().loadimage("map3_collision.png",GameConfig::cm3); //Image collision_Map = LoadImage("map3_collision.png");
    RM::get().load_tex("maps.png",GameConfig::mp3); //Texture2D background = LoadTexture("map3.png");  
    RM::get().load_tex("hero.png",GameConfig::hero); //Texture2D playtex = LoadTexture("hero.png");
    
    Texture2D collision_tex = LoadTextureFromImage(RM::get().get_img(GameConfig::cm3));
    std::unordered_map<int,std::string> Pathlookup;

    try
    {
        for(const auto& item : parsed.at("assets"))
        {
            int id = item.at("ID").get<int>();
            Pathlookup[id] = item.at("path").get<std::string>();
        }
    }
    catch(const json::exception& e)
    {
        std::cerr << e.what() << '\n';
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
 //   std::vector<std::vector<int>,int>collision_layer (GameConfig::tilex,GameConfig::tiley);

    float HALF_W = GameConfig::BASE_W*0.5f;         
    float HALF_H = GameConfig::BASE_H*0.5f;

    float HALF_TILEX = (GameConfig::tilex)*0.5f;  // HALF_W ka replacement
    float HALF_TILEY = (GameConfig::tilex)*0.5f;  

    // float MAP_W = static_cast<float>(background.width);          // i will remove these later
    // float MAP_H = static_cast<float>(background.height);
    
    Texture2D player1 = RM::get().get_tex(GameConfig::hero);
    player player_obj(&player1, 16, 16, 3, SPRITES_ID::HERO);   //using magic numbers for the moment
    player_obj.set_player_position( {870,650} );
    SetTextureFilter(RM::get().get_tex(GameConfig::hero), TEXTURE_FILTER_POINT);

    Image collision_map = RM::get().get_img(GameConfig::cm3);
    collision collision_obj;
    collision_obj.Init( &collision_map );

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
        camera.target.x = std::clamp(camera.target.x, HALF_W, 16*HALF_TILEX - HALF_W);
        camera.target.y = std::clamp(camera.target.y, HALF_H, 16*HALF_TILEY - HALF_H);

        float scale= std::min(static_cast<float>(GetScreenHeight())/GameConfig::BASE_H,static_cast<float>(GetScreenWidth())/GameConfig::BASE_W);
        float offset_x = (GetScreenWidth()- GameConfig::BASE_W* scale)*0.5f;
        float offset_y = (GetScreenHeight()- GameConfig::BASE_H*scale)*0.5f;

        Rectangle src = {0,0,static_cast<float>(GameConfig::BASE_W),-static_cast<float>(GameConfig::BASE_H)};
        Rectangle des = {offset_x,offset_y,GameConfig::BASE_W*scale,GameConfig::BASE_H*scale};

        BeginTextureMode(canvas);
        ClearBackground(BLACK);
        BeginMode2D(camera);

        Vector2 topLeft = GetScreenToWorld2D({ 0.0f, 0.0f }, camera);
        Vector2 bottomRight = GetScreenToWorld2D({ (float)GameConfig::BASE_W, (float)GameConfig::BASE_H }, camera);
        int startCol = std::max(0, (int)std::floor(topLeft.x / 16.0f) - 1);
        int startRow = std::max(0, (int)std::floor(topLeft.y / 16.0f) - 1);
        int endCol   = std::min(GameConfig::tilex - 1, (int)std::floor(bottomRight.x / 16.0f) + 1);
        int endRow   = std::min(GameConfig::tiley - 1, (int)std::floor(bottomRight.y / 16.0f) + 1);

        for (int row = startRow; row <= endRow; ++row)
        {
            for (int col = startCol; col <= endCol; ++col)
            {
                int posX = col * 16;
                int posY = row * 16;

                int id1 = layer1[row][col];
                if (id1 != 3) // Assuming 0 is empty/air
                {
                    DrawTexture(RM::get().get_tex(id1), posX, posY, WHITE); // Replace get_tex() with your RM getter
                }

                // int id2 = layer2[row][col];
                // if (id2 != 0)
                // {
                //     DrawTexture(RM::get().get_tex(id2), posX, posY, WHITE);
                // }
            }
        }

        DrawTexture(RM::get().get_tex(GameConfig::mp3),0,0,WHITE);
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
    UnloadTexture(collision_tex);
    CloseWindow();
    return 0;
}

