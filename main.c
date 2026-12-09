#include "include/raylib.h"

#define SCREEEN_WIDTH 800
#define SCREEN_HEIGHT 600

void DrawGame(void);
int main(void){

    InitWindow(SCREEEN_WIDTH, SCREEN_HEIGHT, "MATCH-3");

    InitAudioDevice();

    SetTargetFPS(60);

    
    while (!WindowShouldClose()) {
        //update
        
        //draw
        DrawGame();
    }

    CloseAudioDevice();

    CloseWindow();


    return 0;
}

void DrawGame(void){
        BeginDrawing();

        ClearBackground(RAYWHITE);

        EndDrawing();
}
