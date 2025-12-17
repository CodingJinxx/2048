#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>

#define PADDING 25
#define CELL_WIDTH 100
#define BORDER_WIDTH 15
#define GRID_WIDTH CELL_WIDTH * 4 + BORDER_WIDTH * 5
#define GRID_HEIGHT GRID_WIDTH

#define CELL_BACKGROUND (Color){ 205, 192, 180, 255 }
#define GRID_BACKGROUND (Color){ 187, 173, 160, 255 }

#define TEXT_LIGHT (Color){ 249, 246, 242, 255 }
#define TEXT_DARK (Color) { 119, 110, 101, 255 }

#define C_2    (CellInfo) { 2   , (Color) { 238, 228, 218, 255 }, TEXT_DARK }
#define C_4    (CellInfo) { 4   , (Color) { 237, 224, 200, 255 }, TEXT_DARK }
#define C_8    (CellInfo) { 8   , (Color) { 242, 177, 121, 255 }, TEXT_LIGHT }
#define C_16   (CellInfo) { 16  , (Color) { 242, 177, 121, 255 }, TEXT_LIGHT }
#define C_32   (CellInfo) { 32  , (Color) { 246, 124,  95, 255 }, TEXT_LIGHT }
#define C_64   (CellInfo) { 64  , (Color) { 246,  98,  64, 255 }, TEXT_LIGHT }
#define C_128  (CellInfo) { 128 , (Color) { 237, 206, 113, 255 }, TEXT_LIGHT }
#define C_256  (CellInfo) { 256 , (Color) { 237, 204,  97, 255 }, TEXT_LIGHT }
#define C_512  (CellInfo) { 512 , (Color) { 237, 197, 063, 255 }, TEXT_LIGHT }
#define C_1024 (CellInfo) { 1024, (Color) { 237, 197, 063, 255 }, TEXT_LIGHT }
#define C_2048 (CellInfo) { 2048, (Color) { 237, 197, 063, 255 }, TEXT_LIGHT }


typedef struct {
  int value;
  Color background;
  Color foreground;
} CellInfo;

enum Direction {
  UP,
  DOWN,
  LEFT,
  RIGHT
};

Font clearSans;

void render(int **grid);
void render_grid();
void render_cell(int x, int y, CellInfo c);

void draw_text_fit_center(Font font, const char* text, Rectangle rect, float fontSize, float spacing, Color color);

CellInfo cell_value_to_cell_info(int value);

void initialize_grid(int **grid);
bool spawn_new_cell(int **grid, enum Direction prev_dir);
int merge_grid(int **grid, enum Direction direction);

int main(void)
{
    InitWindow(GRID_WIDTH + 2 * PADDING, GRID_HEIGHT + 2 * PADDING, "2048 | made by jay");

    clearSans = LoadFontEx("resources/ClearSans.ttf", 68, 0, 250);
    
    int **grid = malloc(sizeof(int *) * 4);
    for (int i = 0; i < 4; i++) {
       grid[i] = calloc(4, sizeof(int));
    }
    

    initialize_grid(grid);

    enum Direction prev_dir = UP;
    bool firstMove = true;
    
    while (!WindowShouldClose())
    {
      bool moved = false;

      // Register Inputs
      if (IsKeyPressed(KEY_LEFT)) {
        moved = merge_grid(grid, LEFT);
        prev_dir = LEFT;
      }
      else if (IsKeyPressed(KEY_RIGHT)) {
        moved = merge_grid(grid, RIGHT);
        prev_dir = RIGHT;
      }
      else if (IsKeyPressed(KEY_UP)) {
        moved = merge_grid(grid, UP);
        prev_dir = UP;
      }
      else if (IsKeyPressed(KEY_DOWN)) {
        moved = merge_grid(grid, DOWN);
        prev_dir = DOWN;
      }

      // Spawn a new cell only if the move actually changed the grid
      if (!firstMove && moved) {
          spawn_new_cell(grid, prev_dir);
      }

      if (firstMove) firstMove = false;

      BeginDrawing();
      render(grid);
      EndDrawing();
    }
    CloseWindow();

  return 0;
}


void render(int **grid) {
  render_grid();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if(grid[i][j] != 0){
        render_cell(i, j, cell_value_to_cell_info(grid[i][j]));
      } 
    }
  }
}

void render_cell(int x, int y, CellInfo c) {
  int cell_x = PADDING + (x + 1) * BORDER_WIDTH + x * CELL_WIDTH;
  int cell_y = PADDING + (y + 1) * BORDER_WIDTH + y * CELL_WIDTH; 
  
  DrawRectangle(cell_x, cell_y, CELL_WIDTH, CELL_WIDTH, c.background);
  
  Rectangle cellRect = {cell_x, cell_y, CELL_WIDTH, CELL_WIDTH };
  draw_text_fit_center(clearSans, TextFormat("%i", c.value), cellRect, 68, 2, c.foreground);
}

