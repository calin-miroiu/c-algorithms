/*
 * Helicopter shadows on a grid.
 *
 * Every helicopter casts a shadow shaped like a right isosceles triangle. The
 * hypotenuse lies on a diagonal of the grid and the right angle is either
 * above or below it. Cells with the value 0 are sensitive to shade.
 *
 * Input:  the grid size, the grid, the number of helicopters, then
 *         "<row1> <col1> <row2> <col2> <side>" for each one: the ends of the
 *         hypotenuse and the side of the right angle (1 = above).
 * Output: the badly positioned helicopters, the number of helicopters that
 *         shade no sensitive cell, and those for which more than half of the
 *         shaded cells are sensitive.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIDE 1000

typedef struct {
	int row, col;
} Point;

typedef struct {
	int rows, cols;
	int *cells;
} Grid;

typedef struct {
	int cells;
	int sensitive;
} Shadow;

static int is_inside(const Grid *grid, Point p)
{
	return p.row >= 1 && p.row <= grid->rows && p.col >= 1 &&
	       p.col <= grid->cols;
}

static int is_well_positioned(const Grid *grid, Point a, Point b)
{
	return is_inside(grid, a) && is_inside(grid, b) && a.row != b.row &&
	       abs(a.row - b.row) == abs(a.col - b.col);
}

static Shadow measure_shadow(const Grid *grid, Point a, Point b, int above)
{
	Point top = a.row < b.row ? a : b;
	Point bottom = a.row < b.row ? b : a;
	int step = bottom.col > top.col ? 1 : -1;
	/* The vertical side starts from the end opposite the right angle. */
	int corner = above ? bottom.col : top.col;
	Shadow shadow = { 0, 0 };

	for (int row = top.row; row <= bottom.row; row++) {
		int edge = top.col + (row - top.row) * step;
		int from = edge < corner ? edge : corner;
		int to = edge < corner ? corner : edge;

		for (int col = from; col <= to; col++) {
			shadow.cells++;
			shadow.sensitive +=
				grid->cells[(row - 1) * grid->cols + col - 1] == 0;
		}
	}
	return shadow;
}

static int read_grid(Grid *grid)
{
	if (scanf("%d %d", &grid->rows, &grid->cols) != 2 || grid->rows < 1 ||
	    grid->rows > MAX_SIDE || grid->cols < 1 || grid->cols > MAX_SIDE)
		return 0;

	int count = grid->rows * grid->cols;

	grid->cells = malloc(count * sizeof(int));
	for (int i = 0; grid->cells && i < count; i++) {
		if (scanf("%d", &grid->cells[i]) != 1)
			return 0;
	}
	return grid->cells != NULL;
}

static int process(const Grid *grid)
{
	int count, side;
	int harmless = 0;
	int harmful_count = 0;

	if (scanf("%d", &count) != 1 || count < 0 || count > 1000000)
		return 0;

	int *harmful = malloc((count + 1) * sizeof(int));
	int ok = harmful != NULL;

	for (int i = 1; ok && i <= count; i++) {
		Point a, b;

		if (scanf("%d %d %d %d %d", &a.row, &a.col, &b.row, &b.col,
			  &side) != 5) {
			ok = 0;
		} else if (!is_well_positioned(grid, a, b)) {
			printf("Helicopter %d is badly positioned\n", i);
		} else {
			Shadow shadow = measure_shadow(grid, a, b, side == 1);

			if (shadow.sensitive == 0)
				harmless++;
			else if (2 * shadow.sensitive > shadow.cells)
				harmful[harmful_count++] = i;
		}
	}
	if (ok) {
		printf("Harmless: %d\nHarmful: %d", harmless, harmful_count);
		for (int i = 0; i < harmful_count; i++)
			printf("%s%d", i ? ", " : " (", harmful[i]);
		printf("%s\n", harmful_count ? ")" : "");
	}
	free(harmful);
	return ok;
}

int main(void)
{
	Grid grid = { 0 };
	int ok = read_grid(&grid) && process(&grid);

	if (!ok)
		fprintf(stderr, "Invalid input\n");
	free(grid.cells);
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
