#include <raylib.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 600

static int scale_x = 40; 
static int scale_y = 40; 

float fn(float x) {
    return x*x;
}

void DrawCoordinateGrid() {
    int min_distance_px = 40;

    for (int i = WIDTH/2; i < WIDTH; i += scale_x) {
        DrawLine(i, HEIGHT, i, 0, DARKGRAY);
    }

    for (int i = WIDTH/2; i > 0; i -= scale_x) {
        DrawLine(i, HEIGHT, i, 0, DARKGRAY);
    }

    for (int i = HEIGHT/2 + scale_y; i < HEIGHT; i += scale_y) {
        DrawLine(0, i, WIDTH, i, DARKGRAY);
    }

    for (int i = HEIGHT/2 + scale_y; i > 0; i -= scale_y) {
        DrawLine(0, i, WIDTH, i, DARKGRAY);
    }

    DrawLine(0, HEIGHT/2, WIDTH, HEIGHT/2, GRAY);
    DrawLine(WIDTH/2, HEIGHT, WIDTH/2, 0, GRAY);

}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "function visualisation");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawCoordinateGrid();

        Vector2 points[WIDTH];
        
        for (int i = 0; i < WIDTH; ++i) {
            float x_un = ((float)i - (float)WIDTH / 2) / scale_x;
            float y_un = fn(x_un);

            float x_px = (float)x_un * scale_x + (float)WIDTH / 2;
            float y_px = (float)HEIGHT / 2 - (float)y_un * scale_y;
            
            points[i] = (Vector2){ .x = x_px, .y = y_px };
        }

        DrawLineStrip(points, WIDTH, WHITE);

        if (IsKeyPressed(KEY_W)) {
            scale_x *= 2;
            scale_y *= 2;
        }
        if (IsKeyPressed(KEY_S)) {
            int target_y = scale_y / 2;
            int target_x = scale_x / 2;
            if (target_y > 0 && target_x > 0) {
                scale_y = target_y;
                scale_x = target_x;
            }
        }
        if (IsKeyPressed(KEY_Q)) CloseWindow(); 

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
