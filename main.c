#include "include/raylib.h"
#include <stdlib.h>

#define SCREEEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32
#define BOARD_SIZE 8
#define MAX_LEVELS 10

typedef struct{
    bool mainMenu;
    bool pauseMenu;
    bool gameOver;
}GAME_STATE;

void RunGame(void);
void UpdateGame(void);
void DrawGame(void);
void DrawQuads(void);
void InitQuads(void);
void DrawQuads(void);
void CheckMatch(void);
void RemoveMatch(void);
void ApplyGravity(void);
bool IsAdjecent(Vector2 tile1, Vector2 tile2);
void SwapTiles(Vector2 tile1, Vector2 tile2);
bool HasMatch(void);
int GetColors(int spriteId);
void ResetBoard(void);
bool HasPossibleMatch(void);
void ManageLevels(void);
void ResetGame(void);

Texture2D background;
Texture2D quads;

Sound match;
Sound levelUp;
Sound selectTile;
Music music;
Sound gameOver;

Font font;
float bgScroll = 0.0f;
bool pause = false;
Vector2 mousePos = {0,0};
bool selected = false;
int boardWidth, boardHeigt;
Vector2 gridOrigin;
Vector2 selectedTile = {-1,-1};
int score = 0;
int levels = 0;
int goal = 2000;

int map[BOARD_SIZE][BOARD_SIZE];
bool matches[BOARD_SIZE][BOARD_SIZE];

GAME_STATE gameState = {
    .mainMenu = true,
    .gameOver = false,
    .pauseMenu = false
};

const int colors[9][2] = {{0, 1}, {0, 1},{2, 3},{2, 3},{2, 4},{5, 6},{5, 7},{8, 7},{8, 7}};

