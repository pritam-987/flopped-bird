#include "include/raylib.h"
#include <time.h>


#ifdef PLATFORM_WEB
    #include <emscripten/emscripten.h>
#endif /* ifdef PLATFORM_WEB */

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define GAP 180

typedef struct{
    int x;
    int y;
    float radius;
}Circle;

typedef struct{
    Rectangle top;
    Rectangle bot;
    bool active;
    bool canCount;
}Pole;

bool pause = true;
bool CanApplyGravity = true;
bool canPlayJump;
float gravity = 5.6f;
bool gameOver = false;
int score = 0;
int highScore = 0;

Circle player = {
    .radius = 10,
};

Pole poles[10]= {0};
Sound jump;
Music music;


void InitPoles(void);
void DrawPoles(void);
void ResetGame(void);
void UpdateGame(void);
void DrawGame(void);
void RunGame(void);

int main(void){

    SetRandomSeed((unsigned) time(NULL));
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Flopped bird");
    SetTargetFPS(60);
    InitAudioDevice();

    InitPoles();

    player.x = player.radius + (SCREEN_WIDTH / 2.0f);
    player.y = player.radius + (SCREEN_HEIGHT / 2.0f);

    jump = LoadSound("audio/jump.wav") ;
    music = LoadMusicStream("audio/music.wav");

    PlayMusicStream(music);
    SetSoundVolume(jump, 0.4 );
    SetMusicVolume(music, 0.4);

    #ifdef PLATFORM_WEB
        emscripten_set_main_loop(RunGame, 0, 1); 
    #else 
        while (!WindowShouldClose()) {
            RunGame();
        }
        UnloadSound(jump);
        UnloadMusicStream(music);
        CloseAudioDevice();
        CloseWindow();

    #endif
        return 0;
}




void InitPoles(void){


    for (int i = 0; i < 10; i++){
            int height = GetRandomValue(100, 379);

            poles[i].bot = (Rectangle){
                SCREEN_WIDTH + (i*GAP),
                height + 150,
                20, SCREEN_HEIGHT - (height + 150)
            };
            poles[i].top = (Rectangle){
                SCREEN_WIDTH + (i*GAP),
                0,
                20, height
            };
           poles[i].active = true;
           poles[i].canCount = true;
    }
}


void DrawPoles(void){
    for (int i = 0; i < 10; i++){
        if (poles[i].active){
            DrawRectangle(poles[i].bot.x, poles[i].bot.y, poles[i].bot.width, poles[i].bot.height, GREEN);
            DrawRectangle(poles[i].top.x, poles[i].top.y, poles[i].top.width, poles[i].top.height, GREEN);
        }
    }
}

void ResetGame(void){

    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT / 2;
    pause = false;
    gameOver = false;
    CanApplyGravity = true;
    score = 0;

    InitPoles();

}

void UpdateGame(void){


        //Update
        float dt = GetFrameTime();
        

        if (IsKeyPressed(KEY_ENTER)){
            if (pause) {
                pause = false; 
            }
            else {
                pause = true;
            }
        } 
        
        if (!pause) {
            if (CanApplyGravity) player.y += gravity ; 
            if (IsKeyDown(KEY_SPACE)) {
            player.y -= 11.2f;
            canPlayJump = true;
            }
            
            if (canPlayJump) {
            PlaySound(jump);
            canPlayJump = false;
            }

            for (int i = 0; i < 10; i++){
                poles[i].bot.x -= 1;
                poles[i].top.x -= 1;

                int height = GetRandomValue(100, 379);
                
                if (poles[i].bot.x + poles[i].bot.width < 0){
                    int x = SCREEN_WIDTH + 150;

                    poles[i].bot.x = x;
                    poles[i].bot.y = height + 150;
                    poles[i].bot.height = SCREEN_HEIGHT - (height + 150);

                    poles[i].top.x = x;
                    poles[i].top.y = 0;
                    poles[i].top.height = height;
                }

                if (CheckCollisionCircleRec((Vector2){player.x, player.y}, player.radius, poles[i].top)) gameOver = true;
                if (CheckCollisionCircleRec((Vector2){player.x, player.y}, player.radius, poles[i].bot)) gameOver = true;
                if (player.y <=player.radius ) gameOver = true;
                if (player.y + player.radius >= SCREEN_HEIGHT ) gameOver = true;
                if (score >= 10){
                    poles[i].bot.x -= 2;
                    poles[i].top.x -= 2;
                }
            }
            for (int i=0; i < 10; i++){
                if ((poles[i].bot.x < player.x) && poles[i].canCount) {
                    score ++;
                    poles[i].canCount = false;
                }
            }
            
            if (score >= highScore) highScore = score;
            
        }

        if (gameOver){
            pause = true;
            CanApplyGravity = true;

            if (IsKeyDown(KEY_R)) {
                ResetGame();
            }
        }
}


void DrawGame(void){
        //draw 
    BeginDrawing();
    ClearBackground(RAYWHITE);


    DrawPoles();
    DrawCircle(player.x, player.y, player.radius, BLUE);
    if (!gameOver)
    if (pause){
        DrawText("paused", 10, 10, 30, RED);
    }
    if (gameOver){
        DrawText("game over", (SCREEN_WIDTH / 2) - 80, (SCREEN_HEIGHT / 2), 30, BLACK);
        DrawText("Press r to reset game", (SCREEN_WIDTH / 2) - 160 , (SCREEN_HEIGHT / 2) + 30, 30, BLACK);
        DrawText(TextFormat("high score: %i", highScore), (SCREEN_WIDTH / 2) - 160 , (SCREEN_HEIGHT / 2) + 60, 30, BLACK);
    }

    if (!pause && !gameOver) {
        DrawText(TextFormat("%i", score), 60, 10, 30, BLUE);
    }


    EndDrawing();

}
void RunGame(void){
    UpdateMusicStream(music);
    UpdateGame();
    DrawGame();
}
