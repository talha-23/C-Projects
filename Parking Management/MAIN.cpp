#include "HEADRES.h"

int main()
{
    const int LOT_SIZE = 10;
    ParkingLot lot(LOT_SIZE);
    AdminPanel admin;
    int choice, type, slot;
    string plate, pass;

    while (true)
    {
        cout << "\n1. Park vehicle\n2. Unpark vehicle\n3. Show status\n4. Admin login\n5. View pricing\n6. Display vehicle details by slot\n7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter vehicle type (1=Car, 2=Bike, 3=Truck): ";
            cin >> type;
            if (type < 1 || type > 3)
            {
                cout << "Invalid vehicle type!\n";
                break;
            }
            cout << "Enter plate number: ";
            cin >> plate;
            lot.park(type, plate);
            break;

        case 2:
            cout << "Enter slot number to unpark: ";
            cin >> slot;
            lot.unpark(slot);
            break;

        case 3:
            lot.showStatus();
            break;

        case 4:
            cout << "Enter admin password: ";
            cin >> pass;
            if (admin.login(pass))
            {
                int adminChoice;
                do
                {
                    cout << "\nAdmin Menu:\n1. View Parking History\n2. View Currently Parked Vehicles\n3. Show System Stats\n4. Return to Main Menu\nEnter your choice: ";
                    cin >> adminChoice;
                    switch (adminChoice)
                    {
                    case 1:
                        admin.showHistory();
                        break;
                    case 2:
                        cout << "\n--- Currently Parked Vehicles ---\n";
                        for (int i = 0; i < LOT_SIZE; i++)
                        {
                            if (lot.isSlotOccupied(i))
                            {
                                Vehicle *v = lot.getVehicleAtSlot(i);
                                cout << "Slot " << i + 1 << ":\n";
                                v->display();//prints details from the derived classes
                                printVehicleDetails(*v);// prints details from base class
                                cout << "-----------------------------\n";
                            }
                        }
                        break;
                    case 3:
                        cout << "\n--- System Statistics ---\n";
                        cout << "Total Vehicles in System: " << Vehicle::getTotalVehicles() << endl;
                        cout << "Total Parking Slots: " << ParkingSlot::getTotalSlots() << endl;
                        cout << "Active Admin Sessions: " << AdminPanel::getAdminCount() << endl;
                        break;
                    case 4:
                        cout << "Returning to main menu...\n";
                        break;
                    default:
                        cout << "Invalid choice!\n";
                    }
                } while (adminChoice != 4);
            }
            else
            {
                cout << "Wrong password!\n";
            }
            break;

        case 5:
            lot.showPricing();
            break;

        case 6:
            cout << "Enter slot number to display vehicle details: ";
            cin >> slot;
            if (slot < 1 || slot > LOT_SIZE)
            {
                cout << "Invalid slot number!\n";
            }
            else if (!lot.isSlotOccupied(slot - 1))
            {
                cout << "Slot " << slot << " is empty.\n";
            }
            else
            {
                Vehicle *v = lot.getVehicleAtSlot(slot - 1);
                cout << "\n--- Vehicle details at slot " << slot << " ---\n";
                v->display();
                printVehicleDetails(*v);
                cout << "-----------------------------\n";
            }
            break;


        case 7:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
