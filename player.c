/*
  Player's Performance Application
  Data STructure used: Singly Linked List
  Done by :
  1602-24-737-052
  1602-24-737-035
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct player {
    char name[30];
    int goals;
    int assists;
    struct player *next;
};

struct player *head = NULL;

/* Add a new player */
void addPlayer() {
    struct player *newnode = (struct player *)malloc(sizeof(struct player));

    if (newnode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Player Name: ");
    scanf("%s", newnode->name);

    printf("Enter Goals: ");
    scanf("%d", &newnode->goals);

    printf("Enter Assists: ");
    scanf("%d", &newnode->assists);

    newnode->next = head;
    head = newnode;

    printf("Player added successfully!\n");
}

/* Display all players */
void displayPlayers() {
    struct player *temp = head;

    if (temp == NULL) {
        printf("No player records available.\n");
        return;
    }

    printf("\n--- Player List ---\n");
    while (temp != NULL) {
        printf("\nName: %s", temp->name);
        printf("\nGoals: %d", temp->goals);
        printf("\nAssists: %d", temp->assists);
        printf("\nPerformance Score: %d\n",
               temp->goals + temp->assists);
        temp = temp->next;
    }
}

/* Search player by name */
void searchPlayer() {
    char searchName[30];
    struct player *temp = head;

    printf("Enter player name to search: ");
    scanf("%s", searchName);

    while (temp != NULL) {
        if (strcmp(temp->name, searchName) == 0) {
            printf("\nPlayer Found!");
            printf("\nGoals: %d", temp->goals);
            printf("\nAssists: %d", temp->assists);
            printf("\nPerformance Score: %d\n",
                   temp->goals + temp->assists);
            return;
        }
        temp = temp->next;
    }

    printf("Player not found.\n");
}

/* Delete a player */
void deletePlayer() {
    char name[30];
    struct player *temp = head, *prev = NULL;

    printf("Enter player name to delete: ");
    scanf("%s", name);

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Player not found.\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Player deleted successfully.\n");
}

/* Rank players by performance and display them */
void rankPlayers() {
    struct player *i, *j;
    int rank = 1;

    if (head == NULL) {
        printf("No players to rank.\n");
        return;
    }

    /* Sorting players by performance */
    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {

            int score1 = i->goals + i->assists;
            int score2 = j->goals + j->assists;

            if (score1 < score2) {
                char tempName[30];
                int tempGoals, tempAssists;

                strcpy(tempName, i->name);
                tempGoals = i->goals;
                tempAssists = i->assists;

                strcpy(i->name, j->name);
                i->goals = j->goals;
                i->assists = j->assists;

                strcpy(j->name, tempName);
                j->goals = tempGoals;
                j->assists = tempAssists;
            }
        }
    }

    /* Display ranked players */
    printf("\n--- Player Rankings (Highest Performance First) ---\n");
    for (i = head; i != NULL; i = i->next) {
        printf("\nRank %d", rank++);
        printf("\nName: %s", i->name);
        printf("\nGoals: %d", i->goals);
        printf("\nAssists: %d", i->assists);
        printf("\nPerformance Score: %d\n",
               i->goals + i->assists);
    }
}

/* Main function */
int main() {
    int choice;

    while (1) {
        printf("\n===== Football Player Performance Tracker =====\n");
        printf("1. Add Player\n");
        printf("2. Display Players\n");
        printf("3. Search Player\n");
        printf("4. Delete Player\n");
        printf("5. Rank Players by Performance\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPlayer(); break;
            case 2: displayPlayers(); break;
            case 3: searchPlayer(); break;
            case 4: deletePlayer(); break;
            case 5: rankPlayers(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}