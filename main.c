#include "include/raylib.h"
#include <stdlib.h>

#define SCREEEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32
#define BOARD_SIZE 8

void UpdateGame(void);
void DrawGame(void);
void DrawQuads(void);
void InitQuads(void);
void DrawQuads(void);
void CheckMatch(void);
void RemoveMatch(void);
void AapplyGravity(void);
bool IsAdjecent(Vector2 tile1, Vector2 tile2);
void SwapTiles(Vector2 tile1, Vector2 tile2);
bool HasMatch(void);
int GetColors(int spriteId);
void ResetBoard();
bool HasPossibleMatch(void);

float bgScroll = 0.0f;
bool pause = true;
Texture2D background;
Texture2D quads;
Vector2 mousePos = {0,0};
bool selected = false;
int boardWidth, boardHeigt;
Vector2 gridOrigin;
Vector2 selectedTile = {-1,-1};

int map[BOARD_SIZE][BOARD_SIZE];
bool matches[BOARD_SIZE][BOARD_SIZE];

const int colors[9][2] = {{0, 1}, {0, 1},{2, 3},{2, 3},{2, 4},{5, 6},{5, 7},{8, 7},{8, 7}};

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

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            mousePos = GetMousePosition();

            int x = (mousePos.x - gridOrigin.x) / TILE_SIZE;
            int y = (mousePos.y - gridOrigin.y) / TILE_SIZE;
            if(x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE){
                Vector2 clickedTile = {x, y};

                if (selectedTile.x == -1) {
                    selectedTile = clickedTile;                
                }
                else {
                    if (IsAdjecent(selectedTile, clickedTile)) {
                        SwapTiles(selectedTile, clickedTile);
                        CheckMatch();

                        if (HasMatch()) {
                            RemoveMatch();
                            AapplyGravity();
                        }

                        if (!HasPossibleMatch()) {
                            ResetBoard();
                        }
                        else {
                            SwapTiles(selectedTile, clickedTile);
                        }
                    }
                    else {
                        selectedTile = clickedTile;
                        return;
                    }

                    selectedTile = (Vector2){-1, -1};
                }
            }
            else {
                selectedTile = (Vector2){-1, -1};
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

            if (tile == -1) continue;

            Rectangle src = {
                (tile % 12) * TILE_SIZE,
                (tile / 12) * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };
            Rectangle dest = {
                gridOrigin.x + j*TILE_SIZE ,
                gridOrigin.y + i*TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE   
            };
            
            DrawTexturePro(quads, src, dest, (Vector2) {0,0}, 0.0f, WHITE);
        }
    }    

    if(selectedTile.x >= 0){
        Rectangle highlightTile = {
            gridOrigin.x + (selectedTile.x * TILE_SIZE) ,
            gridOrigin.y + (selectedTile.y * TILE_SIZE) ,
            TILE_SIZE , TILE_SIZE 
        };
        DrawRectangleLinesEx(highlightTile, 2.0 , RED);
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
    EndDrawing();
}

void CheckMatch(void){
    for (int i = 0; i < BOARD_SIZE; i++){
        for (int j = 0; j < BOARD_SIZE; j++){
            matches[i][j] = false;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++){
        for (int j = 0; j < BOARD_SIZE - 2 ; j++){
            int tile = GetColors(map[i][j]);

            if (tile != -1 && tile == GetColors(map[i][j + 1]) && tile == GetColors(map[i][j + 2])){
                matches[i][j] = true;
                matches[i][j+ 1] = true;
                matches[i][j + 2] = true;
            }
        }
    }

    for (int j = 0; j < BOARD_SIZE; j++){
        for (int i = 0; i < BOARD_SIZE - 2 ; i++){
            int tile = GetColors(map[i][j]);

            if (tile != -1 && tile == GetColors(map[i + 1][j]) && tile == GetColors(map[i + 2][j])){
                matches[i][j] = true;
                matches[i + 1][j] = true;
                matches[i + 2][j] = true;
            }
        }
    }
}

void RemoveMatch(void){
    for (int i = 0; i < BOARD_SIZE; i++){
        for (int j = 0; j < BOARD_SIZE; j++){
            if (matches[i][j]){
                map[i][j] = -1;
            }
        }
    }
}

void AapplyGravity(void){
    int emptyRow;
    for (int j = 0; j < BOARD_SIZE; j++){
        emptyRow = BOARD_SIZE - 1;
        for (int i = BOARD_SIZE - 1; i >= 0; i--){
            if (map[i][j] != -1){
                map[emptyRow][j] = map[i][j];
                emptyRow --;
            }
        }

        for (int i = emptyRow; i >= 0; i--){
            map[i][j] = GetRandomValue(0, 107);
        }
    }
}

void SwapTiles(Vector2 tile1, Vector2 tile2){
    int row1 = tile1.y;
    int col1 = tile1.x;
    int row2 = tile2.y;
    int col2 = tile2.x;

    int temp = map[row1][col1];

    map[row1][col1] = map[row2][col2];
    map[row2][col2] = temp;
}

bool IsAdjecent(Vector2 tile1, Vector2 tile2){
    int x = abs((int)tile1.x - (int)tile2.x);
    int y = abs((int)tile1.y - (int)tile2.y);

    return (x + y) == 1;
}

bool HasMatch(void){
    for (int i = 0; i < BOARD_SIZE; i++){
        for (int j = 0; j < BOARD_SIZE; j++){
            if (matches[i][j]){
                return true;
            }
        }
    }
    return false;
}
int GetColors(int spriteId){
    if (spriteId < 0 || spriteId >= 108) {
        return -1;
    }
    int x = spriteId / 12;
    int y = spriteId % 12;

    return colors[x][y / 6];
}

bool HasPossibleMatch(void){
    for (int i = 0; i < BOARD_SIZE; i++){
        for (int j = 0; j < BOARD_SIZE; j++){
            if (j < (BOARD_SIZE - 1)) {
                SwapTiles((Vector2) {j, i}, (Vector2) {j + 1, i});
                CheckMatch();
                bool found = HasMatch();
                SwapTiles((Vector2) {j, i}, (Vector2) {j + 1, i});
                
                if(found) return true;

                ;
            }
        }
    }
    return false;
}

void ResetBoard(){
    while (HasMatch() || !HasPossibleMatch()) {
        InitQuads();
        CheckMatch();
    }
}
