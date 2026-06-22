#include <raylib.h>
#include <math.h>

int main(int argc, char **argv) {
	const int screen_width = 800;
	const int screen_height = 600;

	InitWindow(screen_width, screen_height, "Jogo de fabrico 2");
	SetTargetFPS(60);

	Camera2D camera = { 0 };
	camera.target = (Vector2) { screen_width / 2, screen_height / 2 };
	camera.offset = (Vector2) { screen_width / 2, screen_height / 2 };
	camera.rotation = 0;
	camera.zoom = 1;

	while(!WindowShouldClose()) {
		if(IsKeyDown(KEY_D)) {
			camera.target.x += 5;
		}

		if(IsKeyDown(KEY_A)) {
			camera.target.x -= 5;
		}

		if(IsKeyDown(KEY_W)) {
			camera.target.y -= 5;
		}

		if(IsKeyDown(KEY_S)) {
			camera.target.y += 5;
		}

		camera.zoom = expf(logf(camera.zoom) + ((float) GetMouseWheelMove() * 0.1));

		if(camera.zoom > 5) {
			camera.zoom = 2;
		} else if(camera.zoom < 0.1) {
			camera.zoom = 0.1;
		}

		if(IsKeyPressed(KEY_R)) {
			camera.zoom = 1;
		}

		BeginDrawing();
			ClearBackground(RAYWHITE);

			BeginMode2D(camera);
				DrawRectangle(20, 20, 50, 50, RED);
			EndMode2D();
		EndDrawing();
	}

	CloseWindow();

	return 0;
}
