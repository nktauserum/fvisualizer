#include <raylib.h>

#define WIDTH 800
#define HEIGHT 600

static int scale = 10; // скольким пикселям соответствует одно деление

int fn(int x) {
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

        for (int i = 0; i < WIDTH; ++i) {
            int x_un = (i - WIDTH / 2) / scale;
            int y_un = fn(x_un);

            int x_px = x_un * scale + WIDTH / 2;
            int y_px = HEIGHT / 2 - y_un * scale;

            DrawPixel(x_px, y_px, WHITE);
        }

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
