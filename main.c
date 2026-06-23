#include <math.h>

#include <raylib.h>
#include <raymath.h>

typedef struct SolidTile {
	Vector2 position;
} SolidTile;

void add_tile(const int max_tile_count, SolidTile *tiles, int *tile_count, const int x, const int y);
void update_camera_movement(Camera2D *camera);
void place_tile(Camera2D *camera, const int max_tile_count, SolidTile *tiles, int *tile_count);
void render_preview(Camera2D *camera);
void render_game(Camera2D *camera, SolidTile *tiles, const int tile_count);
void render_debug_info(const Camera2D camera, const int max_tile_count, const int tile_count);

const int screen_width = 800;
const int screen_height = 800;
const int tile_size = 50;

int main(int argc, char **argv) {
	InitWindow(screen_width, screen_height, "Jogo de fabrico 2");
	SetTargetFPS(60);

	HideCursor();

	Camera2D camera = { 0 };
	camera.target = (Vector2) { 0 };
	camera.offset = (Vector2) { 0 };
	camera.rotation = 0;
	camera.zoom = 1;

	const int max_tile_count = 100;
	int tile_count = 0;
	SolidTile tiles[max_tile_count];

	add_tile(max_tile_count, tiles, &tile_count, 0, 0);
	add_tile(max_tile_count, tiles, &tile_count, 0, 9);
	add_tile(max_tile_count, tiles, &tile_count, 9, 0);
	add_tile(max_tile_count, tiles, &tile_count, 9, 9);

	while(!WindowShouldClose()) {
		update_camera_movement(&camera);

		place_tile(&camera, max_tile_count, tiles, &tile_count);

		BeginDrawing();
			ClearBackground(RAYWHITE);

			render_game(&camera, tiles, tile_count);

			render_debug_info(camera, max_tile_count, tile_count);
		EndDrawing();
	}

	CloseWindow();

	return 0;
}

void add_tile(const int max_tile_count, SolidTile *tiles, int *tile_count, const int x, const int y) {
	if((*tile_count) + 1 > max_tile_count) {
		return;
	}

	tiles[*tile_count] = (SolidTile) { 0 };
	tiles[*tile_count].position.x = x * tile_size;
	tiles[*tile_count].position.y = y * tile_size;
	(*tile_count)++;
}

void update_camera_movement(Camera2D *camera) {
	if(IsKeyDown(KEY_D)) {
		camera->target.x += (tile_size / 4) / camera->zoom;
	}

	if(IsKeyDown(KEY_A)) {
		camera->target.x -= (tile_size / 4) / camera->zoom;
	}

	if(IsKeyDown(KEY_W)) {
		camera->target.y -= (tile_size / 4) / camera->zoom;
	}

	if(IsKeyDown(KEY_S)) {
		camera->target.y += (tile_size / 4) / camera->zoom;
	}

	camera->zoom = expf(logf(camera->zoom) + ((float) GetMouseWheelMove() * 0.1));

	if(camera->zoom > 2) {
		camera->zoom = 2;
	} else if(camera->zoom < 0.1) {
		camera->zoom = 0.1;
	}

	if(IsKeyPressed(KEY_H)) {
		camera->zoom = 1;
		camera->target.x = 0;
		camera->target.y = 0;
	}
}

void place_tile(Camera2D *camera, const int max_tile_count, SolidTile *tiles, int *tile_count) {
	if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		int pointer_x = camera->target.x + GetMouseX() / camera->zoom;
		int pointer_y = camera->target.y + GetMouseY() / camera->zoom;
		int preview_x = pointer_x - (pointer_x % tile_size);
		int preview_y = pointer_y - (pointer_y % tile_size);
		int relative_x = preview_x / tile_size;
		int relative_y = preview_y / tile_size;

		add_tile(max_tile_count, tiles, tile_count, relative_x, relative_y);
	}
}

void render_preview(Camera2D *camera) {
	int pointer_x = camera->target.x + GetMouseX() / camera->zoom;
	int pointer_y = camera->target.y + GetMouseY() / camera->zoom;
	int preview_x = pointer_x - (pointer_x % tile_size);
	int preview_y = pointer_y - (pointer_y % tile_size);
	DrawRectangle(preview_x, preview_y, tile_size, tile_size, BLUE);
}

void render_game(Camera2D *camera, SolidTile *tiles, const int tile_count) {
	BeginMode2D(*camera);
		for(int i = 0; i < tile_count; i++) {
			DrawRectangle(tiles[i].position.x, tiles[i].position.y, tile_size, tile_size, RED);
		}

		render_preview(camera);
	EndMode2D();
}

void render_debug_info(const Camera2D camera, const int max_tile_count, const int tile_count) {
	DrawText(TextFormat("Mouse X: %04i", GetMouseX()), 0, 0, 12, RED);
	DrawText(TextFormat("Mouse Y: %04i", GetMouseY()), 0, 12, 12, RED);
	DrawText(TextFormat("Camera offset X: %08f", camera.offset.x), 0, 24, 12, RED);
	DrawText(TextFormat("Camera offset Y: %08f", camera.offset.y), 0, 36, 12, RED);
	DrawText(TextFormat("Camera target X: %08f", camera.target.x), 0, 48, 12, RED);
	DrawText(TextFormat("Camera target Y: %08f", camera.target.y), 0, 60, 12, RED);
	DrawText(TextFormat("Tile count: %i/%i", tile_count, max_tile_count), 0, 72, 12, RED);
}
