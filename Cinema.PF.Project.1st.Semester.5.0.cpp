#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <fstream>
using namespace std;

// Function declarations
void mainMenu();
bool adminLogin();
void adminMenu(string[], int[], int[]);
void userMenu(string[], int[], int[]);
void updateTickets(string[], int[], int[]);
void updatePrice(string[], int[], int[]);
void bookTickets(string[], int[], int[]);
void showSeatingChart();
bool userLogin();
void userSignup();
void showMovies(string[], int[], int[]);

// Global seating chart (5x10 theater)
bool seatingChart[5][10] = { false };

int main()
{
    // Cinema data: Movies, Available Tickets, Ticket Prices
    int availableTickets[10] = { 100, 80, 120, 90, 70, 150, 60, 110, 85, 95 };
    int ticketPrice[10] = { 15, 12, 18, 14, 10, 20, 8, 16, 13, 11 };
    string movieList[10] = {
        "Inception", "Interstellar", "The Matrix", "Parasite", "The Dark Knight",
        "Ali", "Rowdy Rathore", "Avengers: Endgame", "Joker", "Ten IT"
    };

    int Choice;

    do
    {
        mainMenu();
        cin >> Choice;

        switch (Choice)
        {
        case 1: // Admin Login
            if (adminLogin())
                adminMenu(movieList, availableTickets, ticketPrice);
            else
                cout << "\nIncorrect Password! Returning to main menu...\n";
            break;

        case 2: // User Login
            if (userLogin()) {
                userMenu(movieList, availableTickets, ticketPrice);
            }
            break;

        case 3: // User Signup
            userSignup();
            break;

        case 4: // Exit
            cout << "\nThank you for visiting! Goodbye!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (Choice != 4);

    return 0;
}

// -----------------------------------------------------------
//                   MAIN MENU DISPLAY
// -----------------------------------------------------------
void mainMenu()
{
    system("cls");
    cout << "\n\t\t=====================================================\n";
    cout << "\t\t              CINEMA MANAGEMENT SYSTEM              \n";
    cout << "\t\t=====================================================\n\n";
    cout << "\t\t  1. Admin Login\n";
    cout << "\t\t  2. User Login\n";
    cout << "\t\t  3. User Signup\n";
    cout << "\t\t  4. Exit\n\n";
    cout << "\t\tEnter Choice: ";
}

// -----------------------------------------------------------
//                   ADMIN LOGIN
// -----------------------------------------------------------
bool adminLogin()
{
    string pass;
    cout << "\nEnter Admin Password: ";
    cin >> pass;
    return pass == "TezMarKhan";
}

// -----------------------------------------------------------
//                   USER LOGIN
// -----------------------------------------------------------
bool userLogin()
{
    string username, password, fileUser, filePass;
    bool found = false;

    cout << "\n==================== USER LOGIN ====================\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    ifstream file("users.txt");
    while (file >> fileUser >> filePass)
    {
        if (fileUser == username && filePass == password)
        {
            found = true;
            break;
        }
    }
    file.close();

    if (found)
    {
        cout << "\nLogin successful! Welcome " << username << "!\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return true;
    }
    else
    {
        cout << "\nInvalid username or password!\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return false;
    }
}

// -----------------------------------------------------------
//                   USER SIGNUP
// -----------------------------------------------------------
void userSignup()
{
    string username, password;

    cout << "\n==================== USER SIGNUP ====================\n";
    cout << "Choose Username: ";
    cin >> username;
    cout << "Choose Password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;
    file.close();

    cout << "\nAccount created successfully! You can now login.\n";
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// -----------------------------------------------------------
//                   USER MENU
// -----------------------------------------------------------
void userMenu(string movies[], int tickets[], int prices[])
{
    int choice = 0;

	while (choice < 4)
    {
        // Movies show immediately when user enters menu
        //showMovies(movies, tickets, prices);

        cout << "\n==================== USER MENU ====================\n";
        cout << "1. Book Tickets\n";
        cout << "2. View Seating Chart\n";
		cout << "3. Display Movies\n";
        cout << "4. Logout\n";
        cout << "===================================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bookTickets(movies, tickets, prices);
            break;
        case 2:
            showSeatingChart();
            break;
        case 3:
            showMovies(movies, tickets, prices);
            cout << "Press Enter to continue...";
      
            cin.get();
			break;
        case 4:
            cout << "\nLogging out...\n";
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
			mainMenu();
            break;
        default:
            cout << "Invalid choice!\n";
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }

    }
}

// -----------------------------------------------------------
//                   ADMIN MENU
// -----------------------------------------------------------
void adminMenu(string movies[], int tickets[], int prices[])
{
    int choice;

    do
    {
        
        cout << "\n==================== ADMIN PANEL ====================\n";
        cout << "1. Update Available Tickets\n";
        cout << "2. Update Ticket Prices\n";
        cout << "3. View All Movies\n";
        cout << "4. View Seating Chart\n";
        cout << "5. Return To Main Menu\n";
        cout << "======================================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            updateTickets(movies, tickets, prices);
            break;
        case 2:
            updatePrice(movies, tickets, prices);
            break;
        case 3:
            showMovies(movies, tickets, prices);
            break;
        case 4:
            showSeatingChart();
            break;
        case 5:
            break;
        }

    } while (choice != 5);
}

// -----------------------------------------------------------
//              SHOW MOVIES
// -----------------------------------------------------------
void showMovies(string movies[], int tickets[], int prices[])
{
    system("cls");
    cout << "\n============================================================================\n";
    cout << "                         NOW SHOWING - MOVIE LIST\n";
    cout << "============================================================================\n";
    cout << left << setw(5) << "ID"
        << setw(25) << "Movie Title"
        << setw(15) << "Ticket Price ($)"
        << setw(15) << "Available Seats" << endl;
    cout << "============================================================================\n";

    for (int i = 0; i < 10; i++)
    {
        cout << left << setw(5) << i + 1
            << setw(25) << movies[i]
            << setw(15) << prices[i]
            << setw(15) << tickets[i] << endl;
    }
    cout << "============================================================================\n";
}

// -----------------------------------------------------------
//                     SHOW SEATING CHART
// -----------------------------------------------------------
void showSeatingChart()
{
    cout << "\n==================== SCREEN ====================\n";
    cout << "\n       1   2   3   4   5   6   7   8   9   10\n";
    cout << "      -----------------------------------------\n";

    for (int row = 0; row < 5; row++)
    {
        cout << "Row " << char('A' + row) << " | ";
        for (int seat = 0; seat < 10; seat++)
        {
            if (seatingChart[row][seat])
                cout << "[X] ";
            else
                cout << "[ ] ";
        }
        cout << endl;
    }

    cout << "\nSelect Your Seat: [ ] = Available, [X] = Booked\n";
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// -----------------------------------------------------------
//                     UPDATE AVAILABLE TICKETS
// -----------------------------------------------------------
void updateTickets(string movies[], int tickets[], int prices[])
{
    int id, newTickets;

    showMovies(movies, tickets, prices);

    cout << "\nEnter Movie ID to update available tickets: ";
    cin >> id;
    cout << "Enter number of tickets to add: ";
    cin >> newTickets;

    tickets[id - 1] += newTickets;

    cout << "\nTickets updated successfully! New total: " << tickets[id - 1] << "\n";
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// -----------------------------------------------------------
//                     UPDATE TICKET PRICE
// -----------------------------------------------------------
void updatePrice(string movies[], int tickets[], int prices[])
{
    int id, newPrice;

    showMovies(movies, tickets, prices);

    cout << "\nEnter Movie ID to update price: ";
    cin >> id;
    cout << "Enter new ticket price ($): ";
    cin >> newPrice;

    prices[id - 1] = newPrice;

    cout << "\nPrice updated successfully!\n";
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// -----------------------------------------------------------
//                     BOOK TICKETS
// -----------------------------------------------------------
void bookTickets(string movies[], int tickets[], int prices[])
{
    int movieId, numTickets;
    char seatChoice, more;
    double total = 0;
    bool selectSeats = false;

    // Booking storage
    string bookedMovies[20];
    int bookedTickets[20];
    int bookedPrices[20];
    int bookedSeatsRow[50];
    int bookedSeatsCol[50];
    int movieCount = 0;
    int seatCount = 0;

    do {
        system("cls");
        showMovies(movies, tickets, prices);

        cout << "\nEnter Movie ID to book: ";
        cin >> movieId;

        if (movieId < 1 || movieId > 10)
        {
            cout << "Invalid movie ID!\n";
            continue;
        }

        cout << "How many tickets for '" << movies[movieId - 1] << "'? ";
        cin >> numTickets;

        if (numTickets <= tickets[movieId - 1])
        {
            total += numTickets * prices[movieId - 1];
            tickets[movieId - 1] -= numTickets;

            bookedMovies[movieCount] = movies[movieId - 1];
            bookedTickets[movieCount] = numTickets;
            bookedPrices[movieCount] = prices[movieId - 1];
            movieCount++;

            cout << "\nWould you like to select specific seats? (y/n): ";
            cin >> seatChoice;

            if (tolower(seatChoice) == 'y')
            {
                showSeatingChart();
                selectSeats = true;

                for (int i = 0; i < numTickets; i++)
                {
                    char row;
                    int seat, rowIndex;
                    bool validSeat = false;

                    while (!validSeat)
                    {
                        cout << "\nEnter seat " << i + 1 << " (e.g., A5): ";
                        cin >> row >> seat;

                        rowIndex = toupper(row) - 'A';
                        seat--;

                        if (rowIndex >= 0 && rowIndex < 5 && seat >= 0 && seat < 10)
                        {
                            if (!seatingChart[rowIndex][seat])
                            {
                                seatingChart[rowIndex][seat] = true;
                                bookedSeatsRow[seatCount] = rowIndex;
                                bookedSeatsCol[seatCount] = seat;
                                seatCount++;
                                validSeat = true;
                                cout << "Seat " << row << (seat + 1) << " booked successfully!\n";
                            }
                            else
                            {
                                cout << "Seat already booked! Please choose another.\n";
                            }
                        }
                        else
                        {
                            cout << "Invalid seat! Please enter between A1-E10.\n";
                        }
                    }
                }
            }

            cout << "\nAdded to booking. Current Total: $" << total << endl;
        }
        else
        {
            cout << "Not enough available tickets!\n";
        }

        cout << "\nBook tickets for another movie? (y/n): ";
        cin >> more;

    } while (tolower(more) == 'y');

    // Receipt
    system("cls");
    cout << "\n\n======================= TICKET RECEIPT =======================\n";
    cout << left << setw(25) << "Movie"
        << setw(10) << "Tickets"
        << setw(10) << "Price"
        << setw(10) << "Total" << endl;
    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < movieCount; i++)
    {
        cout << left << setw(25) << bookedMovies[i]
            << setw(10) << bookedTickets[i]
            << setw(10) << bookedPrices[i]
            << setw(10) << bookedTickets[i] * bookedPrices[i] << endl;
    }

    cout << "--------------------------------------------------------------\n";
    cout << "Grand Total: $" << total << endl;

    if (selectSeats)
    {
        cout << "\nYour Seats: ";
        for (int i = 0; i < seatCount; i++)
        {
            char row = 'A' + bookedSeatsRow[i];
            int seat = bookedSeatsCol[i] + 1;
            cout << row << seat;
            if (i < seatCount - 1) cout << ", ";
        }
    }

    cout << "\n\nEnjoy the movie!\n";
    cout << "==============================================================\n\n";
    cout << "Press Enter to return to menu...";
    cin.ignore();
    cin.get();
}