#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <cmath>
#include <iostream>

enum GameState
{
    MENU,
    PLAYING,
    EXIT
};

double lastUpdateTime = 0;

bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int main()
{
    InitWindow(500, 620, "raylib Tetris");
    SetTargetFPS(60);

    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);
    Game game;

    GameState gameState = MENU;
    int selectedItem = 0;
    const char *menuItems[] = { "Start Game", "Exit" };
    const int menuItemsCount = 2;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(darkBlue);

        switch (gameState)
        {
            case MENU:
        {
            // Пульсація розміру тексту
            float time = GetTime();
            float baseFontSize = 64;
            float animatedFontSize = baseFontSize + sin(time * 2) * 5; // "дихання"

            // Вимірюємо розмір заголовка
            Vector2 titleSize = MeasureTextEx(font, "TETRIS", animatedFontSize, 2);
            float titleX = (500 - titleSize.x) / 2.0f;
            float titleY = 80;

            // Тінь (трохи зміщена вниз і праворуч)
            DrawTextEx(font, "TETRIS", { titleX + 3, titleY + 3 }, animatedFontSize, 2, GRAY);

            // Основний текст
            DrawTextEx(font, "TETRIS", { titleX, titleY }, animatedFontSize, 2, WHITE);

            // Меню
            for (int i = 0; i < menuItemsCount; i++)
            {
                Color color = (i == selectedItem) ? RED : WHITE;
                Vector2 textSize = MeasureTextEx(font, menuItems[i], 38, 2);
                DrawTextEx(font, menuItems[i], { (500 - textSize.x) / 2.0f, 200 + i * 60.0f }, 38, 2, color);
            }

            // Вибір пунктів меню
            if (IsKeyPressed(KEY_UP)) selectedItem = (selectedItem - 1 + menuItemsCount) % menuItemsCount;
            if (IsKeyPressed(KEY_DOWN)) selectedItem = (selectedItem + 1) % menuItemsCount;

            if (IsKeyPressed(KEY_ENTER))
            {
                if (selectedItem == 0) gameState = PLAYING;
                else if (selectedItem == 1) gameState = EXIT;
            }
        } break;

            case PLAYING:
            {
                UpdateMusicStream(game.music);
                game.HandleInput();

                if (EventTriggered(0.4))
                {
                    game.MoveBlockDown();
                }

                DrawTextEx(font, "Score", {365, 15}, 38, 2, WHITE);
                DrawTextEx(font, "Next", {370, 175}, 38, 2, WHITE);

                if (game.gameOver)
                {
                    DrawTextEx(font, "GAME OVER", {320, 450}, 38, 2, WHITE);
                }

                DrawRectangleRounded({320, 55, 170, 60}, 0.3f, 6, lightBlue);

                char scoreText[10];
                sprintf(scoreText, "%d", game.score);
                Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);
                DrawTextEx(font, scoreText, {320 + (170 - textSize.x) / 2.0f, 65}, 38, 2, WHITE);

                DrawRectangleRounded({320, 215, 170, 180}, 0.3f, 6, lightBlue);
                game.Draw();
            } break;

            case EXIT:
            {
                CloseWindow();
                return 0;
            } break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}