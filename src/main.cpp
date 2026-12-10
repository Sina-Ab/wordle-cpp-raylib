#include "raylib.h"
#include "database.hpp"

#include <string>
#include <array>

#define ScreenWidth 600
#define ScreenHeight 800
static constexpr int DefaultTileSize{70};

class Tile{
    private:
        static constexpr std::array<Color, 3> DefaultTileColors{GRAY,GOLD,LIME};

        char m_letter[2]{'\0', '\0'};
        int m_state{0};


    public:
        Tile() = default;
        Tile(char i_letter,int i_state)
            : m_letter{i_letter,'\0'}
            , m_state{i_state}
        {}

        void render(Vector2 pos) const{
            DrawRectangle(static_cast<int>(pos.x), static_cast<int>(pos.y), DefaultTileSize, DefaultTileSize, DefaultTileColors[m_state]);
            DrawText(m_letter, static_cast<int>(pos.x) + 23, static_cast<int>(pos.y) + 16, 40, WHITE);
        }
};

class Word{
    private:
        std::string m_word{};
        std::array<Tile, 5> m_tiles{};
    public:
        Word(const std::string& i_word, const std::array<int,5>& i_state)
        {
            for(int i=0;i < 5;i++){
                m_tiles[i] = Tile{i_word[i],i_state[i]};
            }
        }

        void render(Vector2 pos) const{
            int counter{0};
            for(const Tile& tile: m_tiles){
                tile.render(Vector2(pos.x + (counter*75),pos.y));
                ++counter;
            }
        }
};

void renderGrid(Vector2 initpos, Vector2 size){
    for(int i{0}; i<size.x; i++){
        for(int j{0}; j<size.y; j++){
            DrawRectangleLinesEx({initpos.x + (i*75), initpos.y + (j*75), DefaultTileSize, DefaultTileSize}, 3.0f, LIGHTGRAY);
        }
    }
}

int main(void){

    WordDict wordDict{};
    wordDict.loadfile(RESOURCE_DIR "valid-wordle-words.txt");

    InitWindow(ScreenWidth, ScreenHeight, "basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    // -----------
    Vector2 rectpos{ScreenWidth/2.0f - 50.0f,ScreenHeight/2.0f - 50.0f};
    int rectspeed{5};



    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        if(IsKeyDown(KEY_W)){
            rectpos.y -= rectspeed * GetFrameTime();
        } else if (IsKeyDown(KEY_S)) {
            rectpos.y += rectspeed * GetFrameTime();
        }
        if(IsKeyDown(KEY_A)){
            rectpos.x -= rectspeed * GetFrameTime();
        } else if (IsKeyDown(KEY_D)) {
            rectpos.x += rectspeed * GetFrameTime();
        }

        Word testword{"HELLO",std::array<int, 5>{0,0,0,1,2}};
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(RAYWHITE);
            renderGrid({5,5},{5,6});
            testword.render(Vector2(5,5));
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
