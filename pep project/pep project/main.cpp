#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <vector>
#include <iomanip>
using namespace std;

// ===================== DATA STRUCTURES =====================

struct Ticket {
    int pnr;
    string passengerName;
    int age;
    string trainName;
    string date;
    string status; // CONFIRMED / WAITLISTED
    int seatNumber;
};

struct Train {
    int trainNumber;
    string trainName;
    string source;
    string destination;
    int totalSeats;
    int availableSeats;
};

// ===================== GLOBAL DATA =====================

vector<Train> trains = {
    {12301, "Rajdhani Express",  "New Delhi",  "Mumbai Central", 100, 100},
    {12951, "Mumbai Rajdhani",   "Mumbai Central", "New Delhi",  80,  80},
    {12909, "Shatabdi Express",  "New Delhi",  "Chennai Central",120, 120},
    {12217, "Duronto Express",   "New Delhi",  "Bangalore City", 90,  90},
    {19019, "Mumbai Express",    "New Delhi",  "Mumbai Central", 150, 150},
};

unordered_map<int, Ticket> pnrMap;   // O(1) PNR lookup — HashMap
queue<Ticket>              waitList; // FIFO waiting list — Queue
stack<Ticket>              cancelledTickets; // LIFO cancel history — Stack
int pnrCounter = 1000;

// ===================== UTILITIES =====================

void printLine(char c = '-', int n = 50) {
    cout << string(n, c) << endl;
}

void printHeader(const string& title) {
    printLine('=');
    cout << "  " << title << endl;
    printLine('=');
}

Train* findTrain(int trainNumber) {
    for (auto& t : trains)
        if (t.trainNumber == trainNumber) return &t;
    return nullptr;
}

// ===================== DISPLAY TRAINS =====================

void displayTrains() {
    printHeader("Available Trains");
    cout << left
         << setw(10) << "Train No"
         << setw(22) << "Train Name"
         << setw(18) << "From"
         << setw(18) << "To"
         << setw(8)  << "Seats"
         << endl;
    printLine();
    for (const auto& t : trains) {
        cout << left
             << setw(10) << t.trainNumber
             << setw(22) << t.trainName
             << setw(18) << t.source
             << setw(18) << t.destination
             << setw(8)  << t.availableSeats
             << endl;
    }
    printLine();
}

// ===================== BOOK TICKET =====================

void bookTicket() {
    printHeader("Book a Ticket");

    int trainNumber;
    cout << "Enter Train Number: ";
    cin  >> trainNumber;

    Train* train = findTrain(trainNumber);
    if (!train) {
        cout << "[ERROR] Train not found!\n";
        return;
    }

    string name, date;
    int age;
    cout << "Enter Passenger Name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Age           : "; cin >> age;
    cout << "Enter Journey Date  : "; cin.ignore(); getline(cin, date);

    int pnr = ++pnrCounter;
    Ticket ticket;
    ticket.pnr           = pnr;
    ticket.passengerName = name;
    ticket.age           = age;
    ticket.trainName     = train->trainName;
    ticket.date          = date;

    if (train->availableSeats > 0) {
        // Confirmed booking
        train->availableSeats--;
        ticket.seatNumber = train->totalSeats - train->availableSeats;
        ticket.status     = "CONFIRMED";
        pnrMap[pnr]       = ticket;  // Store in HashMap — O(1)

        printLine('*');
        cout << "  Booking Successful!\n";
        printLine('*');
        cout << "  PNR Number   : " << pnr            << endl;
        cout << "  Passenger    : " << name            << endl;
        cout << "  Train        : " << train->trainName<< endl;
        cout << "  Date         : " << date            << endl;
        cout << "  Seat Number  : " << ticket.seatNumber << endl;
        cout << "  Status       : CONFIRMED\n";
        printLine('*');
    } else {
        // Add to waiting list — Queue (FIFO)
        ticket.seatNumber = -1;
        ticket.status     = "WAITLISTED";
        waitList.push(ticket);     // Enqueue
        pnrMap[pnr] = ticket;

        cout << "\n[INFO] No seats available. Added to Waiting List.\n";
        cout << "  PNR    : " << pnr  << endl;
        cout << "  Status : WAITLISTED\n";
    }
}

// ===================== CANCEL TICKET =====================

