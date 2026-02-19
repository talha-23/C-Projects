#include "HEADRES.h"

// Initialize static members
int Vehicle::totalVehicles = 0;
int ParkingSlot::totalSlots = 0;
int AdminPanel::adminCount = 0;

// --------------------- Vehicle Implementations ---------------------
Vehicle::Vehicle() // default cons
{
    plateNumber = " ";
    entryTime = 0;
    totalVehicles++;
}

Vehicle::Vehicle(string plateNumber) // parameterized cons
{
    this->plateNumber = plateNumber;
    entryTime = time(0);
    totalVehicles++;
}

Vehicle::~Vehicle() // destruct
{
    totalVehicles--;
}

//virtual fun
void Vehicle::display()
{
    cout << "The plate number is " << plateNumber << endl;
    cout << "Entry time: " << ctime(&entryTime); // time stred in int ctime coverts into time
}

//pure virtual function used as calculate charges

//friend fun
void printVehicleDetails(const Vehicle &v)
{
    cout << "Vehicle Details (via friend function):\n";
    cout << "Plate: " << v.plateNumber << "\n";
    cout << "Entry Time: " << ctime(&v.entryTime);
}

// Car implementations
Car::Car() : Vehicle()
{
    make = "";
    model = "";
    type = "";
    base_rate = 10;
}

Car::Car(string plateNumber, string make, string model, string type) : Vehicle(plateNumber)
{
    this->make = make;
    this->model = model;
    this->type = type;
    base_rate = 10;
}

double Car::calculateCharges()
{
    time_t now = time(0);
    double hours = ceil(difftime(now, get_time()) / 3600.0);
    if (hours >= 23 && hours <= 25)
        return 1200;
    else if (hours >= 11 && hours <= 13)
        return 800;
    else if (hours >= 5 && hours <= 7)
        return 500;
    else if (hours >= 2 && hours <= 4)
        return 250;
    else
        return hours * base_rate;
}

void Car::display()
{
    Vehicle::display();
    cout << "Make: " << make << "\nModel: " << model << "\nType: " << type;
    cout << "\nBase rate: Rs" << base_rate << " per hour\n";
}

// Bike implementations
Bike::Bike() : Vehicle()
{
    engine_size = 0;
    bike_type = "";
    base_rate = 5;
}

Bike::Bike(string plateNumber, int engine_size, string bike_type) : Vehicle(plateNumber)
{
    this->engine_size = engine_size;
    this->bike_type = bike_type;
    base_rate = 5;
}

double Bike::calculateCharges()
{
    time_t now = time(0);
    double hours = ceil(difftime(now, get_time()) / 3600.0);
    if (hours >= 23 && hours <= 25)
        return 900;
    else if (hours >= 11 && hours <= 13)
        return 600;
    else if (hours >= 5 && hours <= 7)
        return 300;
    else if (hours >= 2 && hours <= 4)
        return 200;
    else
        return hours * base_rate;
}

void Bike::display()
{
    Vehicle::display();
    cout << "Engine size: " << engine_size << "cc\n";
    cout << "Type: " << bike_type << "\n";
    cout << "Base rate: Rs " << base_rate << "/hour\n";
}

// Truck implementations
Truck::Truck() : Vehicle()
{
    truckType = " ";
    axleCount = 0;
    base_rate = 300;
}

Truck::Truck(string plateNumber, string truckType, int axleCount) : Vehicle(plateNumber)
{
    this->truckType = truckType;
    this->axleCount = axleCount;
    base_rate = 300;
}

double Truck::calculateCharges()
{
    time_t now = time(0);
    double hours = ceil(difftime(now, get_time()) / 3600.0);
    if (hours >= 23 && hours <= 25)
        return 10000;
    else if (hours >= 11 && hours <= 13)
        return 5000;
    else if (hours >= 5 && hours <= 7)
        return 2500;
    else if (hours >= 2 && hours <= 4)
        return 1250;
    else
        return hours * base_rate;
}

