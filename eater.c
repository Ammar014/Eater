#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY  0
#define PASSER 1
#define EATER  2

int m;
int **board;

/* ── board allocation ─────────────────────────────────────── */
void alloc_board(void) {
    board = malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) {
        board[i] = calloc(m, sizeof(int));
    }
}

void free_board(void) {
    for (int i = 0; i < m; i++) free(board[i]);
    free(board);
}

/* ── display ──────────────────────────────────────────────── */
void print_board(void) {
    printf("\n");

    /* column numbers */
    printf("     ");
    for (int j = 0; j < m; j++) printf("%3d", j + 1);
    printf("\n");

    /* top RED edge label */
    printf("  RED");
    for (int j = 0; j < m; j++) printf("---");
    printf("-\n");

    for (int i = 0; i < m; i++) {
        printf("%4d |", i + 1);           /* row number */
        for (int j = 0; j < m; j++) {
            char c = '.';
            if (board[i][j] == PASSER) c = 'P';
            else if (board[i][j] == EATER) c = 'E';
            printf("  %c", c);
        }
        printf("  |\n");
    }

    /* bottom RED edge label */
    printf("  RED");
    for (int j = 0; j < m; j++) printf("---");
    printf("-\n");
    printf("  (BLUE on left & right edges)\n\n");
}

/* ── input helpers ────────────────────────────────────────── */
/* Returns 1 on success, 0 on bad input */
int read_move(const char *player_name, int *row, int *col) {
    printf("%s, enter your move (row col): ", player_name);
    fflush(stdout);
    if (scanf("%d %d", row, col) != 2) {
        /* flush bad input */
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    (*row)--;   /* convert to 0-based */
    (*col)--;
    return 1;
}

int valid(int r, int c) {
    return r >= 0 && r < m && c >= 0 && c < m;
}

/* ── connectivity check (Passer wins?) ───────────────────────
   BFS/DFS from every PASSER cell in row 0 downward.
   Allowed moves: down, left, right, down-left, down-right.
   We reach row (m-1) → Passer wins.                          */
int passer_wins(void) {
    /* visited array */
    int *vis = calloc(m * m, sizeof(int));
    /* simple stack-based DFS */
    int *stack = malloc(m * m * 2 * sizeof(int)); /* store (r,c) pairs */
    int top = 0;

    /* seed: all Passer cells in row 0 */
    for (int j = 0; j < m; j++) {
        if (board[0][j] == PASSER) {
            if (!vis[0 * m + j]) {
                vis[0 * m + j] = 1;
                stack[top++] = 0;
                stack[top++] = j;
            }
        }
    }

    /* directions: down, left, right, down-left, down-right */
    int dr[] = {1,  0,  0,  1,  1};
    int dc[] = {0, -1,  1, -1,  1};

    int found = 0;
    while (top > 0 && !found) {
        int c = stack[--top];
        int r = stack[--top];

        if (r == m - 1) { found = 1; break; }

        for (int d = 0; d < 5; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (valid(nr, nc) && !vis[nr * m + nc] && board[nr][nc] == PASSER) {
                vis[nr * m + nc] = 1;
                stack[top++] = nr;
                stack[top++] = nc;
            }
        }
    }

    free(vis);
    free(stack);
    return found;
}

/* ── board full check ─────────────────────────────────────── */
int board_full(void) {
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

/* ── main ─────────────────────────────────────────────────── */
int main(void) {
    printf("=== EATER BOARD GAME ===\n");
    printf("Enter board size m (m > 2): ");
    while (scanf("%d", &m) != 1 || m <= 2) {
        printf("Invalid. m must be an integer > 2: ");
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }

    alloc_board();

    printf("\nRules reminder:\n");
    printf("  P = Passer  |  E = Eater\n");
    printf("  Passer tries to connect TOP row to BOTTOM row.\n");
    printf("  Eater tries to fill the board without letting Passer connect.\n");
    printf("  Both pick a cell each turn simultaneously.\n");
    printf("  If both pick the SAME cell, Eater's marker stays.\n");
    printf("  Passer moves: down, left, right, down-left, down-right.\n\n");

    int turn = 1;

    while (1) {
        print_board();
        printf("--- Turn %d ---\n", turn);

        int pr, pc, er, ec;

        /* --- get Passer move --- */
        while (1) {
            if (!read_move("Passer", &pr, &pc)) {
                printf("  Bad input, try again.\n");
                continue;
            }
            if (!valid(pr, pc)) {
                printf("  Out of range (1-%d). Try again.\n", m);
                continue;
            }
            break;
        }

        /* --- get Eater move --- */
        while (1) {
            if (!read_move("Eater", &er, &ec)) {
                printf("  Bad input, try again.\n");
                continue;
            }
            if (!valid(er, ec)) {
                printf("  Out of range (1-%d). Try again.\n", m);
                continue;
            }
            break;
        }

        /* --- resolve placements --- */
        if (pr == er && pc == ec) {
            /* conflict: Eater wins the cell */
            printf("  CONFLICT at (%d,%d)! Eater's marker stays.\n",
                   pr + 1, pc + 1);
            board[er][ec] = EATER;
        } else {
            /* Passer cell */
            if (board[pr][pc] == EMPTY) {
                board[pr][pc] = PASSER;
            } else {
                printf("  Passer's cell (%d,%d) was already occupied — move wasted.\n",
                       pr + 1, pc + 1);
            }
            /* Eater cell */
            if (board[er][ec] == EMPTY) {
                board[er][ec] = EATER;
            } else {
                printf("  Eater's cell (%d,%d) was already occupied — move wasted.\n",
                       er + 1, ec + 1);
            }
        }

        /* --- check win conditions --- */
        if (passer_wins()) {
            print_board();
            printf("*** PASSER WINS! A connected path from top to bottom exists! ***\n");
            break;
        }

        if (board_full()) {
            print_board();
            printf("*** EATER WINS! The board is full and Passer has no connected path! ***\n");
            break;
        }

        turn++;
    }

    free_board();
    return 0;
}