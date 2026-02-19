#ifndef HEADERS_H
#define HEADERS_H

// #include <iostream>
// #include <string>
// #include <vector>
// #include <ctime>
// #include <fstream>
// #include <cmath>
#include<bits/stdc++.h>
using namespace std;  

// Constants
const string HISTORY_FILE = "parking_history.txt";

// Forward declarations
class Vehicle;
class ParkingSlot;
class ParkingLot;
class ParkingRecord;
class AdminPanel;

// --------------------- Parking Record ---------------------
class ParkingRecord {
private:
    string plateNumber; 
    time_t entryTime;   
    time_t exitTime;   
    double charges;     
    int slotNumber;     
    string action;      

public:
    ParkingRecord(Vehicle *v, int slot, string action, double charges = 0);
    friend void printParkingRecord(const ParkingRecord &record);
};

// --------------------- Base Vehicle Class ---------------------
class Vehicle {
protected:
    string plateNumber;
    time_t entryTime;
    static int totalVehicles;

public:
    Vehicle();
    Vehicle(string plateNumber);
    virtual ~Vehicle();
    virtual double calculateCharges() = 0;
    string get_plate() const { return plateNumber; }
    time_t get_time() const { return entryTime; }
    virtual void display();
    static int getTotalVehicles() { return totalVehicles; }
    friend void printVehicleDetails(const Vehicle &v);
};

// --------------------- Derived Vehicle Classes ---------------------
class Car : public Vehicle {
private:
    string make;
    string model;
    string type;
    double base_rate;

public:
    Car();
    Car(string plateNumber, string make, string model, string type);
    double calculateCharges() override;
    void display() override;
};

class Bike : public Vehicle {
private:
    int engine_size;
    string bike_type;
    double base_rate;

public:
    Bike();
    Bike(string plateNumber, int engine_size, string bike_type);
    double calculateCharges() override;
    void display() override;
};

class Truck : public Vehicle {
private:
    string truckType;
    int axleCount;
    double base_rate;

public:
    Truck();
    Truck(string plateNumber, string truckType, int axleCount);
    double calculateCharges() override;
    void display() override;
};

// --------------------- Parking Slot Class ---------------------
class ParkingSlot {
private:
    bool occupied;
    Vehicle *vehicle;
    int slotNumber;
    static int totalSlots;

public:
    ParkingSlot();
    ParkingSlot(int num);
    ~ParkingSlot();
    bool isOccupied() const { return occupied; }
    int getSlotNumber() const { return slotNumber; }
    Vehicle *getVehicle() const { return vehicle; }
    static int getTotalSlots() { return totalSlots; }
    void parkVehicle(Vehicle *v);
    void removeVehicle();
};

// --------------------- Parking Lot Class ---------------------
class ParkingLot {
private:
    vector<ParkingSlot *> slots;
    int capacity;

    template <typename Predicate>
    int findSlot(Predicate pred);

public:
    ParkingLot(int cap);
    ~ParkingLot();
    int findAvailableSlot();
    bool isSlotOccupied(int slot) const;
    Vehicle *getVehicleAtSlot(int slot) const;
    void park(int type, string plate);
    void unpark(int slotNum);
    void showStatus();
    void showPricing();
    void saveToHistory(Vehicle *v, int slot, string action, float charges = 0);
};

// --------------------- Admin Panel Class ---------------------
class AdminPanel {
private:
    string adminPassword;
    static int adminCount;

public:
    AdminPanel();
    ~AdminPanel();
    bool login(string pass);
    void showHistory();
    static int getAdminCount();
};

#endif // HEADERS_H
