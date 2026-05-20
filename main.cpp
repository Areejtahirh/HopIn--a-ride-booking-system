#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Convert string to lowercase for case-insensitive comparison
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Base User class
class User {
protected:
    string name;
    string phone;
public:
    User(string name, string phone) : name(name), phone(phone) {}
    virtual void displayInfo() const = 0;
    string getName() const { return name; }
};

// Rider class
class Rider : public User {
public:
    Rider(string name, string phone) : User(name, phone) {}
    void displayInfo() const override {
        cout << "Rider: " << name << ", Phone: " << phone << endl;
    }
};

// Driver class
class Driver : public User {
    string carModel;
public:
    Driver(string name, string phone, string carModel)
        : User(name, phone), carModel(carModel) {}
    void displayInfo() const override {
        cout << "Driver: " << name << ", Phone: " << phone
             << ", Car: " << carModel << endl;
    }
    string getCarModel() const { return carModel; }
};

// Trip class
class Trip {
    Rider* rider;
    Driver* driver;
    string source;
    string destination;
    float distance;
    float fare;

public:
    Trip(Rider* rider, Driver* driver, string source, string destination, float distance)
        : rider(rider), driver(driver), source(source), destination(destination), distance(distance) {
        fare = distance * 150; // fare in PKR
    }

    void startTrip() {
        cout << "\nTrip started!\n";
        cout << "From: " << source << " | To: " << destination << "\n";
        cout << "Distance: " << distance << " km\n";
        cout << "Rider: " << rider->getName()
             << " | Driver: " << driver->getName()
             << " (" << driver->getCarModel() << ")\n";
        cout << "Fare: PKR " << fare << "\n\n";
    }
};

// UberSystem class
class UberSystem {
    vector<Rider*> riders;
    vector<Driver*> drivers;

public:
    UberSystem() {
        // Pre-loaded drivers
        drivers.push_back(new Driver("Gujjar", "189-101", "Mercedez W210"));
        drivers.push_back(new Driver("Cheema", "672-762", "RR"));
        drivers.push_back(new Driver("Jutt", "343-783", "Limosuine"));
    }

    void addRider() {
        string name, phone;
        cout << "Enter rider name: ";
        cin >> ws;
        getline(cin, name);
        cout << "Enter phone: ";
        getline(cin, phone);
        riders.push_back(new Rider(name, phone));
        cout << "Rider added.\n";
    }

    void listUsers() {
        cout << "\n--- Riders ---\n";
        for (auto r : riders) r->displayInfo();

        cout << "\n--- Available Drivers ---\n";
        for (auto d : drivers) d->displayInfo();
        cout << endl;
    }

    void showAllUsers() {
        cout << "\n--- All Users ---\n";
        vector<User*> allUsers;
        for (auto r : riders) allUsers.push_back(r);
        for (auto d : drivers) allUsers.push_back(d);
        for (auto u : allUsers) u->displayInfo();
    }

    void bookTrip() {
        if (riders.empty()) {
            cout << "No riders found. Please add a rider first.\n";
            return;
        }

        string riderName, source, destination, driverName;
        float distance;

        cout << "Enter rider name: ";
        cin >> ws;
        getline(cin, riderName);
        riderName = toLowerCase(riderName);

        Rider* selectedRider = nullptr;
        for (auto r : riders) {
            if (toLowerCase(r->getName()) == riderName) {
                selectedRider = r;
                break;
            }
        }

        if (!selectedRider) {
            cout << "Rider not found.\n";
            return;
        }

        if (drivers.empty()) {
            cout << "No drivers available.\n";
            return;
        }

        cout << "\nAvailable drivers:\n";
        for (auto d : drivers) d->displayInfo();

        cout << "Enter driver name to book: ";
        getline(cin, driverName);
        driverName = toLowerCase(driverName);

        Driver* selectedDriver = nullptr;
        for (auto d : drivers) {
            if (toLowerCase(d->getName()) == driverName) {
                selectedDriver = d;
                break;
            }
        }

        if (!selectedDriver) {
            cout << "Driver not found.\n";
            return;
        }

        cout << "Enter pickup location: ";
        getline(cin, source);
        cout << "Enter dropoff location: ";
        getline(cin, destination);
        cout << "Enter distance between locations (in km): ";
        cin >> distance;

        Trip trip(selectedRider, selectedDriver, source, destination, distance);
        trip.startTrip();
    }

    ~UberSystem() {
        for (auto r : riders) delete r;
        for (auto d : drivers) delete d;
    }
};

// Main function with menu
int main() {
    UberSystem uber;
    int choice;

    while (true) {
        cout << "\n====== HOPIN App ======\n";
        cout << "1. Add Rider\n";
        cout << "2. List Users\n";
        cout << "3. Book Trip\n";
        cout << "4. Show All Users\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
        case 1:
            uber.addRider();
            break;
        case 2:
            uber.listUsers();
            break;
        case 3:
            uber.bookTrip();
            break;
        case 4:
            uber.showAllUsers();
            break;
        case 5:
            cout << "Exiting HOPIN. Goodbye!\n";
            return 0;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}
