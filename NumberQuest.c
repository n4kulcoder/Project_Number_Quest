#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_INPUT 100

int readChoice(int min, int max) {
    char input[MAX_INPUT];
    char *end;
    long value;

    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) return min - 1;
        value = strtol(input, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') end++;
        if (end != input && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("\033[31mInvalid input. Enter a number from %d to %d: \033[0m", min, max);
    }
}

void showTitle(void) {
    printf("\033[36m\n");
    printf("==================================================\n");
    printf("              NUMBER QUEST                        \n");
    printf("              SHADOW PROTOCOL                     \n");
    printf("==================================================\n");
    printf("\033[0m");
}

void showInstructions(void) {
    printf("\n\033[33mMISSION BRIEFING\033[0m\n");
    printf("The system has generated a secret number. Find it before\n");
    printf("your attempts run out. Each guess gives a HIGHER or LOWER hint.\n");
    printf("Choose a difficulty, solve the challenge, and earn points!\n");
    printf("\nDifficulty settings:\n");
    printf("  Easy   : 1-50   | 10 attempts\n");
    printf("  Medium : 1-100  |  7 attempts\n");
    printf("  Hard   : 1-500  |  8 attempts\n");
}

int playRound(int *bestScore) {
    int difficulty, limit, attempts, guess, secret, range, points, won = 0;
    int basePoints;

    printf("\n\033[35mSELECT DIFFICULTY\033[0m\n");
    printf("1. EASY\n2. MEDIUM\n3. HARD\nChoice: ");
    difficulty = readChoice(1, 3);

    switch (difficulty) {
        case 1: range = 50; limit = 10; basePoints = 100; break;
        case 2: range = 100; limit = 7; basePoints = 200; break;
        default: range = 500; limit = 8; basePoints = 300; break;
    }

    secret = rand() % range + 1;
    attempts = limit;

    printf("\n\033[32m[ SYSTEM ONLINE ]\033[0m\n");
    printf("Secret number range: 1 to %d\n", range);
    printf("Attempts available: %d\n", attempts);
    printf("\nStart guessing!\n");

    while (attempts > 0) {
        printf("\nAttempts left: %d | Enter guess: ", attempts);
        guess = readChoice(1, range);
        attempts--;

        if (guess == secret) {
            won = 1;
            points = basePoints + attempts * 10;
            printf("\033[32m\nACCESS GRANTED! You cracked the number.\n\033[0m");
            printf("You earned %d points!\n", points);
            if (points > *bestScore) {
                *bestScore = points;
                printf("\033[33mNEW SESSION HIGH SCORE!\033[0m\n");
            }
            break;
        } else if (guess < secret) {
            printf("\033[34mTOO LOW! Try a higher number.\033[0m\n");
        } else {
            printf("\033[31mTOO HIGH! Try a lower number.\033[0m\n");
        }
    }

    if (!won) {
        printf("\033[31m\nACCESS DENIED. Attempts exhausted.\n\033[0m");
        printf("The secret number was %d.\n", secret);
        printf("Score for this round: 0\n");
    }
    return won;
}

int main(void) {
    int menu, bestScore = 0, again;
    srand((unsigned int)time(NULL));

    do {
        showTitle();
        printf("1. Start Mission\n2. Instructions\n3. Exit\n");
        printf("Select option: ");
        menu = readChoice(1, 3);

        switch (menu) {
            case 1:
                do {
                    playRound(&bestScore);
                    printf("\nSession best score: %d\n", bestScore);
                    printf("\n1. Play Again\n2. Main Menu\nChoice: ");
                    again = readChoice(1, 2);
                } while (again == 1);
                break;
            case 2:
                showInstructions();
                printf("\nPress Enter to return to menu...");
                { char pauseLine[MAX_INPUT]; fgets(pauseLine, sizeof(pauseLine), stdin); }
                break;
            case 3:
                printf("\n\033[36mSystem shutting down. Thanks for playing!\033[0m\n");
                break;
        }
    } while (menu != 3);

    return 0;
}
