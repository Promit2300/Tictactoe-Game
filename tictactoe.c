#include <stdio.h>

char board[9] = {'1','2','3','4','5','6','7','8','9'};
char currentPlayer = 'X';

void displayBoard() {
    printf("\n");
    for(int i=0;i<9;i++) {
        printf(" %c ", board[i]);
        if(i%3 != 2) printf("|");
        if(i%3 == 2 && i != 8)
            printf("\n---|---|---\n");
    }
    printf("\n\n");
}

int checkWin() {
    int winCombos[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for(int i=0;i<8;i++) {
        if(board[winCombos[i][0]] == currentPlayer &&
           board[winCombos[i][1]] == currentPlayer &&
           board[winCombos[i][2]] == currentPlayer)
            return 1;
    }
    return 0;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

int main() {
    int move, turns = 0;

    while(1) {
        displayBoard();
        printf("Player %c, enter position (1-9): ", currentPlayer);
        scanf("%d", &move);

        if(move < 1 || move > 9 || board[move-1] == 'X' || board[move-1] == 'O') {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[move-1] = currentPlayer;
        turns++;

        if(checkWin()) {
            displayBoard();
            printf("🎉 Player %c Wins!\n", currentPlayer);
            break;
        }

        if(turns == 9) {
            displayBoard();
            printf("🤝 It's a Draw!\n");
            break;
        }

        switchPlayer();
    }

    return 0;
}
