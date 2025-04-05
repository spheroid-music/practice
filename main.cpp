#include "raylib.h"

// Colors
#define BG (Color){28, 28, 28, 255}
#define FG (Color){235, 219, 178, 255}

int main() {
    // Initialization
    int screenWidth = 1920;
    int screenHeight = 1080;

    SetConfigFlags(FLAG_FULLSCREEN_MODE | FLAG_WINDOW_RESIZABLE);

    InitWindow(screenWidth, screenHeight, "practice");

    while (!WindowShouldClose()) {
        // Update

        // Draw
        BeginDrawing();

            ClearBackground(BG);

        EndDrawing();
    }
}