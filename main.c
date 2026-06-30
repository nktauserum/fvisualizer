#include <raylib.h>

#define WIDTH 800
#define HEIGHT 600

static int scale = 10; // скольким пикселям соответствует одно деление

float fn(float x) {
    return x*x;
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "function visualisation");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawLine(0, HEIGHT/2, WIDTH, HEIGHT/2, GRAY);
        DrawLine(WIDTH/2, HEIGHT, WIDTH/2, 0, GRAY);

        Vector2 points[WIDTH];
        
        for (int i = 0; i < WIDTH; ++i) {
            float x_un = ((float)i - (float)WIDTH / 2) / scale;
            float y_un = fn(x_un);

            float x_px = (float)x_un * scale + (float)WIDTH / 2;
            float y_px = (float)HEIGHT / 2 - (float)y_un * scale;
            
            points[i] = (Vector2){ .x = x_px, .y = y_px };
        }

        DrawLineStrip(points, WIDTH, WHITE);

        if (IsKeyPressed(KEY_W)) scale *= 2;
        if (IsKeyPressed(KEY_S)) {
            int target = scale / 2;
            if (target > 0) scale = target;
        }
        if (IsKeyPressed(KEY_Q)) CloseWindow(); 

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
