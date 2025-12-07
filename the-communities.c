#include "raylib.h"

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "The Communities");
    InitAudioDevice();
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    
    Image image1 = LoadImage("materials/the-communities-01-imagi.png");
    Texture2D texture1 = LoadTextureFromImage(image1);
    UnloadImage(image1);
    
    Image image2 = LoadImage("materials/the-communities-02-texti.png");
    Texture2D texture2 = LoadTextureFromImage(image2);
    UnloadImage(image2);
    
    Image image3 = LoadImage("materials/01-2025-11-05-15-04-001.png");
    Texture2D texture3 = LoadTextureFromImage(image3);
    UnloadImage(image3);
    
    Image image4 = LoadImage("materials/02-2025-11-05-15-35-000.png");
    Texture2D texture4 = LoadTextureFromImage(image4);
    UnloadImage(image4);
    
    Image image5 = LoadImage("materials/03-2025-11-05-21-39-000.png");
    Texture2D texture5 = LoadTextureFromImage(image5);
    UnloadImage(image5);
    Texture2D textures[5] = { texture1, texture2, texture3, texture4, texture5 };
    int currentImage = 0;

    Sound sound = LoadSound("materials/the-communities.mp3");
    bool played = false;
    
    Rectangle leftButton = { 20, screenHeight - 60, 120, 40 };
    Rectangle rightButton = { screenWidth - 140, screenHeight - 60, 120, 40 };
    
    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        int currentWidth = GetScreenWidth();
        int currentHeight = GetScreenHeight();
        
        leftButton.y = currentHeight - 60;
        rightButton.x = currentWidth - 140;
        rightButton.y = currentHeight - 60;
        
        if (IsKeyPressed(KEY_J))
        {
            currentImage--;
            if (currentImage < 0) currentImage = 4;
        }
        
        if (IsKeyPressed(KEY_K))
        {
            currentImage++;
            if (currentImage > 4) currentImage = 0;
        }
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 mousePos = GetMousePosition();
            
            if (CheckCollisionPointRec(mousePos, leftButton))
            {
                currentImage--;
                if (currentImage < 0) currentImage = 4;
            }
            
            if (CheckCollisionPointRec(mousePos, rightButton))
            {
                currentImage++;
                if (currentImage > 4) currentImage = 0;
            }
        }

        if (currentImage == 1 && !played)
        {
            PlaySound(sound);
            played = true;
        }
        
        BeginDrawing();
        
        ClearBackground(GRAY);
        
        float scaleX = (float)currentWidth / textures[currentImage].width;
        float scaleY = (float)currentHeight / textures[currentImage].height;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;
        if (scale > 1.0f) scale = 1.0f;
        
        int imageWidth = textures[currentImage].width * scale;
        int imageHeight = textures[currentImage].height * scale;
        int imageX = (currentWidth - imageWidth) / 2;
        int imageY = (currentHeight - imageHeight) / 2;
        
        DrawTexturePro(textures[currentImage],
                      (Rectangle){0, 0, textures[currentImage].width, textures[currentImage].height},
                      (Rectangle){imageX, imageY, imageWidth, imageHeight},
                      (Vector2){0, 0}, 0.0f, WHITE);
        
        DrawRectangleLinesEx(leftButton, 2, RED);
        DrawRectangleLinesEx(rightButton, 2, RED);
        
        DrawText("j/left", leftButton.x + 20, leftButton.y + 12, 20, RED);
        DrawText("k/right", rightButton.x + 15, rightButton.y + 12, 20, RED);
        
        EndDrawing();
    }
    
    UnloadTexture(texture1);
    UnloadTexture(texture2);
    UnloadTexture(texture3);
    UnloadTexture(texture4);
    UnloadTexture(texture5);

    UnloadSound(sound);
    CloseAudioDevice();

    CloseWindow();
    
    return 0;
}
