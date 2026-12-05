#include "raylib.h"
#include <string>
#include <array>

#define DefaultRectSize 70

class Tile{
    private:
        char m_letter[2]{'\0', '\0'};
        int m_state{0};
        int m_rectsize{DefaultRectSize};

    public:
        Tile() = default;
        Tile(char i_letter,int i_state ,int i_rectsize = DefaultRectSize)
            : m_letter{i_letter,'\0'}
            , m_state{i_state}
            , m_rectsize{i_rectsize}
        {}

        void render(Vector2 pos){
            if(m_state==0) DrawRectangle(pos.x, pos.y, m_rectsize, m_rectsize, GRAY);
            else if(m_state==1) DrawRectangle(pos.x, pos.y, m_rectsize, m_rectsize, ORANGE);
            else if(m_state==2) DrawRectangle(pos.x, pos.y, m_rectsize, m_rectsize, LIME);
            DrawText(m_letter, pos.x + 25, pos.y + 10, 50, WHITE);
        }
};


class Word{
    private:
        std::string m_word{};
        std::array<Tile, 5> m_tiles{};
    public:
        Word(const std::string& i_word, const std::array<int,5>& i_state): m_word{i_word}
        {
            for(int i=0;i < 5;i++){
                m_tiles[i] = Tile{m_word[i],i_state[i]};
            }
        }

        void render(Vector2 pos){
            int counter{0};
            for(Tile tile: m_tiles){
                tile.render(Vector2(pos.x + (counter*80),pos.y));
                ++counter;
            }
        }
};



int main(void){
    const int screenWidth = 410;
    const int screenHeight = 800;


    InitWindow(screenWidth, screenHeight, "basic window");

    SetTargetFPS(10);               // Set our game to run at 60 frames-per-second

    // -----------
    Vector2 rectpos{screenWidth/2.0f - 50.0f,screenHeight/2.0f - 50.0f};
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

        Word testword{"Hello",std::array<int, 5>{0,0,0,1,2}};
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(RAYWHITE);
            //DrawRectangle(rectpos.x, rectpos.y, 100, 100, LIGHTGRAY);
            //DrawText(TextFormat("%f",GetFrameTime()), 0, 0, 20, BLACK);
            //DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
            testword.render(Vector2(10,10));
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