void cancelTicket() {
    printHeader("Cancel a Ticket");

    int pnr;
    cout << "Enter PNR Number: ";
    cin  >> pnr;

    auto it = pnrMap.find(pnr);   // O(1) HashMap lookup
    if (it == pnrMap.end()) {
        cout << "[ERROR] PNR not found!\n";
        return;
    }

    Ticket cancelled = it->second;
    pnrMap.erase(it);

    cancelledTickets.push(cancelled);  // Push to Stack (LIFO)

    // If confirmed, free the seat and check waiting list
    if (cancelled.status == "CONFIRMED") {
        Train* train = nullptr;
        for (auto& t : trains)
            if (t.trainName == cancelled.trainName) { train = &t; break; }

        if (train) {
            train->availableSeats++;

            // Promote from waiting list — Queue dequeue (FIFO)
            if (!waitList.empty()) {
                Ticket promoted = waitList.front();
                waitList.pop();

                promoted.seatNumber = train->totalSeats - train->availableSeats + 1;
                promoted.status     = "CONFIRMED";
                train->availableSeats--;
                pnrMap[promoted.pnr] = promoted;

                cout << "\n[INFO] Seat allocated from Waiting List:\n";
                cout << "  PNR       : " << promoted.pnr           << endl;
                cout << "  Passenger : " << promoted.passengerName  << endl;
                cout << "  Seat      : " << promoted.seatNumber     << endl;
                cout << "  Status    : CONFIRMED\n";
            }
        }
    }

    cout << "\n[SUCCESS] Ticket Cancelled!\n";
    cout << "  PNR       : " << cancelled.pnr           << endl;
    cout << "  Passenger : " << cancelled.passengerName  << endl;
    cout << "  Train     : " << cancelled.trainName      << endl;
    cout << "  Refund    : Processed\n";
}

// ===================== CHECK PNR =====================

void checkPNR() {
    printHeader("Check PNR Status");

    int pnr;
    cout << "Enter PNR Number: ";
    cin  >> pnr;

    auto it = pnrMap.find(pnr);   // O(1) HashMap lookup
    if (it == pnrMap.end()) {
        cout << "[ERROR] PNR not found!\n";
        return;
    }

    const Ticket& t = it->second;
    printLine();
    cout << "  PNR Number  : " << t.pnr           << endl;
    cout << "  Passenger   : " << t.passengerName  << endl;
    cout << "  Age         : " << t.age            << endl;
    cout << "  Train       : " << t.trainName      << endl;
    cout << "  Date        : " << t.date           << endl;
    cout << "  Seat Number : " << (t.seatNumber > 0 ? to_string(t.seatNumber) : "N/A") << endl;
    cout << "  Status      : " << t.status         << endl;
    printLine();
}

// ===================== WAITING LIST =====================

void viewWaitingList() {
    printHeader("Waiting List (Queue — FIFO)");

    if (waitList.empty()) {
        cout << "  Waiting list is empty.\n";
        return;
    }

    // Copy queue to display without destroying it
    queue<Ticket> temp = waitList;
    int position = 1;
    while (!temp.empty()) {
        const Ticket& t = temp.front();
        cout << "  [" << position++ << "] PNR: " << t.pnr
             << "  Name: " << t.passengerName
             << "  Train: " << t.trainName << endl;
        temp.pop();
    }
    printLine();
}

// ===================== CANCELLATION HISTORY =====================

void viewCancelHistory() {
    printHeader("Cancellation History (Stack — LIFO)");

    if (cancelledTickets.empty()) {
        cout << "  No cancellations yet.\n";
        return;
    }

    stack<Ticket> temp = cancelledTickets;
    int count = 1;
    while (!temp.empty()) {
        const Ticket& t = temp.top();
        cout << "  [" << count++ << "] PNR: " << t.pnr
             << "  Name: " << t.passengerName
             << "  Train: " << t.trainName
             << "  Was: " << t.status << endl;
        temp.pop();
    }
    printLine();
}

// ===================== MAIN MENU =====================

int main() {
    cout << "\n";
    printHeader("Smart Railway Reservation System");
    cout << "  John Victor Chavala | Poorna Sai Mukka\n";
    cout << "  Sai Pathirana | Kishore Buttu\n";
    cout << "  PEP Project — Lovely Professional University\n";
    printLine('=');

    int choice;
    do {
        cout << "\n";
        printLine();
        cout << "  MAIN MENU\n";
        printLine();
        cout << "  1. Display Trains\n";
        cout << "  2. Book Ticket\n";
        cout << "  3. Cancel Ticket\n";
        cout << "  4. Check PNR Status\n";
        cout << "  5. View Waiting List\n";
        cout << "  6. View Cancellation History\n";
        cout << "  0. Exit\n";
        printLine();
        cout << "  Enter choice: ";
        cin  >> choice;

        switch (choice) {
            case 1: displayTrains();     break;
            case 2: bookTicket();        break;
            case 3: cancelTicket();      break;
            case 4: checkPNR();          break;
            case 5: viewWaitingList();   break;
            case 6: viewCancelHistory(); break;
            case 0: cout << "\n  Thank you! Goodbye.\n\n"; break;
            default: cout << "  [ERROR] Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}