/*
 * Akari (Light Up) helper.
 *
 * Input:  the mode (1 = mark, 2 = check), the board size, then the board:
 *           -    empty cell              L    light bulb
 *           x    cell without a bulb     0-4  wall with a required number of
 *                                             bulbs next to it
 *         Any other character is a plain wall.
 * Output: mode 1 prints the board after marking with 'x' every empty cell that
 *         is already lit or next to a numbered wall that has all its bulbs.
 *         Mode 2 prints "valid" or "invalid". A board is invalid if two bulbs
 *         light each other, or if a numbered wall has too many bulbs or not
 *         enough free cells left. These checks are necessary, not sufficient:
 *         a valid board is not guaranteed to have a solution.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIDE 50

typedef struct {
	int rows, cols;
	char cells[MAX_SIDE][MAX_SIDE];
} Board;

static const int row_step[4] = { 0, 1, 0, -1 };
static const int col_step[4] = { 1, 0, -1, 0 };

/* Everything outside the board behaves like a wall. */
static char cell_at(const Board *board, int row, int col)
{
	if (row < 0 || row >= board->rows || col < 0 || col >= board->cols)
		return '#';
	return board->cells[row][col];
}

static int lets_light_through(char cell)
{
	return cell == '-' || cell == 'x';
}

static int is_numbered(char cell)
{
	return cell >= '0' && cell <= '4';
}

static int sees_bulb(const Board *board, int row, int col)
{
	for (int d = 0; d < 4; d++) {
		int r = row + row_step[d];
		int c = col + col_step[d];

		while (lets_light_through(cell_at(board, r, c))) {
			r += row_step[d];
			c += col_step[d];
		}
		if (cell_at(board, r, c) == 'L')
			return 1;
	}
	return 0;
}

static int adjacent_bulbs(const Board *board, int row, int col)
{
	int count = 0;

	for (int d = 0; d < 4; d++)
		count += cell_at(board, row + row_step[d],
				 col + col_step[d]) == 'L';
	return count;
}

static void mark_light(Board *board, int row, int col)
{
	for (int d = 0; d < 4; d++) {
		int r = row + row_step[d];
		int c = col + col_step[d];

		while (lets_light_through(cell_at(board, r, c))) {
			board->cells[r][c] = 'x';
			r += row_step[d];
			c += col_step[d];
		}
	}
}

static void mark_adjacent(Board *board, int row, int col)
{
	for (int d = 0; d < 4; d++) {
		int r = row + row_step[d];
		int c = col + col_step[d];

		if (cell_at(board, r, c) == '-')
			board->cells[r][c] = 'x';
	}
}

static void mark(Board *board)
{
	for (int row = 0; row < board->rows; row++) {
		for (int col = 0; col < board->cols; col++) {
			char cell = board->cells[row][col];

			if (cell == 'L')
				mark_light(board, row, col);
			else if (is_numbered(cell) &&
				 adjacent_bulbs(board, row, col) == cell - '0')
				mark_adjacent(board, row, col);
		}
	}
}

static int number_is_possible(const Board *board, int row, int col)
{
	int required = board->cells[row][col] - '0';
	int placed = adjacent_bulbs(board, row, col);
	int available = 0;

	for (int d = 0; d < 4; d++) {
		int r = row + row_step[d];
		int c = col + col_step[d];

		available += cell_at(board, r, c) == '-' &&
			     !sees_bulb(board, r, c);
	}
	return placed <= required && required <= placed + available;
}

static int is_valid(const Board *board)
{
	for (int row = 0; row < board->rows; row++) {
		for (int col = 0; col < board->cols; col++) {
			char cell = board->cells[row][col];

			if (cell == 'L' && sees_bulb(board, row, col))
				return 0;
			if (is_numbered(cell) &&
			    !number_is_possible(board, row, col))
				return 0;
		}
	}
	return 1;
}

static int read_board(Board *board)
{
	if (scanf("%d %d", &board->rows, &board->cols) != 2 ||
	    board->rows < 1 || board->rows > MAX_SIDE || board->cols < 1 ||
	    board->cols > MAX_SIDE)
		return 0;
	for (int row = 0; row < board->rows; row++) {
		for (int col = 0; col < board->cols; col++) {
			if (scanf(" %c", &board->cells[row][col]) != 1)
				return 0;
		}
	}
	return 1;
}

static void print_board(const Board *board)
{
	for (int row = 0; row < board->rows; row++) {
		for (int col = 0; col < board->cols; col++)
			printf("%c%c", board->cells[row][col],
			       col == board->cols - 1 ? '\n' : ' ');
	}
}

int main(void)
{
	Board board;
	int mode;

	if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2) ||
	    !read_board(&board)) {
		fprintf(stderr, "Invalid input\n");
		return EXIT_FAILURE;
	}
	if (mode == 1) {
		mark(&board);
		print_board(&board);
	} else {
		puts(is_valid(&board) ? "valid" : "invalid");
	}
	return EXIT_SUCCESS;
}
