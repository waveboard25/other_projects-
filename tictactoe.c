/*
 * ╔══════════════════════════════════╗
 *       TIC TAC TOE — C Edition
 * ╚══════════════════════════════════╝
 *  Two-player game | ASCII UI
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Board ── */
char board[3][3];

/* ── Colors (ANSI escape codes) ── */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BG_DARK "\033[100m"

/* ────────────────────────────────── */
/*  Clear the terminal screen         */
/* ────────────────────────────────── */
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ────────────────────────────────── */
/*  Print the welcome banner           */
/* ────────────────────────────────── */
void print_banner() {
    printf(CYAN BOLD);
    printf("  ╔══════════════════════════════════════╗\n");
    printf("  ║                                      ║\n");
    printf("  ║     ♟  TIC  TAC  TOE  ♟             ║\n");
    printf("  ║                                      ║\n");
    printf("  ╚══════════════════════════════════════╝\n");
    printf(RESET);
}

/* ────────────────────────────────── */
/*  Print the legend / help bar        */
/* ────────────────────────────────── */
void print_legend() {
    printf(YELLOW "  Player 1: " RED BOLD "X" RESET
           YELLOW "   |   Player 2: " BLUE BOLD "O" RESET "\n\n");

    /* Position reference grid */
    printf(BOLD WHITE "  Cell positions:\n" RESET);
    printf("  ┌───┬───┬───┐\n");
    printf("  │ " CYAN "1" RESET " │ " CYAN "2" RESET " │ " CYAN "3" RESET " │\n");
    printf("  ├───┼───┼───┤\n");
    printf("  │ " CYAN "4" RESET " │ " CYAN "5" RESET " │ " CYAN "6" RESET " │\n");
    printf("  ├───┼───┼───┤\n");
    printf("  │ " CYAN "7" RESET " │ " CYAN "8" RESET " │ " CYAN "9" RESET " │\n");
    printf("  └───┴───┴───┘\n\n");
}

/* ────────────────────────────────── */
/*  Initialise all cells to ' '        */
/* ────────────────────────────────── */
void init_board() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = ' ';
}

/* ────────────────────────────────── */
/*  Render a single cell with colour   */
/* ────────────────────────────────── */
void print_cell(char ch) {
    if (ch == 'X')
        printf(RED BOLD " X " RESET);
    else if (ch == 'O')
        printf(BLUE BOLD " O " RESET);
    else
        printf("   ");          /* empty */
}

/* ────────────────────────────────── */
/*  Draw the game board                */
/* ────────────────────────────────── */
void print_board() {
    printf(WHITE BOLD "  ┌───┬───┬───┐\n" RESET);
    for (int r = 0; r < 3; r++) {
        printf(WHITE BOLD "  │" RESET);
        for (int c = 0; c < 3; c++) {
            print_cell(board[r][c]);
            printf(WHITE BOLD "│" RESET);
        }
        printf("\n");
        if (r < 2)
            printf(WHITE BOLD "  ├───┼───┼───┤\n" RESET);
    }
    printf(WHITE BOLD "  └───┴───┴───┘\n" RESET);
}

/* ────────────────────────────────── */
/*  Check if 'player' has won          */
/* ────────────────────────────────── */
int check_win(char p) {
    /* Rows & columns */
    for (int i = 0; i < 3; i++) {
        if (board[i][0]==p && board[i][1]==p && board[i][2]==p) return 1;
        if (board[0][i]==p && board[1][i]==p && board[2][i]==p) return 1;
    }
    /* Diagonals */
    if (board[0][0]==p && board[1][1]==p && board[2][2]==p) return 1;
    if (board[0][2]==p && board[1][1]==p && board[2][0]==p) return 1;
    return 0;
}

/* ────────────────────────────────── */
/*  Check for a draw (board full)      */
/* ────────────────────────────────── */
int check_draw() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == ' ') return 0;
    return 1;
}

/* ────────────────────────────────── */
/*  Get a valid move from the player   */
/* ────────────────────────────────── */
int get_move(char player) {
    int pos;
    const char *color = (player == 'X') ? RED BOLD : BLUE BOLD;

    while (1) {
        printf("  %s%c" RESET " → Enter position (1-9): ", color, player);
        if (scanf("%d", &pos) != 1) {
            /* flush bad input */
            while (getchar() != '\n');
            printf(YELLOW "  ⚠  Please enter a number.\n" RESET);
            continue;
        }
        if (pos < 1 || pos > 9) {
            printf(YELLOW "  ⚠  Choose between 1 and 9.\n" RESET);
            continue;
        }
        int r = (pos - 1) / 3;
        int c = (pos - 1) % 3;
        if (board[r][c] != ' ') {
            printf(YELLOW "  ⚠  That cell is already taken!\n" RESET);
            continue;
        }
        return pos;
    }
}

/* ────────────────────────────────── */
/*  Print the result screen            */
/* ────────────────────────────────── */
void print_result(char winner) {
    printf("\n");
    if (winner == 'D') {
        printf(YELLOW BOLD
               "  ╔════════════════════════════╗\n"
               "  ║   It's a Draw! 🤝           ║\n"
               "  ╚════════════════════════════╝\n"
               RESET);
    } else {
        const char *color = (winner == 'X') ? RED : BLUE;
        printf(GREEN BOLD
               "  ╔════════════════════════════╗\n");
        printf("  ║  ");
        printf("%sPlayer %c" RESET GREEN BOLD " wins! 🎉       ║\n",
               color, winner);
        printf("  ╚════════════════════════════╝\n"
               RESET);
    }
}

/* ────────────────────────────────── */
/*  Ask the players to play again      */
/* ────────────────────────────────── */
int ask_play_again() {
    char ch;
    printf(CYAN "\n  Play again? (y / n): " RESET);
    scanf(" %c", &ch);
    return (ch == 'y' || ch == 'Y');
}

/* ────────────────────────────────── */
/*  Main game loop                     */
/* ────────────────────────────────── */
int main() {
    int scores[2] = {0, 0};   /* X score, O score */

    do {
        init_board();
        char current = 'X';   /* X always starts */
        int moves    = 0;
        char winner  = 0;

        while (1) {
            clear_screen();
            print_banner();

            /* Score board */
            printf(BOLD "  Score  →  "
                   RED "X: %d" RESET BOLD "   |   "
                   BLUE "O: %d\n\n" RESET,
                   scores[0], scores[1]);

            print_legend();
            print_board();
            printf("\n");

            int pos = get_move(current);
            int r   = (pos - 1) / 3;
            int c   = (pos - 1) % 3;
            board[r][c] = current;
            moves++;

            if (check_win(current)) {
                winner = current;
                scores[current == 'X' ? 0 : 1]++;
                break;
            }
            if (check_draw()) {
                winner = 'D';
                break;
            }

            current = (current == 'X') ? 'O' : 'X';
        }

        /* Final board */
        clear_screen();
        print_banner();
        printf(BOLD "  Score  →  "
               RED "X: %d" RESET BOLD "   |   "
               BLUE "O: %d\n\n" RESET,
               scores[0], scores[1]);
        print_board();
        print_result(winner);

    } while (ask_play_again());

    printf(CYAN BOLD "\n  Thanks for playing! Goodbye 👋\n\n" RESET);
    return 0;
}
