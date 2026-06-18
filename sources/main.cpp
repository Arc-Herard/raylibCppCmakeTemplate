

extern "C"{
    #include "raylib.h"
}

#if defined (PLATFORM_WEB)
    #include <emscripten.h>
#endif

#define SCREEN_WIDTH (800)
#define SCREEN_HEIGHT (450)

#define WINDOW_TITLE "Window title"

void Update(Texture2D texture);

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);

    static Texture2D texture = LoadTexture(ASSETS_PATH"test.png"); // Check README.md for how this works

    #if defined (PLATFORM_WEB)
        emscripten_set_main_loop([]() {
            Update(texture);
        }, 0, 1);
    #else
        while (!WindowShouldClose())
        {
            Update(texture);
        }
    #endif

    CloseWindow();

    return 0;
}

void Update(Texture2D texture)
{
    const int screen_width = GetScreenWidth();
    const int screen_height = GetScreenHeight();
    if (IsWindowResized())
    {
        TraceLog(LOG_INFO, "Window resized: %dx%d", screen_width, screen_height);
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    const int texture_x = screen_width / 2 - texture.width / 2;
    const int texture_y = screen_height / 2 - texture.height / 2;
    DrawTexture(texture, texture_x, texture_y, WHITE);

    const char* text = "OMG! IT WORKS!";
    const Vector2 text_size = MeasureTextEx(GetFontDefault(), text, 20, 1);
    DrawText(text, screen_width / 2 - text_size.x / 2, texture_y + texture.height + text_size.y + 10, 20, BLACK);

    EndDrawing();
}