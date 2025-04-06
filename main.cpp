#include <stdlib.h>
#include <string>
#include <iostream>
#include <ctime>
#include <vector>
#include <algorithm>
#include "raylib.h"

using namespace std;
#include "practice-logic.h"

// Colors
#define BG (Color){28, 28, 28, 255}
#define FG (Color){235, 219, 178, 255}

// Layout
const float padding = 16.0f;
const float fontSize = 28.0f;

string logo = " ____  ____    __    ___  ____  ____  ___  ____ \n(  _ \\(  _ \\  /__\\  / __)(_  _)(_  _)/ __)( ___)\n )___/ )   / /(__)\\( (__   )(   _)(_( (__  )__) \n(__)  (_)\\_)(__)(__)\\___) (__) (____)\\___)(____)\n";
string titleText = logo.append("\n[1] Technique\n\n[2] Materials\n\n[Q] Quit");

string scene = "TITLE";
int score = 0;

int main() {
    // Initialization
    srand(time(0));
    currentKey = newKey();
    params randParams;
    params newParams = NewParams(randParams);
    // Screen
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_FULLSCREEN_MODE);
    InitWindow(screenWidth, screenHeight, "practice");

    // Fonts
    Font fontMono = LoadFontEx("resources/fonts/GohuFont.ttf", 56, 0, 0);
    SetTextureFilter(fontMono.texture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose()) {
        // Update
        screenWidth = GetRenderWidth();
        screenHeight = GetRenderHeight();

        // Title
        if (scene == "TITLE") {
            if (IsKeyPressed(KEY_ONE)) {
                scene = "TECHNIQUE";
            }
            if (IsKeyPressed(KEY_TWO)) {
                scene = "MATERIAL";
            }
            if (IsKeyPressed(KEY_Q)) {
                CloseWindow();
                return 0;
            }
        } else {
            if (IsKeyPressed(KEY_Q)) {
                scene = "TITLE";
            }
        }

        // Material
        if (scene == "MATERIAL") {
            if (IsKeyPressed(KEY_ENTER)) {
                score++;
                currentKey = newKey();
                newParams = NewParams(randParams);
                textDisplay(newParams, currentKey);
            }
        }

        // Draw
        BeginDrawing();

            ClearBackground(BG);

            // Title
            if (scene == "TITLE") {
                DrawTextEx(fontMono, titleText.c_str(), (Vector2){padding, 0}, fontSize, 2, FG);
            }

            // Material
            if (scene == "MATERIAL") {
                DrawTextEx(fontMono,
                        TextFormat(
                        "Scale: %s %s %s\n\nExercise: %s\n\nStructure: %s %s %s\n\nCycle: %s\n\nPlaying: %s %s | %s",
                        currentKey.c_str(),
                        newParams.scale.c_str(),
                        newParams.shape.c_str(),
                        newParams.exerciseType.c_str(),
                        newParams.structure.c_str(),
                        newParams.inversion.c_str(),
                        newParams.voicing.c_str(),
                        newParams.cycle.c_str(),
                        newParams.polyphony.c_str(),
                        newParams.playingOrder.c_str(),
                        newParams.alternate.c_str()
                        ),
                        (Vector2){padding, 0}, fontSize, 2, FG
                );
            }

            // Score Display
            DrawTextEx(fontMono, TextFormat("Score: %i", score), (Vector2){padding, screenHeight - fontSize - padding}, fontSize, 2, FG);

        EndDrawing();
    }

    // De-Initialization
    UnloadFont(fontMono);
    CloseWindow();
    return 0;
}