#include <stdlib.h>
#include "winner.c"
#include "points.c"
#include "userauthentication.c"
void main()
{
    int playerChoice, computerChoice, p1=0, c1=0, result;
    int *p=&p1 , *c=&c1;
    char playAgain;
    int safe = userauthentication();
    if(safe == 1)
    {
    do
    {
        printf("\n------------ Rock, Paper, Scissors Game -----------");
        printf("\n1. Rock");
        printf("\n2. Paper");
        printf("\n3. Scissors");
        printf("\n---------------------------------------------------");
        printf("\nEnter your choice (1, 2, or 3): ");
        scanf("%d", &playerChoice);
        if (playerChoice < 1 || playerChoice > 3)
        {
            printf("Invalid choice! Please enter a number between 1 and 3.\n");
            while (getchar() != '\n');
            continue;
        }
        computerChoice = (rand() % 3) + 1;
        printf("\nUser chose: %d (%s)", playerChoice, (playerChoice == 1) ? "Rock" : (playerChoice == 2) ? "Paper" : "Scissors");
        printf("\nComputer chose: %d (%s)", computerChoice, (computerChoice == 1) ? "Rock" : (computerChoice == 2) ? "Paper" : "Scissors");
        result = winner(playerChoice,computerChoice);
        points(result,p,c);
        printf("\nPlayer = %d \nComputer = %d\n",*p,*c);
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
        while (getchar() != '\n');
        scanf("%c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');
    printf("Thanks for playing! Goodbye.\n");
    }
    else
    printf("Enter correct Credentials");
}