void Truck::display()
{
    Vehicle::display();
    cout << "Truck type: " << truckType << "\n";
    cout << "Axles: " << axleCount << "\n";
    cout << "Base rate: Rs " << base_rate << "/hour\n";
}

// --------------------- Parking Record Implementation ---------------------
ParkingRecord::ParkingRecord(Vehicle *v, int slot, string action, double charges)
{
    this->plateNumber = v->get_plate();
    this->slotNumber = slot;
    this->action = action;
    this->entryTime = v->get_time();
    this->exitTime = time(0);
    this->charges = charges;
}

void printParkingRecord(const ParkingRecord &record)
{
    cout << "Plate Number: " << record.plateNumber << "\n";
    cout << "Slot Number: " << record.slotNumber << "\n";
    cout << "Action: " << record.action << "\n";
    cout << "Entry Time: " << ctime(&record.entryTime);
    if (record.action == "EXIT")
    {
        cout << "Exit Time: " << ctime(&record.exitTime);
        cout << "Charges: Rs " << record.charges << "\n";
    }
    cout << "----------------------------------------\n";
}

// --------------------- Parking Slot Implementation ---------------------
ParkingSlot::ParkingSlot()
{
    slotNumber = ++totalSlots;
    occupied = false;
    vehicle = nullptr;
}

ParkingSlot::ParkingSlot(int num)
{
    slotNumber = num;
    occupied = false;
    vehicle = nullptr;
    totalSlots++;
}

ParkingSlot::~ParkingSlot()
{
    if (vehicle)
        delete vehicle;
    totalSlots--;
}

void ParkingSlot::parkVehicle(Vehicle *v)
{
    occupied = true;
    vehicle = v; // stores address
}

void ParkingSlot::removeVehicle()
{
    occupied = false;
    delete vehicle;
    vehicle = nullptr;
}

// --------------------- Parking Lot Implementation ---------------------

ParkingLot::ParkingLot(int cap) 
{
    capacity=cap;
    for (int i = 0; i < capacity; i++)
    {
        slots.push_back(new ParkingSlot(i + 1));
    }
}

ParkingLot::~ParkingLot()
{
    for (size_t i = 0; i < slots.size(); i++)
    {
        delete slots[i];
    }
}

int ParkingLot::findAvailableSlot()
{
    for (int i = 0; i < capacity; i++)
    {
        if (!slots[i]->isOccupied()) // accesing fun through pointer
        {
            return i;
        }
    }
    return -1;
}

bool ParkingLot::isSlotOccupied(int slot) const
{
    if (slot < 0 || slot >= capacity)
        return false;
    return slots[slot]->isOccupied();
}

Vehicle *ParkingLot::getVehicleAtSlot(int slot) const
{
    if (slot < 0 || slot >= capacity)
        return nullptr;
    return slots[slot]->getVehicle();
}

void ParkingLot::park(int type, string plate)
{
    int index = findAvailableSlot();
    if (index == -1)
    {
        cout << "Parking is full!\n";
        return;
    }

    Vehicle *v = nullptr;

    if (type == 1)
    { // Car
        string make, model, carType;
        cin.ignore();
        cout << "Enter make: ";
        getline(cin, make);
        cout << "Enter model: ";
        getline(cin, model);
        cout << "Enter type: ";
        getline(cin, carType);
        v = new Car(plate, make, model, carType);
    }
    else if (type == 2)
    { // Bike
        int engine_size;
        string bike_type;
        cout << "Enter engine size: ";
        cin >> engine_size;
        cin.ignore();
        cout << "Enter bike type: ";
        getline(cin, bike_type);
        v = new Bike(plate, engine_size, bike_type);
    }
    else if (type == 3)
    { // Truck
        string truckType;
        int axleCount;
        cin.ignore();
        cout << "Enter truck type: ";
        getline(cin, truckType);
        cout << "Enter axle count: ";
        cin >> axleCount;
        v = new Truck(plate, truckType, axleCount);
    }

    slots[index]->parkVehicle(v);
    saveToHistory(v, index, "ENTRY");
    cout << "Vehicle parked at slot " << slots[index]->getSlotNumber() << endl;
}