int main(void){
    InitWindow(SCREEEN_WIDTH, SCREEN_HEIGHT, "MATCH-3");
    InitAudioDevice();
    SetTargetFPS(60);

    background = LoadTexture("graphics/background.png");
    quads = LoadTexture("graphics/match3.png");
    font = LoadFont("fonts/font.ttf");

    match = LoadSound("sounds/match.wav");    
    levelUp = LoadSound("sounds/next-level.wav");
    selectTile = LoadSound("sounds/select.wav");    
    music = LoadMusicStream("sounds/music.mp3");    
    gameOver = LoadSound("sounds/gameOver.wav");    

    ResetBoard();

    PlayMusicStream(music);

    while (!WindowShouldClose()) {
        RunGame();
    }
    
    UnloadTexture(background);
    UnloadTexture(quads);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

void UpdateGame(void){
    if(IsKeyPressed(KEY_ENTER)){
        gameState.mainMenu = false;
    }
    if(IsKeyPressed(KEY_R)){
        if (gameState.gameOver) {
            gameState.gameOver = false;
            ResetGame();
        }
        if (!gameState.gameOver) {
            ResetBoard();
        }
    }

    if(IsKeyPressed(KEY_P)){
        if(pause) {
            pause = false;
            gameState.pauseMenu = false;
        }
        else{
            pause = true;
            gameState.pauseMenu = true;
        }
    }

    if(!pause && !gameState.mainMenu && !gameState.gameOver){
        UpdateMusicStream(music);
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
                    PlaySound(selectTile);
                    selectedTile = clickedTile;                
                }
                else {
                    if (IsAdjecent(selectedTile, clickedTile)) {
                        SwapTiles(selectedTile, clickedTile);
                        CheckMatch();

                        if (HasMatch()) {
                            PlaySound(match);
                            RemoveMatch();
                            ApplyGravity();
                            score += 300;
                            if (!HasPossibleMatch()) {
                                ResetBoard();
                            }
                        }
                        else {
                            SwapTiles(selectedTile, clickedTile);
                        }
                        selectedTile = (Vector2){-1, -1};
                    }
                    else {
                        selectedTile = clickedTile;
                    }

                }
            }
            else {
                selectedTile = (Vector2){-1, -1};
            }
        }
    }
    ManageLevels();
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

    if (!gameState.gameOver && !gameState.mainMenu) {
        DrawTextureEx(background, (Vector2){ bgScroll, 0 }, 0.0f, 2.0f, WHITE);
        DrawTextureEx(background, (Vector2){ background.width*2 + bgScroll, 0 }, 0.0f, 0.0f, WHITE);
        DrawQuads();
        
        DrawRectangle(500, 40, 250, 250, BLACK);
        DrawTextEx(font, TextFormat("Level: %i/10", levels), (Vector2){550, 41}, font.baseSize, 0.0, GREEN);
        DrawTextEx(font, TextFormat("score: %i", score), (Vector2){550, 70}, font.baseSize, 0.0, GREEN);
        DrawTextEx(font, TextFormat("goal: %i", goal), (Vector2){550, 100}, font.baseSize, 0.0, GREEN);
        if(gameState.pauseMenu) {
            DrawRectangle(0,0, 800, 600, BLACK);
            DrawTextEx(font,"MATCH-3" , (Vector2){(GetScreenWidth() / 2) - 135, (GetScreenHeight() / 2) - 100}, font.baseSize * 2, 0.0, RED);
            DrawTextEx(font,"Unpause [P]" , (Vector2){(GetScreenWidth() / 2) - 100, (GetScreenHeight() / 2) - 40}, font.baseSize , 0.0, GREEN);
            DrawTextEx(font,"Exit [ESC]" , (Vector2){(GetScreenWidth() / 2) - 90, (GetScreenHeight() / 2) - 10}, font.baseSize , 0.0, BLUE);
        }
        if (!HasPossibleMatch()) {
            DrawText("reset board", 700, 500, 14, BLACK);
        }
    }
    
    if (gameState.mainMenu) {
        DrawRectangle(0,0, 800, 600, BLACK);
        DrawTextEx(font,"MATCH-3" , (Vector2){(GetScreenWidth() / 2) - 135, (GetScreenHeight() / 2) - 100}, font.baseSize * 2, 0.0, RED);
        DrawTextEx(font,"Play [ENTER]" , (Vector2){(GetScreenWidth() / 2) - 100, (GetScreenHeight() / 2) - 40}, font.baseSize , 0.0, GREEN);
        DrawTextEx(font,"Exit [ESC]" , (Vector2){(GetScreenWidth() / 2) - 90, (GetScreenHeight() / 2) - 10}, font.baseSize , 0.0, BLUE);
    }
    if (gameState.gameOver) {
        PlaySound(gameOver);
        DrawRectangle(0,0, 800, 600, BLACK);
        DrawTextEx(font,"YOU WON" , (Vector2){(GetScreenWidth() / 2) - 135, (GetScreenHeight() / 2) - 100}, font.baseSize * 2, 0.0, RED);
        DrawTextEx(font,"Replay [R]" , (Vector2){(GetScreenWidth() / 2) - 100, (GetScreenHeight() / 2) - 40}, font.baseSize , 0.0, GREEN);
        DrawTextEx(font,"Exit [ESC]" , (Vector2){(GetScreenWidth() / 2) - 90, (GetScreenHeight() / 2) - 10}, font.baseSize , 0.0, BLUE);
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

void ApplyGravity(void){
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
            }
            if (i < (BOARD_SIZE - 1)) {
                SwapTiles((Vector2) {j, i}, (Vector2) {j, i + 1});
                CheckMatch();
                bool found = HasMatch();
                SwapTiles((Vector2) {j, i}, (Vector2) {j, i + 1});
                
                if(found) return true;
            }
        }
    }
    return false;
}

void ResetBoard(){
    do {
        InitQuads();
        CheckMatch();
    }
    while (HasMatch() || !HasPossibleMatch());

    CheckMatch();
    
}

void ManageLevels(void){
    SetSoundVolume(levelUp, 0.3);
    if (score > goal) {
        goal = 3500;
        levels = 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 5000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 6700;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 8000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 10000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 12000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 14500;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 16000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 18500;
        levels += 1;
        PlaySound(levelUp);
    }
    if (score > goal) {
        goal = 20000;
        levels += 1;
        PlaySound(levelUp);
    }
    if (levels == MAX_LEVELS) {
        gameState.gameOver = true;
    }

}

void RunGame(void){
    UpdateGame();
    DrawGame();
}

void ResetGame(void){
    ResetBoard();
    gameState.gameOver = false;
    score = 0;
    goal = 2000;
    levels = 0;
}


