#include <stdio.h>

char b[3][3];

void init() {
    int k = 1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            b[i][j] = '0' + k++;
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", b[i][0], b[i][1], b[i][2]);
        if (i < 2) printf("---+---+---\n");
    }
    printf("\n");
}

int win() {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] == b[i][1] && b[i][1] == b[i][2]) return 1;
        if (b[0][i] == b[1][i] && b[1][i] == b[2][i]) return 1;
    }
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) return 1;
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) return 1;
    return 0;
}

int main() {
    int pos, turn = 0;
    char player = 'X';
    init();

    while (1) {
        printBoard();
        printf("Player %c, enter position (1-9): ", player);
        scanf("%d", &pos);

        if (pos < 1 || pos > 9) {
            printf("Invalid!\n");
            continue;
        }

        int r = (pos - 1) / 3, c = (pos - 1) % 3;
        if (b[r][c] == 'X' || b[r][c] == 'O') {
            printf("Already taken!\n");
            continue;
        }

        b[r][c] = player;
        if (win()) {
            printBoard();
            printf("Player %c wins!\n", player);
            break;
        }

        if (++turn == 9) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }
    return 0;
}