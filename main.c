#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auth.h"
#include "train.h"
#include "booking.h"

static void show_main_menu(void) {
    puts("\n========== TRAIN TICKET BOOKING APP ==========");
    puts("1. Sign Up");
    puts("2. Sign In");
    puts("3. Exit");
    printf("Enter choice: ");
}

static void show_user_menu(void) {
    puts("\n=============== MENU 2 ===============");
    puts("R/r : Reserve ticket");
    puts("C/c : Cancel ticket");
    puts("B/b : Booking details");
    puts("A/a : Available trains");
    puts("Q/q : Quit");
    printf("Enter choice: ");
}

int main(void) {
    char choice[16], username[USERNAME_LEN];
    ensure_data_files();
    seed_trains_if_empty();

    for (;;) {
        show_main_menu();
        if (!fgets(choice, sizeof(choice), stdin)) break;
        if (choice[0] == '1') {
            signup_user();
        } else if (choice[0] == '2') {
            if (signin_user(username, sizeof(username))) {
                char action[16];
                do {
                    show_trains();
                    show_user_menu();
                    if (!fgets(action, sizeof(action), stdin)) return 0;
                    switch (action[0]) {
                        case 'R': case 'r': reserve_ticket(username); break;
                        case 'C': case 'c': cancel_ticket(username); break;
                        case 'B': case 'b': booking_details(username); break;
                        case 'A': case 'a': show_trains(); break;
                        case 'Q': case 'q': puts("Logged out."); break;
                        default: puts("Invalid option. Try again.");
                    }
                } while (action[0] != 'Q' && action[0] != 'q');
            }
        } else if (choice[0] == '3') {
            puts("Thank you for using Train Ticket Booking App.");
            break;
        } else {
            puts("Invalid choice.");
        }
    }
    return 0;
}
