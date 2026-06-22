#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX 30

typedef struct {
    int mine;
    int revealed;
    int flagged;
    int adj;
} Cell;

Cell board[MAX][MAX];
int rows, cols, mines;
int firstMove = 1;
int revealedCount = 0;

void clearScreen() {
    printf("\033[2J\033[H");
}

int inBounds(int r, int c) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

void calculateAdj() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c].mine) continue;
            int cnt = 0;
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr, nc = c + dc;
                    if (inBounds(nr, nc) && board[nr][nc].mine) cnt++;
                }
            board[r][c].adj = cnt;
        }
    }
}

void placeMines(int safeR, int safeC) {
    int placed = 0;
    while (placed < mines) {
        int r = rand() % rows;
        int c = rand() % cols;

        if (board[r][c].mine) continue;
        if (abs(r - safeR) <= 1 && abs(c - safeC) <= 1) continue;

        board[r][c].mine = 1;
        placed++;
    }
    calculateAdj();
}

void reveal(int r, int c) {
    if (!inBounds(r, c)) return;
    if (board[r][c].revealed || board[r][c].flagged) return;

    board[r][c].revealed = 1;
    revealedCount++;

    if (board[r][c].adj != 0) return;

    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++)
            if (dr || dc)
                reveal(r + dr, c + dc);
}

void printBoard(int showAll) {
    clearScreen();

    printf("\n");
    printf("══════════════════════════════════════════════════════\n");
    printf("                    MINESWEEPER\n");
    printf("══════════════════════════════════════════════════════\n");
    printf("Mines: %d\n\n", mines);

    // Column headers - adjusted for perfect alignment
    printf("   ");                    // 3 spaces to match row label
    for (int c = 0; c < cols; c++) {
        printf("%3d", c);
    }
    printf("\n");

    for (int r = 0; r < rows; r++) {
        printf("%3d ", r);           // Row label

        for (int c = 0; c < cols; c++) {
            Cell *cell = &board[r][c];

            if (showAll && cell->mine) {
                printf(" 💣");
            }
            else if (cell->flagged) {
                printf(" ⚑ ");
            }
            else if (!cell->revealed) {
                printf(" ■ ");
            }
            else if (cell->mine) {
                printf(" ✹ ");
            }
            else if (cell->adj == 0) {
                printf(" · ");
            }
            else {
                printf(" %d ", cell->adj);
            }
        }
        printf("\n");
    }

    printf("\nCommands:\n");
    printf("open r c\n");
    printf("flag r c\n");
    printf("quit\n\n");
}

int checkWin() {
    return revealedCount == rows * cols - mines;
}

void initGame(int r, int c, int m) {
    rows = r; 
    cols = c; 
    mines = m;
    revealedCount = 0;
    firstMove = 1;
    memset(board, 0, sizeof(board));
}

int main() {
    srand((unsigned)time(NULL));

    int choice;
    printf("====================================\n");
    printf("      TERMINAL MINESWEEPER\n");
    printf("====================================\n");
    printf("1. Easy   (9x9, 10 mines)\n");
    printf("2. Medium (16x16, 40 mines)\n");
    printf("3. Hard   (24x24, 99 mines)\n");
    printf("4. Custom\n");
    printf("Choice: ");

    scanf("%d", &choice);

    if (choice == 1) initGame(9, 9, 10);
    else if (choice == 2) initGame(16, 16, 40);
    else if (choice == 3) initGame(24, 24, 99);
    else {
        int r, c, m;
        printf("Rows (max 30): "); scanf("%d", &r);
        printf("Cols (max 30): "); scanf("%d", &c);
        printf("Mines: "); scanf("%d", &m);

        if (r < 2 || c < 2 || r > 30 || c > 30 || m >= r * c) {
            printf("Invalid size.\n");
            return 0;
        }
        initGame(r, c, m);
    }

    char cmd[20];
    while (1) {
        printBoard(0);

        int r, c;
        printf("> ");

        if (scanf("%19s", cmd) != 1) break;

        if (strcmp(cmd, "quit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (scanf("%d %d", &r, &c) != 2) {
            printf("Invalid input!\n");
            while(getchar() != '\n');
            continue;
        }

        if (!inBounds(r, c)) {
            printf("Invalid coordinates!\n");
            continue;
        }

        if (strcmp(cmd, "flag") == 0) {
            if (!board[r][c].revealed)
                board[r][c].flagged = !board[r][c].flagged;
        }
        else if (strcmp(cmd, "open") == 0) {
            if (board[r][c].flagged) continue;

            if (firstMove) {
                placeMines(r, c);
                firstMove = 0;
            }

            if (board[r][c].mine) {
                board[r][c].revealed = 1;
                printBoard(1);
                printf("\nGAME OVER!\n");
                return 0;
            }

            reveal(r, c);

            if (checkWin()) {
                printBoard(1);
                printf("\nYOU WIN!\n");
                return 0;
            }
        }
    }

    return 0;
}