TRAIN TICKET BOOKING APP (C LANGUAGE)
=====================================

FEATURES
--------
1. Sign-up and sign-in.
2. Password validation: at least 8 characters with uppercase, lowercase,
   numeric and special character.
3. Username uniqueness.
4. Three sign-in attempts.
5. Display available trains.
6. Reserve seats and assign seat numbers.
7. Cancel a ticket and update the passenger data file.
8. Display booking details by train, date and seat.
9. Data is stored in text files and remains after restarting the app.
10. Uses structures, pointers, dynamic memory allocation (see extension note),
    and separate source/header files.

FOLDER
------
Keep the data/ folder in the same directory as the executable.
The program creates the data files automatically. Three sample trains
are inserted the first time the app runs.

COMPILE (Linux / WSL / macOS with GCC and make)
-----------------------------------------------
make

RUN
---
./myirctc

CLEAN
-----
make clean

DATE RULE
---------
Bookings are accepted for today and the next three calendar days.

DEMO NOTES
----------
- Usernames and passwords are stored as plain text for this educational
  mini-project. Do not use real passwords.
- Login failure displays the requested 5-minute waiting message, but this
  sample does not enforce a real five-minute lockout.
- The sample train list is stored in data/trains_info.txt. Edit that file
  to add or modify sample train records, using:
  train_number|train_name|source|destination|total_seats
- Passenger names should be entered without spaces; use underscores instead.
- The supplied specification mentions an admin/special user ID for adding
  trains. This starter implementation seeds sample trains and does not yet
  implement an interactive admin train-management screen.
- The linked-list data structure and dynamic allocation are listed in the
  assignment requirements; this starter version uses file-backed records
  directly for booking operations. Add a linked-list load/save layer if
  your evaluator requires SLL to be used in every booking operation.

IMPORTANT
---------
Keep the data/ folder alongside myirctc. Do not delete the text files if
you want old login and booking records to remain available.
