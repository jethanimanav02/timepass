#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS 10
#define MAX_STACK_SIZE 50

typedef struct {
    char name[50];
    char time[10];
    int seats[MAX_SEATS];
} Movie;

typedef struct {
    char customerName[50];
    int movieIndex;
    int seatNumber;
} Booking;

// Stack for cancellation (LIFO)
typedef struct {
    Booking cancellations[MAX_STACK_SIZE];
    int top;
} CancellationStack;

void initStack(CancellationStack *s) {
    s->top = -1;
}

int isStackEmpty(CancellationStack *s) {
    return s->top == -1;
}

int isStackFull(CancellationStack *s) {
    return s->top == MAX_STACK_SIZE - 1;
}

void push(CancellationStack *s, Booking booking) {
    if (isStackFull(s)) {
        printf("Cancellation stack is full.\n");
        return;
    }
    s->cancellations[++s->top] = booking;
}

Booking pop(CancellationStack *s) {
    Booking booking;
    if (isStackEmpty(s)) {
        printf("Stack is empty.\n");
        strcpy(booking.customerName, "");
        return booking;
    }
    return s->cancellations[s->top--];
}

void displayMovies(Movie movies[], int count) {
    printf("\n🎬 Available Movies:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, movies[i].name, movies[i].time);
    }
}

void displaySeats(Movie movie) {
    printf("\n💺 Seat Status:\n");
    for (int i = 0; i < MAX_SEATS; i++) {
        printf("Seat %d: %s\n", i + 1, movie.seats[i] ? "❌ Booked" : "✅ Available");
    }
}

void bookSeat(Movie *movie) {
    int seatNumber;
    char customerName[50];

    displaySeats(*movie);

    printf("\nEnter seat number to book (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);

    if (seatNumber < 1 || seatNumber > MAX_SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    if (movie->seats[seatNumber - 1]) {
        printf("Sorry, that seat is already booked.\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", customerName);

    movie->seats[seatNumber - 1] = 1;
    printf("✅ %s booked Seat %d successfully!\n", customerName, seatNumber);
}

void cancelBooking(Movie movies[], CancellationStack *s) {
    int movieChoice, seatNumber;
    char customerName[50];

    displayMovies(movies, 2);
    printf("Select a movie (1 or 2): ");
    scanf("%d", &movieChoice);

    if (movieChoice < 1 || movieChoice > 2) {
        printf("Invalid movie selection.\n");
        return;
    }

    displaySeats(movies[movieChoice - 1]);
    printf("\nEnter seat number to cancel (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);

    if (seatNumber < 1 || seatNumber > MAX_SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", customerName);

    int movieIndex = movieChoice - 1;

    if (!movies[movieIndex].seats[seatNumber - 1]) {
        printf("This seat is not booked.\n");
        return;
    }

    // Create cancellation record and push to stack
    Booking cancellation;
    strcpy(cancellation.customerName, customerName);
    cancellation.movieIndex = movieIndex;
    cancellation.seatNumber = seatNumber;

    push(s, cancellation);
    movies[movieIndex].seats[seatNumber - 1] = 0;
    printf("✅ %s cancelled Seat %d for %s successfully!\n",
           customerName, seatNumber, movies[movieIndex].name);
}

void showCancellationHistory(CancellationStack *s, Movie movies[]) {
    if (isStackEmpty(s)) {
        printf("No cancellation history.\n");
        return;
    }

    printf("\n📜 Cancellation History (Most Recent First):\n");

    // Display without popping - using stack's LIFO property
    for (int i = s->top; i >= 0; i--) {
        Booking cancel = s->cancellations[i];
        printf("- %s cancelled Seat %d for %s\n",
               cancel.customerName, cancel.seatNumber,
               movies[cancel.movieIndex].name);
    }
}

void undoLastCancellation(Movie movies[], CancellationStack *s) {
    if (isStackEmpty(s)) {
        printf("No cancellations to undo.\n");
        return;
    }

    Booking lastCancellation = pop(s);

    if (movies[lastCancellation.movieIndex].seats[lastCancellation.seatNumber - 1]) {
        printf("Seat is already booked. Cannot undo this cancellation.\n");
        return;
    }

    movies[lastCancellation.movieIndex].seats[lastCancellation.seatNumber - 1] = 1;
    printf("✅ Undid cancellation: %s's booking for Seat %d on %s restored.\n",
           lastCancellation.customerName, lastCancellation.seatNumber,
           movies[lastCancellation.movieIndex].name);
}

int main() {
    Movie movies[2] = {
        {"The Godfather", "6:00PM", {0}},
        {"Whiplash", "9:00PM", {0}}
    };

    CancellationStack cancellationStack;
    initStack(&cancellationStack);

    int choice, movieChoice;

    do {
        printf("\n🎭 Welcome to Cinema Booking System 🎭\n");
        printf("1. View Movies\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Booking\n");
        printf("4. View Cancellation History\n");
        printf("5. Undo Last Cancellation\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMovies(movies, 2);
                break;

            case 2:
                displayMovies(movies, 2);
                printf("Select a movie (1 or 2): ");
                scanf("%d", &movieChoice);
                if (movieChoice < 1 || movieChoice > 2) {
                    printf("Invalid movie selection.\n");
                } else {
                    bookSeat(&movies[movieChoice - 1]);
                }
                break;

            case 3:
                cancelBooking(movies, &cancellationStack);
                break;

            case 4:
                showCancellationHistory(&cancellationStack, movies);
                break;

            case 5:
                undoLastCancellation(movies, &cancellationStack);
                break;

            case 6:
                printf("Thank you for using the Cinema Booking System!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 6);

    return 0;
}