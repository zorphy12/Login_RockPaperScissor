#include <stdio.h>
#include <string.h>
#include <unistd.h>

void login();
void showMenu();
void startGame();
void about();
int getComputerChoice();
void loading();

char correctUser[] = "admin";
char correctPass[] = "admin123";

int main() {
    login();
    showMenu();
    return 0;
}

void login() {
    char username[20], password[20];
    int attempts = 3;

    do {
        printf("\n------ LOGIN --------------\n");
        printf("|                         |\n");
        printf("|     Username: ");
        scanf("%s", username);
        printf("|                         |\n");
        printf("|     Password: ");
        scanf("%s", password);
        printf("---------------------------\n");

        if (strcmp(username, correctUser) == 0 && strcmp(password, correctPass) == 0) {
            printf("\nLogin successful! Welcome, %s.\n", username);
            loading();
            break;
        } else {
            attempts--;
            printf("Invalid login! Attempts left: %d\n", attempts);
        }

        if (attempts == 0) {
            printf("Too many failed attempts. Exiting program.\n");
            _exit(0);
        }
    } while (attempts > 0);
}

void loading() {
    printf("\nLoading");
    for (int i = 0; i < 3; i++) {
        sleep(1);
        printf(".");
    }
    printf("\n\n");
}

void showMenu() {
    char choice;
    char confirm;

    do {
        printf("\n--- ROCK PAPER SCISSOR GAME----\n");
        printf("|          (S)tart              |\n");
        printf("|          (A)bout              |\n");
        printf("|          (E)xit               |\n");
        printf("---------------------------------\n");
        printf("Enter choice: ");
        scanf(" %c", &choice);

        if (choice == 's' || choice == 'S') {
            startGame();
        } else if (choice == 'a' || choice == 'A') {
            about();
        } else if (choice == 'e' || choice == 'E') {
            printf("Do you want to exit? (Y/N): ");
            scanf(" %c", &confirm);
            if (confirm == 'y' || confirm == 'Y') {
                printf("Exiting program... Goodbye!\n");
                break;
            }
        }
    } while (1);
}

void startGame() {
    int rounds, player, pScore = 0, cScore = 0;
    const char *moves[] = {"Rock", "Paper", "Scissors"};

    printf("\nEnter number of rounds: ");
    scanf("%d", &rounds);

    for (int i = 1; i <= rounds; i++) {
        printf("\nRound %d\n", i);
        printf("Choose: [1]Rock [2]Paper [3]Scissors: ");
        scanf("%d", &player);

        if (player < 1 || player > 3) {
            printf("Invalid choice! Try again.\n");
            i--;
            continue;
        }

        int computer = getComputerChoice();

        printf("Computer chose %s\n", moves[computer - 1]);

        if (player == computer) {
            printf("Draw!\n");
        } else if ((player == 1 && computer == 3) ||
                   (player == 2 && computer == 1) ||
                   (player == 3 && computer == 2)) {
            printf("You win this round!\n");
            pScore++;
        } else {
            printf("Computer wins this round!\n");
            cScore++;
        }
    }

    printf("\nFinal Scores:\n");
    printf("Player: %d\n", pScore);
    printf("Computer: %d\n", cScore);
    if (pScore > cScore) {
        printf("Congratulations! You win the game.\n");
    } else if (cScore > pScore) {
        printf("Sorry! Computer wins the game.\n");
    } else {
        printf("It's a tie game!\n");
    }
}

void about() {
    printf("\nINSTRUCTIONS:\n");
    printf("- Rock beats Scissors\n- Scissors beats Paper\n- Paper beats Rock\n");
    printf("Play against the computer and see who wins more rounds.\n");
}

int getComputerChoice() {
    return 1;
}
