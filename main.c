#include "include/raylib.h"

#define SCREEEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32
#define BOARD_SIZE 8

void DrawGame(void);
void UpdateGame(void);
void DrawQuads(void);
void InitQuads(void);
void DrawQuads(void);

float bgScroll = 0.0f;
bool pause = true;
Texture2D background;
Texture2D quads;
Vector2 mousePos = {0,0};
bool selected = false;
int boardWidth, boardHeigt;
Vector2 gridOrigin;
Vector2 selctedTile = {-1,-1};

int map[8][8];

int main(void){

    InitWindow(SCREEEN_WIDTH, SCREEN_HEIGHT, "MATCH-3");
    InitAudioDevice();
    SetTargetFPS(60);

    background = LoadTexture("graphics/background.png");
    quads = LoadTexture("graphics/match3.png");

    InitQuads();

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
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            int x = (mousePos.x - gridOrigin.x) / TILE_SIZE;
            int y = (mousePos.y - gridOrigin.y) / TILE_SIZE;

            if(x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE){
                selctedTile = (Vector2){x, y};        
            }
        }

    }
} 

void InitQuads(void){
    for (int i = 0; i < 8; i++ ){
        for (int j = 0; j < 8; j++ ){
            map[i][j] = GetRandomValue(0, 107);
        }
    }    
    boardWidth = BOARD_SIZE * TILE_SIZE;
    boardHeigt = BOARD_SIZE * TILE_SIZE;

    gridOrigin = (Vector2){
        100, 50
    };
}

void DrawQuads(void){
    for (int i = 0; i < 8; i++ ){
        for (int j = 0; j < 8; j++ ){
            int tile = map[i][j];

            Rectangle src = {
                (tile % 12) * TILE_SIZE,
                (tile / 12) * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };
            Rectangle dest = {
                100 + i*TILE_SIZE ,
                50 + j*TILE_SIZE,
                TILE_SIZE,   
                TILE_SIZE   
            };

            DrawTexturePro(quads, src, dest, (Vector2) {0,0}, 0.0f, WHITE);


            if(selctedTile.x >= 0){
                Rectangle highlightTile = {
                    gridOrigin.x + (selctedTile.x * TILE_SIZE) ,
                    gridOrigin.y + (selctedTile.y * TILE_SIZE) ,
                    TILE_SIZE , TILE_SIZE 
                };
                DrawRectangleLinesEx(highlightTile, 2.0 , RED);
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


    if(pause) {
        DrawText("game pasued",10,10,10,BLACK );
    }
    if(IsCursorHidden()) DrawText("cursor hidden",10,30,10,BLACK );
    EndDrawing();
}

