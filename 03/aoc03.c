#include <stdio.h>
#include <string.h>

int is_tree(char grid[][200], int rows, int columns, int r, int c);

int main() {

  char grid[200][200];
  int columns = 0;
  int squares = 0;
  int squares2 = 0;
  int rows = 0;


  FILE* file = fopen("grid.txt", "r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }

  while (fgets(grid[rows], sizeof(grid[0]), file)) rows++;
  columns = strcspn(grid[0], "\n");

  fclose(file);

  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < columns; c++) {
      if (grid[r][c] == '#') {
        for (int d = 1; r + d < rows && c + d < columns; d++) {
          if(grid[r+d][c] != '#') continue;
          if(grid[r][c+d] != '#') continue;
          if(grid[r+d][c+d] != '#') continue;
          squares++;
        }
      }
    }
  }
  printf("Number of squares: %d\n", squares);

  //part 2
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < columns; c++) {
      if (grid[r][c] == '#') {
        for (int dr = 0; dr < rows; dr++){
          for (int dc = 1; dc < columns; dc ++){
            if (is_tree(grid, rows, columns, r + dr,      c + dc) &&
                is_tree(grid, rows, columns, r + dr + dc, c + dc - dr) &&
                is_tree(grid, rows, columns, r + dc,      c - dr)) {
                squares2++;
            }
          }
        }
      }
    }
  }
  printf("Number of squares for part 2: %d\n", squares2);

  return 0;

}

int is_tree(char grid[][200], int rows, int columns, int r, int c) {
  return (r >= 0 && r < rows && c >= 0 && c < columns && grid[r][c] == '#');
}


