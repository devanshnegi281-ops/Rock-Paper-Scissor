#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "winner.c"
#include "points.c"
#include "userauthentication.c"

int main()
{
    int playerChoice, computerChoice;
    int p1 = 0, c1 = 0, result;
    int *p = &p1, *c = &c1;
    int ch;
    char playAgain;

    srand((unsigned int)time(NULL));

    int safe = userauthentication();

    if (safe != 1)
    {
        printf("\nAuthentication failed!\n");
        return 0;
    }

    while (1)
    {
        printf("\n------------ Rock, Paper, Scissors Game -----------");
        printf("\n1. Rock");
        printf("\n2. Paper");
        printf("\n3. Scissors");
        printf("\n---------------------------------------------------");
        printf("\nEnter your choice (1, 2, or 3): ");

        if (scanf("%d", &playerChoice) != 1)
        {
            if (feof(stdin))
                break;

            printf("\nInvalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF)
                break;

            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        if (playerChoice < 1 || playerChoice > 3)
        {
            printf("\nInvalid choice! Enter a number between 1 and 3.\n");
            if (ch == EOF)
                break;
            continue;
        }

        computerChoice = (rand() % 3) + 1;

        printf("\nUser chose: %d (%s)", playerChoice, (playerChoice == 1) ? "Rock" : (playerChoice == 2) ? "Paper" : "Scissors");

        printf("\nComputer chose: %d (%s)", computerChoice, (computerChoice == 1) ? "Rock" : (computerChoice == 2) ? "Paper" : "Scissors");

        result = winner(playerChoice, computerChoice);

        points(result, p, c);

        printf("\n\n---------- SCOREBOARD ----------");
        printf("\nPlayer   = %d", *p);
        printf("\nComputer = %d", *c);
        printf("\n--------------------------------\n");

        if (result == -1)
        {
            printf("\nGame is a tie!\n");
        }
        else if (result == 1)
        {
            printf("\nYou won the game!\n");
        }
        else
        {
            printf("\nYou lost the game!\n");
        }

        printf("\nDo you want to play again? (y/n): ");

        if (scanf(" %c", &playAgain) != 1)
            break;

        while ((ch = getchar()) != '\n' && ch != EOF);

        if (playAgain != 'y' && playAgain != 'Y')
            break;
    }

    printf("\nThanks for playing! Goodbye.\n");

    return 0;
}
