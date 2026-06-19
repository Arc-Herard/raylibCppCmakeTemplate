// minimal example for both web and desktop targets
// Check Dev_Readme.md for more details on using the project
// ...Check LICENSE as well

extern "C"{
    #include "raylib.h"
}

#if defined (PLATFORM_WEB)
    #include <emscripten.h>
#endif

#define SCREEN_WIDTH (800.f)
#define SCREEN_HEIGHT (450.f)

#define WINDOW_TITLE "Window title"

Vector2 ball_pos = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
Vector2 ball_pos2 = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
float radius1 = 50.f;
float radius2 = 30.f;
float increment2 = 10;

void Update(const Texture2D& texture);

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

    UnloadTexture(texture);
    CloseWindow();

    return 0;
}

void Update(const Texture2D& texture)
{
    const int screen_width = GetScreenWidth();
    const int screen_height = GetScreenHeight();
    
    if (IsWindowResized())
    {
        TraceLog(LOG_INFO, "Window resized: %dx%d", screen_width, screen_height);
        ball_pos.x = screen_width / 2.f;
        ball_pos.y = screen_height / 2.f;
        ball_pos2.x = screen_width / 2.f;
        ball_pos2.y = screen_height / 2.f;
    }

    const int increment = 10;
    
    if (IsKeyDown(KEY_DOWN))
    {
        ball_pos.y += increment;
    }
    if (IsKeyDown(KEY_UP))
    {
        ball_pos.y -= increment;
    }
    if (IsKeyDown(KEY_LEFT))
    {
        ball_pos.x -= increment;
    }
    if (IsKeyDown(KEY_RIGHT))
    {
        ball_pos.x += increment;
    }

    if (ball_pos2.x + radius1 > screen_width || ball_pos2.y + radius1 > screen_height)
    {
        increment2 *= -1.f;
    }
    else if (ball_pos2.x - radius1 < 0 || ball_pos2.y - radius1 < 0)
    {
        increment2 *= -1.f;
    }

    ball_pos2.x += increment2;
    ball_pos2.y += increment2;

    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    const int texture_x = screen_width / 2 - texture.width / 2;
    const int texture_y = screen_height / 2 - texture.height / 2;
    DrawTexture(texture, texture_x, texture_y, WHITE);

    const char* text = "OMG! IT WORKS!";
    const Vector2 text_size = MeasureTextEx(GetFontDefault(), text, 20, 1);
    DrawText(text, screen_width / 2 - text_size.x / 2, texture_y + texture.height + text_size.y + 10, 20, BLACK);

    DrawCircle(ball_pos.x, ball_pos.y, radius1, RED);
    DrawCircle(ball_pos2.x, ball_pos2.y, radius2, BLUE);

    EndDrawing();
}