void ParkingLot::unpark(int slotNum)
{
    int index = -1;
    for (int i = 0; i < capacity; i++)
    {
        if (slots[i]->getSlotNumber() == slotNum)
        {
            index = i;
            break;
        }
    }

    if (index == -1 || !slots[index]->isOccupied())
    {
        cout << "Invalid slot!\n";
        return;
    }

    Vehicle *v = slots[index]->getVehicle();
    cout << "Unparking vehicle: " << v->get_plate() << endl;
    float charges = v->calculateCharges();
    cout << "Parking charges: Rs " << charges << endl;

    saveToHistory(v, index, "EXIT", charges);
    slots[index]->removeVehicle();
}

void ParkingLot::showStatus()
{
    cout << "\n--- Parking Status ---\n";
    cout << "Total Vehicles: " << Vehicle::getTotalVehicles() << endl;
    cout << "Total Slots: " << ParkingSlot::getTotalSlots() << endl
         << endl;

    for (size_t i = 0; i < slots.size(); i++)
    {
        cout << "Slot " << slots[i]->getSlotNumber() << ": ";
        if (slots[i]->isOccupied())
        {
            cout << "\033[31mOccupied (\033[0m" << slots[i]->getVehicle()->get_plate() << "\033[31m)\033[0m\n";
        }
        else
        {
            cout << "\033[32mAvailable\033[0m\n";
        }
    }
}

void ParkingLot::showPricing()
{
    cout << "\n--- Parking Charges Overview ---\n";
    cout << "Car:\n  2-4 hrs -> Rs 250\n  5-7 hrs -> Rs 500\n  11-13 hrs -> Rs 800\n  23-25 hrs -> Rs 1200\n  Otherwise -> Rs 10/hr\n\n";
    cout << "Bike:\n  2-4 hrs -> Rs 200\n  5-7 hrs -> Rs 300\n  11-13 hrs -> Rs 600\n  23-25 hrs -> Rs 900\n  Otherwise -> Rs 5/hr\n\n";
    cout << "Truck:\n  2-4 hrs -> Rs 1250\n  5-7 hrs -> Rs 2500\n  11-13 hrs -> Rs 5000\n  23-25 hrs -> Rs 10000\n  Otherwise -> Rs 300/hr\n";
}

void ParkingLot::saveToHistory(Vehicle *v, int slot, string action, float charges)
{
    ofstream file(HISTORY_FILE, ios::app);
    if (file.is_open())
    {
        time_t eventTime = time(0);//get time when saving to file
        file << "Action: " << action
             << ", Vehicle: " << v->get_plate()
             << ", Slot: " << slots[slot]->getSlotNumber()
             << ", Time: " << ctime(&eventTime);
        if (action == "EXIT")
        {
            file << "Charges: Rs " << charges << "\n";
        }
        file << "----------------------------------------\n";
        file.close();
    }
}

// --------------------- Admin Panel Implementation ---------------------
AdminPanel::AdminPanel()
{
    adminPassword = "admin123";
    adminCount++;
}

AdminPanel::~AdminPanel()
{
    adminCount--;
}

bool AdminPanel::login(string pass)
{
    return pass == adminPassword;
}
void AdminPanel::showHistory()
{
    ifstream file(HISTORY_FILE);
    if (!file.is_open())
    {
        cout << "No history found!\n";
        return;
    }
    cout << "\n--- Parking history ---\n";
    string line;
    while (getline(file, line))
    {
        cout << line << "\n";
    }
    file.close();
}

int AdminPanel::getAdminCount()
{
    return adminCount;
}