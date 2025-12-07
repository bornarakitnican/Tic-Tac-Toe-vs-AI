#include <stdio.h>

char board[3][3] =
{
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

void printBoard()
{
    printf("\n");
    for (int i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c\n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) printf("---+---+---\n");
    }
    printf("\n");
}


int evaluate()//checks for winner
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            if (board[i][0] == 'O') return +10;
            if (board[i][0] == 'X') return -10;
        }
    }

    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            if (board[0][i] == 'O') return +10;
            if (board[0][i] == 'X') return -10;
        }
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        if (board[0][0] == 'O') return +10;
        if (board[0][0] == 'X') return -10;
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        if (board[0][2] == 'O') return +10;
        if (board[0][2] == 'X') return -10;
    }

    return 0;
}

int movesLeft()
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 1;
    return 0;
}

int minimax(int depth, int isMax)
{
    int score = evaluate();

    if (score == 10) return score - depth;  
    if (score == -10) return score + depth;
    if (!movesLeft()) return 0;

    if (isMax)
    {
        int best = -1000;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'O';

                    best = (best > minimax(depth + 1, 0)) ?
                           best : minimax(depth + 1, 0);

                    board[i][j] = ' ';
                }

        return best;
    }
    else
    {
        int best = 1000;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'X';

                    best = (best < minimax(depth + 1, 1)) ?
                           best : minimax(depth + 1, 1);

                    board[i][j] = ' ';
                }

        return best;
    }
}

void bestMove()
{
    int bestVal = -1000;
    int row = -1, col = -1;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = 'O';

                int moveVal = minimax(0, 0);

                board[i][j] = ' ';

                if (moveVal > bestVal)
                {
                    row = i;
                    col = j;
                    bestVal = moveVal;
                }
            }

    board[row][col] = 'O';
}

int main()
{
    int x, y;

    while (1)
    {
        printBoard();

        if (!movesLeft() || evaluate() != 0) break;

        printf("Enter row and column (1-3): ");
        scanf("%d %d", &x, &y);
        x--; 
        y--;

        if (board[x][y] != ' ')
        {
            printf("Invalid move!\n");
            continue;
        }

        board[x][y] = 'X';

        if (!movesLeft() || evaluate() != 0) break;

        bestMove();
    }

    printBoard();

    int score = evaluate();
    if (score == 10) printf("AI wins!\n");
    else if (score == -10) printf("You win!\n");
    else printf("Draw!\n");

    return 0;
}
