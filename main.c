#include "include/raylib.h"

#define SCREEEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32

void DrawGame(void);
void UpdateGame(void);
void DrawQuads(void);
void InitQuads(void);
void DrawQuads(void);

float bgScroll = 0.0f;
bool pause = true;
Texture2D background;
Texture2D quads;
Vector2 mousePos;
bool selected = false;

int map[8][8];

int main(void){

    InitWindow(SCREEEN_WIDTH, SCREEN_HEIGHT, "MATCH-3");
    InitAudioDevice();
    SetTargetFPS(60);

    background = LoadTexture("graphics/background.png");
    quads = LoadTexture("graphics/match3.png");

    InitQuads();
    mousePos = (Vector2){100, 50};

    while (!WindowShouldClose()) {
        //update
        UpdateGame();
        //draw
        DrawGame();
    }

    UnloadTexture(background);
    UnloadTexture(quads);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

void UpdateGame(void){
    if(IsKeyPressed(KEY_P)){
        if(pause) pause = false;
        else pause = true;
    }


    if(!pause){
        bgScroll -= 1.1f;
        if (bgScroll <= -background.width) {
            bgScroll = 0;
        }
        if (IsKeyPressed(KEY_H)){
            if(IsCursorHidden()) ShowCursor();
            else HideCursor();
        }
        
        mousePos = GetMousePosition();

        for (int i = 0; i < 8; i++ ){
            for (int j = 0; j < 8; j++ ){
                int tile = map[i][j];

                Rectangle src = {
                    .x = (tile % 12) * TILE_SIZE,
                    .y = (tile / 12) * TILE_SIZE,
                    .width = TILE_SIZE,
                    .height = TILE_SIZE
                };
                Rectangle dest = {
                    100 + i*TILE_SIZE * 1.2f,
                    50 + j*TILE_SIZE* 1.2f,
                    TILE_SIZE* 1.2f,   
                    TILE_SIZE * 1.2f  
                };

                if (mousePos.x == dest.x && mousePos.y == dest.y){
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) selected = true; 
                }
            }
        }
    }
} 

void DrawGame(void){
    BeginDrawing();

    ClearBackground(RAYWHITE);

    DrawTextureEx(background, (Vector2){ bgScroll, 0 }, 0.0f, 2.0f, WHITE);
    DrawTextureEx(background, (Vector2){ background.width*2 + bgScroll, 0 }, 0.0f, 0.0f, WHITE);
    DrawQuads();
    DrawRectangle(mousePos.x, mousePos.y, TILE_SIZE , TILE_SIZE , RED);


    if(pause) {
        DrawText("game pasued",10,10,10,BLACK );
    }
    EndDrawing();
}

void InitQuads(void){
    for (int i = 0; i < 8; i++ ){
        for (int j = 0; j < 8; j++ ){
            map[i][j] = GetRandomValue(0, 107);
        }
    }    
}

void DrawQuads(void){
    for (int i = 0; i < 8; i++ ){
        for (int j = 0; j < 8; j++ ){
            int tile = map[i][j];

            Rectangle src = {
                .x = (tile % 12) * TILE_SIZE,
                .y = (tile / 12) * TILE_SIZE,
                .width = TILE_SIZE,
                .height = TILE_SIZE
            };
            Rectangle dest = {
                100 + i*TILE_SIZE * 1.2f,
                50 + j*TILE_SIZE* 1.2f,
                TILE_SIZE* 1.2f,   
                TILE_SIZE * 1.2f  
            };

            DrawTexturePro(quads, src, dest, (Vector2) {0,0}, 0.0f, WHITE);
            if (selected){
                DrawRectangle(dest.x, dest.y,  dest.width, dest.height, RED);
            }
        }
    }    
}
