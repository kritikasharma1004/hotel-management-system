    #include <iostream>
    #include <vector>
    #include <string>
    #include <ctime>

    using namespace std;

    // Base class for Person
    class Person {
    protected:
        string name;
        string contact;

    public:
        Person(string n, string c) : name(n), contact(c) {}
        virtual void display() const {
            cout << "Name: " << name << ", Contact: " << contact << endl;
        }
    };

    // Guest class inheriting from Person
    class Guest : public Person {
    private:
        int guestID;

    public:
        static int nextID;
        Guest(string n, string c) : Person(n, c), guestID(nextID++) {}
        int getID() const { return guestID; }
        void display() const override {
            cout << "Guest ID: " << guestID << ", ";
            Person::display();
        }
    };

    int Guest::nextID = 1;

    // Room class
    class Room {
    private:
        int roomNumber;
        string type;
        bool isOccupied;
        double pricePerNight;

    public:
        Room(int num, string t, double price) : roomNumber(num), type(t), isOccupied(false), pricePerNight(price) {}
        int getRoomNumber() const { return roomNumber; }
        string getType() const { return type; }
        bool getOccupied() const { return isOccupied; }
        double getPrice() const { return pricePerNight; }
        void setOccupied(bool status) { isOccupied = status; }
        void display() const {
            cout << "Room " << roomNumber << " (" << type << ") - $" << pricePerNight << "/night - " 
                << (isOccupied ? "Occupied" : "Available") << endl;
        }
    };

    // Reservation class
    class Reservation {
    private:
        int reservationID;
        Guest* guest;
        Room* room;
        string checkInDate;
        string checkOutDate;
        double totalCost;

    public:
        static int nextResID;
        Reservation(Guest* g, Room* r, string in, string out) : guest(g), room(r), checkInDate(in), checkOutDate(out), reservationID(nextResID++) {
            // Simple cost calculation (assuming 1 night for demo)
            totalCost = room->getPrice();
        }
        int getID() const { return reservationID; }
        void display() const {
            cout << "Reservation ID: " << reservationID << endl;
            guest->display();
            room->display();
            cout << "Check-in: " << checkInDate << ", Check-out: " << checkOutDate << ", Total: $" << totalCost << endl;
        }
        Room* getRoom() const { return room; }
        Guest* getGuest() const { return guest; }
    };

    int Reservation::nextResID = 1;

    // Hotel class
    class Hotel {
    private:
        string name;
        vector<Room*> rooms;
        vector<Guest*> guests;
        vector<Reservation*> reservations;

    public:
        Hotel(string n) : name(n) {}
        void addRoom(int num, string type, double price) {
            rooms.push_back(new Room(num, type, price));
        }
        void addGuest(string name, string contact) {
            guests.push_back(new Guest(name, contact));
        }
        void makeReservation(int guestID, int roomNum, string in, string out) {
            Guest* g = nullptr;
            Room* r = nullptr;
            for (auto guest : guests) {
                if (guest->getID() == guestID) {
                    g = guest;
                    break;
                }
            }
            for (auto room : rooms) {
                if (room->getRoomNumber() == roomNum && !room->getOccupied()) {
                    r = room;
                    break;
                }
            }
            if (g && r) {
                reservations.push_back(new Reservation(g, r, in, out));
                r->setOccupied(true);
                cout << "Reservation made successfully!" << endl;
            } else {
                cout << "Error: Guest or room not found, or room occupied." << endl;
            }
        }
        void checkOut(int resID) {
            for (auto it = reservations.begin(); it != reservations.end(); ++it) {
                if ((*it)->getID() == resID) {
                    (*it)->getRoom()->setOccupied(false);
                    delete *it;
                    reservations.erase(it);
                    cout << "Checked out successfully!" << endl;
                    return;
                }
            }
            cout << "Reservation not found." << endl;
        }
        void displayRooms() const {
            cout << "Rooms in " << name << ":" << endl;
            for (auto room : rooms) {
                room->display();
            }
        }
        void displayReservations() const {
            cout << "Current Reservations:" << endl;
            for (auto res : reservations) {
                res->display();
                cout << endl;
            }
        }
        ~Hotel() {
            for (auto r : rooms) delete r;
            for (auto g : guests) delete g;
            for (auto res : reservations) delete res;
        }
    };

    // Main function with menu
    int main() {
        Hotel hotel("Grand Hotel");
        // Add some sample rooms
        hotel.addRoom(101, "Single", 100.0);
        hotel.addRoom(102, "Double", 150.0);
        hotel.addRoom(201, "Suite", 250.0);

        int choice;
        do {
            cout << "\nHotel Management System" << endl;
            cout << "1. Add Guest" << endl;
            cout << "2. View Rooms" << endl;
            cout << "3. Make Reservation" << endl;
            cout << "4. View Reservations" << endl;
            cout << "5. Check Out" << endl;
            cout << "6. Exit" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string name, contact;
                    cout << "Enter guest name: ";
                    cin.ignore();
                    getline(cin, name);
                    cout << "Enter contact: ";
                    getline(cin, contact);
                    hotel.addGuest(name, contact);
                    cout << "Guest added!" << endl;
                    break;
                }
                case 2:
                    hotel.displayRooms();
                    break;
                case 3: {
                    int guestID, roomNum;
                    string in, out;
                    cout << "Enter guest ID: ";
                    cin >> guestID;
                    cout << "Enter room number: ";
                    cin >> roomNum;
                    cout << "Enter check-in date (e.g., 2023-10-01): ";
                    cin >> in;
                    cout << "Enter check-out date: ";
                    cin >> out;
                    hotel.makeReservation(guestID, roomNum, in, out);
                    break;
                }
                case 4:
                    hotel.displayReservations();
                    break;
                case 5: {
                    int resID;
                    cout << "Enter reservation ID to check out: ";
                    cin >> resID;
                    hotel.checkOut(resID);
                    break;
                }
                case 6:
                    cout << "Exiting..." << endl;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 6);

        return 0;
    }