# Bus Seat Reservation

## 1. Project Title and Purpose
A console program for bus seat reservations, modeled on real bus-booking apps:
**2 seats on the left, an aisle, and 1 seat on the right** (10 rows, 30 seats, numbered 1-30).
The first and last seat of every row are window seats. Reservations are saved to a file.

## 2. Project Type
- **Individual project** (Advanced level)
- Name: Abror Normamatov
- Student ID: 202605072

## 3. Main Features
| Menu | Feature | Description |
|------|---------|-------------|
| 1 | Seat map | Driver at the top; `[ 1]` available, `[XX]` reserved |
| 2 | Reserve | Choose a seat number (1-30) and enter the passenger name; shows if it is a window seat and the price (25000 KRW) |
| 3 | Cancel | Frees a reserved seat |
| 4 | Search | Finds the seat(s) booked under a passenger name |
| 5 | Statistics | Reserved seats, available seats, income |
| 0 | Exit | Reservations are saved automatically to `seats.txt` |

Error handling: letters instead of numbers, non-existing seat, seat already reserved, cancelling an empty seat.

## 4. C Programming Concepts Used
- Variables, data types, operators, `#define` constants
- `printf()`, `scanf()`
- `if/else`, `switch`
- `for`, `while`, `do-while`
- **Two-dimensional array** (`Seat seats[ROWS][COLS]`)
- **Strings and string functions** (`strcpy`, `strcmp`)
- **User-defined functions** (10 functions)
- **Structure** (`typedef struct Seat`)
- **Pointers:** `getSeat(int *row, int *col)` returns two values through pointers; `Seat *p = &seats[r][c]`
- **File I/O:** `fopen`, `fprintf`, `fscanf`, `fclose`

## 5. Function List
| Function | Purpose |
|----------|---------|
| `readInt()` | Reads an integer safely; asks again if the input is invalid |
| `getSeat(int *row, int *col)` | Converts a seat number (1-30) to row and column |
| `showMenu()` | Prints the main menu |
| `showSeats()` | Prints the seat map |
| `reserveSeat()` | Reserves a seat for a passenger |
| `cancelSeat()` | Cancels a reservation |
| `searchPassenger()` | Finds seats by passenger name |
| `showStats()` | Shows reserved/available seats and income |
| `saveToFile()` | Saves all reservations to `seats.txt` |
| `loadFromFile()` | Loads reservations from `seats.txt` at startup |

## 6. Project Structure
```
bus-seat-reservation/
├── src/
│   └── main.c
├── screenshots/
│   ├── screen1.png
│   └── screen2.png
├── seats.txt        (created automatically when the program runs)
└── README.md
```

## 7. How to Run
**Visual Studio (Windows):** create an Empty Project, add `src/main.c`, press Ctrl+F5.

**Mac / Linux:**
```bash
cd src
gcc -Wall -o bus main.c
./bus
```

## 8. Screenshots and Sample Output
![Seat map](screenshots/screen1.png)
![Reservation](screenshots/screen2.png)

Sample seat map:
```
        [ DRIVER ]
 [ 1] [ 2]   [ 3]
 [XX] [ 5]   [ 6]
 [ 7] [ 8]   [ 9]
 ...
```

## 9. Test Cases
| Input | Expected result |
|-------|-----------------|
| Seat: `abc` | "Invalid input", asks again |
| Seat: `0` or `31` | "Seat does not exist" |
| Reserve an already reserved seat | "Seat already reserved" |
| Cancel an empty seat | "Seat is not reserved" |
| Close and reopen the program | Reserved seats are still shown as reserved |

## 10. AI Usage
- **Claude** - assistance with program design, code generation, debugging, test input design. I compiled and tested the program myself and can explain how each function works.

## 11. Challenges and Solutions
- **Problem:** the user types a seat number, but the seats are stored in a 2D array.
  **Solution:** `getSeat()` converts the number to row and column: `(n-1)/COLS` and `(n-1)%COLS`, and returns both through pointers.
- **Problem:** typing letters instead of a number made the menu repeat forever.
  **Solution:** `readInt()` checks the result of `scanf`, clears the line and asks again.
- **Problem:** reservations were lost when the program closed.
  **Solution:** `saveToFile()` / `loadFromFile()` with `seats.txt`.

## 13. Reflections
Before this project I only used pointers in small exercises, so I didn't really get why they matter. Writing getSeat() to return both the row and the column made it click for me. The hardest part was input checking, because one letter typed instead of a number could break the whole menu until I fixed readInt(). Saving to seats.txt was also tricky at first, but it made the program feel like a real booking system. Next, I would like to add several buses and a higher price for window seats.

