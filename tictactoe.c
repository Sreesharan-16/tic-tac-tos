#include <stdio.h>
#include <stdlib.h>

void clearInputBuffer(void);
void initBoard(char board[3][3]);
void printBoard(const char board[3][3]);
int isValidMove(const char board[3][3], int row, int col);
void makeMove(char board[3][3], int row, int col, char mark);
char checkWin(const char board[3][3]);
int isBoardFull(const char board[3][3]);
void getComputerMove(const char board[3][3], char aiMark, int *outRow, int *outCol);
void printScoreboard(int scoreX, int scoreO, int draws);
void playGame(int vsComputer, int *scoreX, int *scoreO, int *draws);

int main(void)
{
    int choice, scoreX = 0, scoreO = 0, draws = 0;
    char again;

    do {
        printf("\n1. Two Players\n2. Vs Computer\n3. Scoreboard\n4. Exit\nChoice: ");
        choice = 0;
        if (scanf("%d", &choice) == EOF)
            break;
        clearInputBuffer();

        switch (choice) {
        case 1:
        case 2:
            do {
                playGame(choice == 2, &scoreX, &scoreO, &draws);
                do {
                    printf("Play again? (y/n): ");
                    if (scanf(" %c", &again) == EOF)
                        return 0;
                    clearInputBuffer();
                } while (again != 'y' && again != 'n');
            } while (again == 'y');
            break;
        case 3:
            printScoreboard(scoreX, scoreO, draws);
            break;
        case 4:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}

/* Discard the rest of the current input line */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void initBoard(char board[3][3])
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void printBoard(const char board[3][3])
{
    printf("\n    1   2   3\n");
    for (int i = 0; i < 3; i++) {
        printf("%d   %c | %c | %c\n", i + 1, board[i][0], board[i][1], board[i][2]);
        if (i < 2)
            printf("   ---+---+---\n");
    }
    printf("\n");
}

/* row and col are 1-based */
int isValidMove(const char board[3][3], int row, int col)
{
    return row >= 1 && row <= 3 && col >= 1 && col <= 3
           && board[row - 1][col - 1] == ' ';
}

void makeMove(char board[3][3], int row, int col, char mark)
{
    board[row - 1][col - 1] = mark;
}

/* Returns the winning mark, or ' ' if there is no winner */
char checkWin(const char board[3][3])
{
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    if (board[1][1] != ' ') {
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
            return board[1][1];
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
            return board[1][1];
    }
    return ' ';
}

int isBoardFull(const char board[3][3])
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

/* Strategy: win, block, center, corners, then any free cell */
void getComputerMove(const char board[3][3], char aiMark, int *outRow, int *outCol)
{
    char human = (aiMark == 'O') ? 'X' : 'O';
    char marks[2] = { aiMark, human };
    char temp[3][3];
    /* center, four corners, four edges */
    int order[9][2] = { {2,2}, {1,1}, {1,3}, {3,1}, {3,3}, {1,2}, {2,1}, {2,3}, {3,2} };

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            temp[i][j] = board[i][j];

    /* First pass finds a winning cell, second pass finds a cell to block */
    for (int m = 0; m < 2; m++) {
        for (int r = 1; r <= 3; r++) {
            for (int c = 1; c <= 3; c++) {
                if (!isValidMove(board, r, c))
                    continue;
                makeMove(temp, r, c, marks[m]);
                char winner = checkWin((const char (*)[3])temp);
                makeMove(temp, r, c, ' ');
                if (winner == marks[m]) {
                    *outRow = r;
                    *outCol = c;
                    return;
                }
            }
        }
    }

    for (int k = 0; k < 9; k++) {
        if (isValidMove(board, order[k][0], order[k][1])) {
            *outRow = order[k][0];
            *outCol = order[k][1];
            return;
        }
    }
}

void printScoreboard(int scoreX, int scoreO, int draws)
{
    printf("\n--- Scoreboard ---\nX wins: %d\nO wins: %d\nDraws : %d\n", scoreX, scoreO, draws);
}

void playGame(int vsComputer, int *scoreX, int *scoreO, int *draws)
{
    char board[3][3];
    char currentPlayer = 'X';
    int row, col;

    initBoard(board);

    while (1) {
        printBoard((const char (*)[3])board);

        if (vsComputer && currentPlayer == 'O') {
            getComputerMove((const char (*)[3])board, 'O', &row, &col);
            printf("Computer plays: %d %d\n", row, col);
        } else {
            printf("Player %c, enter row and column (1-3): ", currentPlayer);
            int result = scanf("%d %d", &row, &col);
            if (result == EOF)
                exit(0);
            clearInputBuffer();
            if (result != 2) {
                printf("Invalid input. Enter two numbers, for example: 2 3\n");
                continue;
            }
            if (!isValidMove((const char (*)[3])board, row, col)) {
                printf("Invalid move. Cell is occupied or out of range.\n");
                continue;
            }
        }

        makeMove(board, row, col, currentPlayer);

        if (checkWin((const char (*)[3])board) != ' ') {
            printBoard((const char (*)[3])board);
            printf("Player %c wins!\n", currentPlayer);
            if (currentPlayer == 'X')
                (*scoreX)++;
            else
                (*scoreO)++;
            return;
        }
        if (isBoardFull((const char (*)[3])board)) {
            printBoard((const char (*)[3])board);
            printf("It's a draw!\n");
            (*draws)++;
            return;
        }
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}