void draw_text_fit_center(Font font, const char *text, Rectangle rect, float initial_size, float spacing, Color color) {
    float font_size = initial_size;
    Vector2 text_size = MeasureTextEx(font, text, font_size, spacing);

    // scale down until it fits width
    while (text_size.x > rect.width - 10 && font_size > 1) {
        font_size -= 1;
        text_size = MeasureTextEx(font, text, font_size, spacing);
    }

    // center
    Vector2 position = {
        rect.x + (rect.width - text_size.x) / 2,
        rect.y + (rect.height - text_size.y) / 2
    };

    DrawTextEx(font, text, position, font_size, spacing, color);
}

void render_grid() {
  DrawRectangle(PADDING, PADDING, GRID_WIDTH, GRID_HEIGHT, GRID_BACKGROUND);
  for (int i = 1; i <= 4; i++) {
    for (int j = 1; j <= 4; j++) {
      DrawRectangle(PADDING + i * BORDER_WIDTH + (i - 1) * CELL_WIDTH, PADDING + j * BORDER_WIDTH + (j - 1) * CELL_WIDTH, CELL_WIDTH, CELL_WIDTH, CELL_BACKGROUND);
    } 
  }
}

CellInfo cell_value_to_cell_info(int value) {
  switch (value) {
    case 2:
      return C_2;
    case 4:
      return C_4;
    case 8:
      return C_8;
    case 16:
      return C_16;
    case 32:
      return C_32;
    case 64:
      return C_64;
    case 128:
      return C_128;
    case 256:
      return C_256;
    case 512:
      return C_512;
    case 1024:
      return C_1024;
    case 2048:
      return C_2048;
    default:
      return (CellInfo) { value, (Color) { 237, 197, 063, 255 }, TEXT_LIGHT };
  }
}

/*
void initialize_grid(int **grid) {
  grid[0][0] = 2;
}

bool spawn_new_cell(int **grid, enum Direction prev_dir) {
  return true;
}

void merge_grid(int **grid, enum Direction direction) {
  
}
*/


void initialize_grid(int **grid) {
    // Clear the grid first
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            grid[i][j] = 0;
        }
    }
    // Spawn two initial cells
    int x1 = rand() % 4;
    int y1 = rand() % 4;
    grid[x1][y1] = (rand() % 2 + 1) * 2;

    int x2, y2;
    do {
        x2 = rand() % 4;
        y2 = rand() % 4;
    } while (x2 == x1 && y2 == y1);
    grid[x2][y2] = (rand() % 2 + 1) * 2;
}

bool spawn_new_cell(int **grid, enum Direction prev_dir) {
    // Collect all empty cells
    int empty_count = 0;
    int empty_x[16], empty_y[16];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (grid[i][j] == 0) {
                empty_x[empty_count] = i;
                empty_y[empty_count] = j;
                empty_count++;
            }
        }
    }

    if (empty_count == 0) return false; // No space left

    // Pick a random empty cell
    int idx = rand() % empty_count;
    int value = (rand() % 2 + 1) * 2; // 2 or 4
    grid[empty_x[idx]][empty_y[idx]] = value;

    return true;
}

int merge_grid(int **grid, enum Direction direction) {
    int moved = 0;
    for (int i = 0; i < 4; i++) {
        int tmp[4] = {0,0,0,0};
        int idx = 0;

        for (int j = 0; j < 4; j++) {
            int value;
            switch (direction) {
                case LEFT:  value = grid[j][i]; break;
                case RIGHT: value = grid[3-j][i]; break;
                case UP:    value = grid[i][j]; break;
                case DOWN:  value = grid[i][3-j]; break;
            }
            if (value != 0) tmp[idx++] = value;
        }

        // Merge
        for (int k = 0; k < 3; k++) {
            if (tmp[k] != 0 && tmp[k] == tmp[k+1]) {
                tmp[k] *= 2;
                tmp[k+1] = 0;
            }
        }

        // Compact again
        int compacted[4] = {0,0,0,0};
        int cidx = 0;
        for (int k = 0; k < 4; k++) {
            if (tmp[k] != 0) compacted[cidx++] = tmp[k];
        }

        // Write back
        for (int j = 0; j < 4; j++) {
            int old_value;
            switch (direction) {
                case LEFT:  old_value = grid[j][i]; grid[j][i] = compacted[j]; break;
                case RIGHT: old_value = grid[3-j][i]; grid[3-j][i] = compacted[j]; break;
                case UP:    old_value = grid[i][j]; grid[i][j] = compacted[j]; break;
                case DOWN:  old_value = grid[i][3-j]; grid[i][3-j] = compacted[j]; break;
            }
            if (old_value != grid[j][i]) moved = 1;
        }
    }
    return moved;
}
