#include "raylib.h"
#include <stdio.h>
typedef enum GameScreen {MENU,PLAYING,GAMEOVER} GameScreen;

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 450;

    int bucketX = 400;
    int bucketY = 430;

    int ballX = 400;
    int ballY = 0;

    int score = 0;
    int highScore = 0;
    

    GameScreen currentScreen = MENU;
    InitWindow(screenWidth, screenHeight, "My 2D Game");
    InitAudioDevice();
    
    Music menuMusic = LoadMusicStream("sound/open_screen.mp3");
    PlayMusicStream(menuMusic);
    Sound catchSound = LoadSound("sound/collect_sound.wav");
    Sound failSound = LoadSound("sound/fail.wav");

    FILE *file = fopen("highscore.txt", "r");
if (file != NULL) {
    fscanf(file, "%i", &highScore);
    fclose(file);
}
    
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        UpdateMusicStream(menuMusic);

        switch (currentScreen)
        {
        case MENU:
        if (IsKeyPressed(KEY_ENTER)) {
            currentScreen = PLAYING;
            StopMusicStream(menuMusic); 
        }
        break;
        
        case PLAYING:
            if(IsKeyDown(KEY_RIGHT)){
            bucketX +=7;
            }
            else if (IsKeyDown(KEY_LEFT))
            {
                bucketX -=7;
            }
                ballY +=  1 + (score / 2);

            if (ballY > screenHeight)
            {   PlaySound(failSound);
                currentScreen = GAMEOVER;
                if(score > highScore){
                    highScore = score;
                    FILE *file = fopen("highscore.txt", "w");
                if (file != NULL) {
                    fprintf(file, "%i", highScore);
                    fclose(file);
                }
                }
                currentScreen = GAMEOVER;

            }
            
            bool collision = CheckCollisionCircleRec(
                (Vector2){ballX, ballY}, 25, 
                (Rectangle){bucketX, bucketY, 20, 15}
            );

            
            if (collision == true)
            {
                score += 1;
                ballY = 0;
                ballX = GetRandomValue(1, screenWidth);
                PlaySound(catchSound);
            }
            break;
        case GAMEOVER:
        
            // The Restart Logic
            if (IsKeyPressed(KEY_ENTER)) {
        
                score = 0;
                bucketX = 400;
                ballY = 0;
                ballX = GetRandomValue(1, screenWidth);
                currentScreen=PLAYING;
        }
        break;
            
        }    
        




        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch(currentScreen) {
            case MENU:
                DrawText("THE CATCHER", 250, 150, 40, DARKGRAY);
                DrawText("Press ENTER to Start", 270, 250, 20, DARKGRAY);
                DrawText("Press ESC to Quit", 285, 300, 20, GRAY);
                break;

            case PLAYING:
            DrawCircle(ballX, ballY, 15, PURPLE);
            DrawRectangle(bucketX, bucketY, 30, 20, BLACK);
            DrawText(TextFormat("Score: %i", score), 10, 10, 20, DARKGRAY);
            break;
                
            case GAMEOVER:
            DrawText("GAME OVER", 300, 200, 40, RED);
            DrawText(TextFormat("Final Score: %i", score), 320, 250, 20, DARKGRAY);

            DrawText(TextFormat("High Score: %i", highScore), 0, 0, 22, DARKGRAY);
            DrawText("Press ENTER to play again", 250, 300, 20, DARKGRAY);
            break;
        }        


        EndDrawing();
    }

    UnloadSound(catchSound);
    UnloadSound(failSound);
    UnloadMusicStream(menuMusic);
    CloseAudioDevice();
    CloseWindow();
    return 0; 
        }    
