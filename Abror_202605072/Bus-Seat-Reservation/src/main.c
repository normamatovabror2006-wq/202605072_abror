/*
 * Bus Seat Reservation - C Programming Final Project (2026 Fall)
 * Student ID: 202605072   Name: Abror Normamatov
 *
 * Bus layout: 2 seats on the left, aisle, 1 seat on the right.
 * Seats are numbered 1, 2, 3, ... Window seats: first and last seat of a row.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define ROWS 10
#define COLS 3
#define TOTAL (ROWS * COLS)          /* 30 seats */
#define PRICE 25000                  /* ticket price in KRW */
#define NAME_LEN 20
#define DATA_FILE "seats.txt"

typedef struct {
    int reserved;                    /* 0 = empty, 1 = reserved */
    char name[NAME_LEN];             /* passenger name          */
} Seat;

Seat seats[ROWS][COLS];              /* 2D array = seat map */

/* removes the rest of the input line */
void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* asks for a number; repeats if the user types letters */
int readInt(const char *prompt)
{
    int n, r;

    printf("%s", prompt);
    while ((r = scanf("%d", &n)) != 1) {
        if (r == EOF) {
            return 0;
        }
        clearLine();
        printf("Numbers only! %s", prompt);
    }
    clearLine();
    return n;
}

/* Asks for a seat number and gives back row and column through pointers.
   Returns 1 if the seat exists, otherwise 0. */
int getSeat(int *row, int *col)
{
    int n = readInt("Seat number (1-30): ");

    if (n < 1 || n > TOTAL) {
        printf("This seat does not exist.\n");
        return 0;
    }
    *row = (n - 1) / COLS;
    *col = (n - 1) % COLS;
    return 1;
}

void saveToFile(void)
{
    int i, j;
    FILE *fp = fopen(DATA_FILE, "w");

    if (fp == NULL) {
        return;
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (seats[i][j].reserved) {
                fprintf(fp, "%d %d %s\n", i, j, seats[i][j].name);
            }
        }
    }
    fclose(fp);
}

void loadFromFile(void)
{
    int r, c;
    char name[NAME_LEN];
    FILE *fp = fopen(DATA_FILE, "r");

    if (fp == NULL) {
        return;
    }
    while (fscanf(fp, "%d %d %19s", &r, &c, name) == 3) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
            seats[r][c].reserved = 1;
            strcpy(seats[r][c].name, name);
        }
    }
    fclose(fp);
}

void showSeats(void)
{
    int i, j;

    printf("\n  (O) DRIVER\n  -------------------------\n");
    for (i = 0; i < ROWS; i++) {
        printf("  ");
        for (j = 0; j < COLS; j++) {
            if (j == COLS - 1) {
                printf("      ");                /* aisle */
            }
            if (seats[i][j].reserved) {
                printf("[XX] ");
            } else {
                printf("[%2d] ", i * COLS + j + 1);
            }
        }
        printf("\n");
    }
    printf("  -------------------------\n");
    printf("  [nn] = available   [XX] = reserved\n");
    printf("  Window seats: first and last seat of each row\n");
}

void reserveSeat(void)
{
    int r, c;
    Seat *p;

    showSeats();
    if (!getSeat(&r, &c)) {
        return;
    }
    p = &seats[r][c];                            /* pointer to the chosen seat */
    if (p->reserved) {
        printf("Seat %d is already reserved by %s.\n", r * COLS + c + 1, p->name);
        return;
    }
    printf("Passenger name (one word): ");
    if (scanf("%19s", p->name) != 1) {
        return;
    }
    clearLine();
    p->reserved = 1;
    saveToFile();
    printf("Seat %d reserved for %s", r * COLS + c + 1, p->name);
    if (c == 0 || c == COLS - 1) {
        printf(" (window seat)");
    }
    printf(". Price: %d KRW\n", PRICE);
}

void cancelSeat(void)
{
    int r, c;
    Seat *p;

    if (!getSeat(&r, &c)) {
        return;
    }
    p = &seats[r][c];
    if (!p->reserved) {
        printf("This seat is not reserved.\n");
        return;
    }
    printf("Reservation of %s (seat %d) cancelled.\n", p->name, r * COLS + c + 1);
    p->reserved = 0;
    p->name[0] = '\0';
    saveToFile();
}

void searchPassenger(void)
{
    int i, j, found = 0;
    char name[NAME_LEN];

    printf("Passenger name: ");
    if (scanf("%19s", name) != 1) {
        return;
    }
    clearLine();
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (seats[i][j].reserved && strcmp(seats[i][j].name, name) == 0) {
                printf("%s -> seat %d\n", name, i * COLS + j + 1);
                found = 1;
            }
        }
    }
    if (!found) {
        printf("No reservation found for %s.\n", name);
    }
}

void showStatistics(void)
{
    int i, j, reserved = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            reserved += seats[i][j].reserved;
        }
    }
    printf("Reserved : %d\nAvailable: %d\nIncome   : %d KRW\n",
           reserved, TOTAL - reserved, reserved * PRICE);
}

int main(void)
{
    int choice;

    loadFromFile();
    do {
        printf("\n===== Bus Seat Reservation =====\n");
        printf("1.Seat map  2.Reserve  3.Cancel  4.Search  5.Statistics  0.Exit\n");
        choice = readInt("Select: ");
        switch (choice) {
            case 1: showSeats();        break;
            case 2: reserveSeat();      break;
            case 3: cancelSeat();       break;
            case 4: searchPassenger();  break;
            case 5: showStatistics();   break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
