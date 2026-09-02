int winner(int playerChoice, int computerChoice)
{
    if (playerChoice == computerChoice)
        return -1;
    if ((playerChoice == 1 && computerChoice == 3) || (playerChoice == 2 && computerChoice == 1) || (playerChoice == 3 && computerChoice == 2))
        return 1;
    else
        return 0;
}