//PARKING MANANGEMENT SYSTEM
#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <string>
using namespace std;

class Slot
{
private:
    int slotId;
    string vehicleType;
    bool occupied;

public:
    static int freeSlots;

    Slot(int id = 0, string type = "Car")
    {
        slotId = id;
        vehicleType = type;
        occupied = false;
    }

    bool isAvailable() const
    {
        return !occupied;
    }

    string getVehicleType() const
    {
        return vehicleType;
    }

    int getSlotId() const
    {
        return slotId;
    }

    void occupy()
    {
        if (!occupied)
        {
            occupied = true;
            freeSlots--;
        }
    }

    void release()
    {
        if (occupied)
        {
            occupied = false;
            freeSlots++;
        }
    }

    void display() const
    {
        cout << "Slot ID: " << slotId
             << " | Type: " << vehicleType
             << " | Status: "
             << (occupied ? "Occupied" : "Free") << endl;
    }

    static int getFreeSlots()
    {
        return freeSlots;
    }
};

int Slot::freeSlots = 0;

class Ticket
{
private:
    int ticketId;
    string vehicleNo;
    int slotId;
    time_t entryTime;

    const double hourlyRate;

public:
    Ticket(int id, string vNo, int sId)
        : ticketId(id), vehicleNo(vNo), slotId(sId),
          hourlyRate(30.0)
    {
        entryTime = time(0);
    }

    double calculateFee() const
    {
        time_t exitTime = time(0);

        double hours =
            difftime(exitTime, entryTime) / 3600.0;

        if (hours < 1)
            hours = 1;

        double fee = hours * hourlyRate;

        // Minimum charge rule
        if (fee < 50)
            fee = 50;

        return fee;
    }

    int getTicketId() const
    {
        return ticketId;
    }

    int getSlotId() const
    {
        return slotId;
    }

    void displayTicket() const
    {
        cout << "\n----- TICKET -----\n";
        cout << "Ticket ID : " << ticketId << endl;
        cout << "Vehicle No: " << vehicleNo << endl;
        cout << "Slot ID   : " << slotId << endl;
        cout << "Hourly Rate: Rs." << hourlyRate << endl;
        cout << "------------------\n";
    }
};

class ParkingLot
{
private:
    static const int TOTAL_SLOTS = 10;

    Slot slots[TOTAL_SLOTS];
    Ticket *activeTickets[TOTAL_SLOTS];

    int nextTicketId;
    double dailyCollection;

public:
    ParkingLot()
    {
        nextTicketId = 1001;
        dailyCollection = 0;

        Slot::freeSlots = TOTAL_SLOTS;

        for (int i = 0; i < TOTAL_SLOTS; i++)
        {
            slots[i] = Slot(i + 1, "Car");
            activeTickets[i] = NULL;
        }
    }

    ~ParkingLot()
    {
        saveCollection();

        for (int i = 0; i < TOTAL_SLOTS; i++)
        {
            if (activeTickets[i] != NULL)
                delete activeTickets[i];
        }

        cout << "\nParking System Shut Down.\n";
    }

    static double occupancyPercentage()
    {
        return ((10 - Slot::getFreeSlots()) * 100.0) / 10;
    }

    void vehicleEntry()
    {
        string vehicleNo;

        cout << "\nEnter Vehicle Number: ";
        cin >> vehicleNo;

        for (int i = 0; i < TOTAL_SLOTS; i++)
        {
            if (slots[i].isAvailable())
            {
                slots[i].occupy();

                activeTickets[i] =
                    new Ticket(nextTicketId++,
                               vehicleNo,
                               slots[i].getSlotId());

                cout << "\nNearest Free Slot Allocated: "
                     << slots[i].getSlotId() << endl;

                activeTickets[i]->displayTicket();

                return;
            }
        }

        cout << "\nParking Full!\n";
    }

    void vehicleExit()
    {
        int ticketId;

        cout << "\nEnter Ticket ID: ";
        cin >> ticketId;

        for (int i = 0; i < TOTAL_SLOTS; i++)
        {
            if (activeTickets[i] != NULL &&
                activeTickets[i]->getTicketId() == ticketId)
            {
                double fee =
                    activeTickets[i]->calculateFee();

                cout << "\nParking Fee: Rs."
                     << fixed << setprecision(2)
                     << fee << endl;

                dailyCollection += fee;

                slots[i].release();

                delete activeTickets[i];
                activeTickets[i] = NULL;

                cout << "Slot Released Successfully.\n";

                return;
            }
        }

        cout << "\nInvalid Ticket ID!\n";
    }

    void displayStatus() const
    {
        cout << "\n===== OCCUPANCY REPORT =====\n";
        cout << "Free Slots : "
             << Slot::getFreeSlots() << endl;

        cout << "Occupancy  : "
             << ((10 - Slot::getFreeSlots()) * 100.0 / 10)
             << "%\n";
    }

    void saveCollection()
    {
        ofstream file("collection.txt", ios::app);

        if (file)
        {
            time_t now = time(0);

            file << "\n-------------------------\n";
            file << ctime(&now);
            file << "Daily Collection : Rs."
                 << dailyCollection << endl;
            file << "-------------------------\n";

            file.close();
        }
    }
};

int main()
{
    ParkingLot parking;

    int choice;

    do
    {
        cout << "\n========= PARKING MANAGEMENT =========\n";
        cout << "1. Vehicle Entry\n";
        cout << "2. Vehicle Exit\n";
        cout << "3. Occupancy Report\n";
        cout << "4. Save Collection\n";
        cout << "0. Exit\n";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            parking.vehicleEntry();
            break;

        case 2:
            parking.vehicleExit();
            break;

        case 3:
            parking.displayStatus();
            break;

        case 4:
            parking.saveCollection();
            cout << "Collection Saved.\n";
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}
