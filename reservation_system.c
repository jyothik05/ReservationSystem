#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5  // Maximum seats

typedef struct node {
    int id;
    char name[20];
    struct node *next;
} Node;

Node *booked = NULL, *waitFront = NULL, *waitRear = NULL;
int seatCount = 0, idCounter = 1;

// Function prototypes
void book();
void cancel();
void showBooked();
void showWaiting();
void searchPassenger();
void showSummary();
void freeAll();

int main() {
    int ch;
    do {
        printf("\n========= TICKET BOOKING SYSTEM =========\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Show Booked Passengers\n");
        printf("4. Show Waiting List\n");
        printf("5. Search Passenger\n");
        printf("6. Show Summary\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1: book(); break;
            case 2: cancel(); break;
            case 3: showBooked(); break;
            case 4: showWaiting(); break;
            case 5: searchPassenger(); break;
            case 6: showSummary(); break;
            case 7: freeAll(); printf("Exiting... All memory freed.\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while(ch != 7);
    return 0;
}

void book() {
    char name[20];
    printf("Enter passenger name: ");
    scanf("%s", name);

    Node *newNode = malloc(sizeof(Node));
    newNode->id = idCounter++;
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (seatCount < MAX) {
        newNode->next = booked;
        booked = newNode;
        seatCount++;
        printf("✅ Ticket booked successfully! ID: %d\n", newNode->id);
    } else {
        if (waitRear == NULL)
            waitFront = waitRear = newNode;
        else {
            waitRear->next = newNode;
            waitRear = newNode;
        }
        printf("⚠️  All seats full! Added to waiting list. ID: %d\n", newNode->id);
    }
}

void cancel() {
    if (!booked) { printf("❌ No bookings to cancel.\n"); return; }

    int id;
    printf("Enter passenger ID to cancel: ");
    scanf("%d", &id);

    Node *temp = booked, *prev = NULL;
    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("❌ ID not found in booked list.\n");
        return;
    }

    if (prev) prev->next = temp->next;
    else booked = temp->next;

    free(temp);
    seatCount--;
    printf("✅ Ticket cancelled successfully!\n");

    // Move first waiting passenger to booked list
    if (waitFront) {
        Node *moved = waitFront;
        waitFront = waitFront->next;
        if (!waitFront) waitRear = NULL;

        moved->next = booked;
        booked = moved;
        seatCount++;
        printf("🔁 Passenger '%s' (ID:%d) moved from waiting list to booked list.\n",
               moved->name, moved->id);
    }
}

void showBooked() {
    Node *t = booked;
    if (!t) { printf("No booked passengers.\n"); return; }

    printf("\n🟩 Booked Passengers:\n");
    while (t) {
        printf("  ID: %-3d | Name: %-10s\n", t->id, t->name);
        t = t->next;
    }
}

void showWaiting() {
    Node *t = waitFront;
    if (!t) { printf("No waiting passengers.\n"); return; }

    printf("\n🟨 Waiting List:\n");
    while (t) {
        printf("  ID: %-3d | Name: %-10s\n", t->id, t->name);
        t = t->next;
    }
}

void searchPassenger() {
    if (!booked && !waitFront) {
        printf("No passengers found.\n");
        return;
    }

    int id;
    printf("Enter passenger ID to search: ");
    scanf("%d", &id);

    Node *t = booked;
    while (t) {
        if (t->id == id) {
            printf("✅ Passenger found in Booked List: %s (ID:%d)\n", t->name, t->id);
            return;
        }
        t = t->next;
    }

    t = waitFront;
    while (t) {
        if (t->id == id) {
            printf("⚠️ Passenger found in Waiting List: %s (ID:%d)\n", t->name, t->id);
            return;
        }
        t = t->next;
    }

    printf("❌ Passenger not found.\n");
}

void showSummary() {
    int waitCount = 0;
    Node *t = waitFront;
    while (t) { waitCount++; t = t->next; }

    printf("\n===== SUMMARY =====\n");
    printf("Total Booked Seats: %d / %d\n", seatCount, MAX);
    printf("Total Waiting Passengers: %d\n", waitCount);

    if (waitFront)
        printf("Next Waiting Passenger: %s (ID:%d)\n", waitFront->name, waitFront->id);
    else
        printf("No one in waiting list.\n");
}

void freeAll() {
    Node *temp;
    while (booked) {
        temp = booked;
        booked = booked->next;
        free(temp);
    }
    while (waitFront) {
        temp = waitFront;
        waitFront = waitFront->next;
        free(temp);
    }
}
