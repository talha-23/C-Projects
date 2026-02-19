#include <bits/stdc++.h>
#include<iostream>
#include<vector>
#include<string>
#include<fstream> 
using namespace std;
//STRUCTURES:---------------------------------------------------------------
struct car {
    string make;
    string model;
    string variant;
    int year;
    long demandprice;
};
struct Employee {
    int id;
    string name;
    string role;
    double salary;
    string contact;
    string dateofjoining;
};
//FUNCTIONS:-------------------------------------------------------------------------
void addcardetails();
void searchcar();
void addemployeedetail();
void financialdetails();
void searchemployee();
void paycalculator();
//MAIN:----------------------------------------------------------------------------------
int main(){
    string user,passcode;
    char choice,choice2,choice3;

    cout<<"\t|WELCOME TO MALIK'S AUTO SHOWROOM|\n";
    cout<<"Select one from the given options:\n";
    cout<<"A:Manager/Owner\nB:Customer\nC:Employee\n";
    cin>>choice;
    switch(choice)
    {    
        case 'A':
        cout<<"Enter the user name and passcode to proceed further:\n";
        cin>>user>>passcode;
        if((user=="owner" && passcode=="talha786")||(user=="manager" && passcode=="daem786"))
        {
            cout<<"\nWelcome:)\n\n";
            cout<<"Select what you want to do:\n";
            cout<<"A:Add car details\nB:Search car\nC:Add Employee detail\nD:Search employee\nE:Financial Details\n";
            cin>>choice2;
            switch(choice2)
            {
                case 'A':addcardetails();
                break;
                case 'B':searchcar();
                break;
                case 'C':addemployeedetail();
                break;
                case 'D':searchemployee();
                break;
                case 'E':financialdetails();
                break;
                default: cout<<"you have not enterd correct option";
            }
        }else
        {
            cout<<"Incorrect username or passcode:(\n";
            cout<<"Try Again\n";
        }
        break;
        case 'B':cout<<"\t Welcome to MALIK'S AUTO SHOWROOM\n";
        searchcar();
        break;
        case 'C':cout<<"\t Welcome to MALIK'S AUTO SHOWROOM\n";
        cout<<"Select what do you want to do..\n";
        cout<<"A:search for employee\nB:calculate yur salaray\n";
        cin>>choice3;
        switch(choice3)
        {
            case 'A':searchemployee();
            break;
            case 'B':paycalculator();
            break;
            default:cout<<"you have not enterd correct option";
        }
        break;
        default: cout<<"you have not enterd correct option";
    }
    return 0;
}
//DEFINITION:---------------------------------------------------------------------------
void addcardetails() 
{
    char option;
    ofstream outfile;
    outfile.open("car_details.txt" , ios::app);
    if(!outfile)
    {  cout<<"error\n" ; return;}
    do{   
        car info;   
        cout<<"Enter Car make: ";
        cin>>info.make;
         cout<<"Enter Car Model: ";
        cin.ignore();
        getline(cin, info.model);
        cout<<"Enter Car variant: ";
        getline(cin, info.variant);
        cout << "Enter Manufacturing Year: ";
        cin >> info.year;
        cout << "Enter Car Price: ";
        cin >> info.demandprice;
    
        outfile <<"Car Make: "<< info.make<<endl;
        outfile <<"Car Model: "<<info.model<<endl;
        outfile<<"Car variant:"<<info.variant<<endl;
        outfile <<"Manufacturing Year: "<<info.year << endl;
        outfile <<"Car Price: " << info.demandprice << endl;
        outfile <<"-------------------------------------------------\n";
    
        cout << "Car details have been saved\n";
        cout<< "Do you want to add another car detail\nY or N?";
        cin>>option;
    } while (option== 'Y' || option=='y' );
    outfile.close();
}
//function for searching car--------------------------------------------------------------
void searchcar(){
    ifstream infile("car_details.txt");
    if (!infile){
        cout<<"Error opening file.\n";
        return;}

    string searchmake,searchmodel;
    char option;

    do{
        cout << "Enter car make to search:";
        cin >> searchmake;
        cin.ignore();  
        cout << "Ente car model to search:";
        getline(cin, searchmodel);

        string line;
        bool found = false;
        //to remove error and start search from start of ile
        infile.clear();  
        infile.seekg(0,ios::beg);  

        while (getline(infile,line)) {
            if (line=="Car Make: "+searchmake){
                getline(infile,line);
                if (line=="Car Model: "+searchmodel){
                    found=true;
                    cout<<"Car detail found:\n";
                    cout<<"Car Make: "<<searchmake<<endl;
                    cout<<"Car Model: "<<searchmodel<<endl;
                    for(int i=0;i<3;i++){
                        if(getline(infile,line)) {
                            cout<<line<<endl;
                        }
                    }
                    break; }
            }
        }

        if (!found) {
            cout << "Car with make " << searchmake << " and model " << searchmodel << " not found.\n try other car";
        }

        cout << "Do you want to search another car(Y/N): ";
        cin >> option;
        cin.ignore();  
    } while (option =='Y'||option=='y');
    infile.close();
}
//functionn for addin employee detal---------------------------------------------------
void addemployeedetail() 
{
    char option;
    ofstream outfile;
    outfile.open("employee_details.txt" , ios::app);
    if(!outfile)
    {  cout<<"error\n" ; return;}
    do{   
        Employee emp;   
        cout<<"Enter employee ID: ";
        cin>>emp.id;
        cin.ignore();
        cout<<"Enter employee Name: ";
        getline(cin, emp.name);
        cout<<"Enter employee Role: ";
        getline(cin, emp.role);
        cout<<"Enter employee Salary: ";
        cin>>emp.salary;
        cin.ignore();
        cout<<"Enter employee Contact Number: ";
        getline(cin, emp.contact);
        cout<<"Enter date of joining: ";
        getline(cin, emp.dateofjoining);
    
        outfile<<"Employee ID: "<< emp.id << endl;
        outfile<<"Employee Name: "<< emp.name << endl;
        outfile<<"Employee Role: "<< emp.role << endl;
        outfile<<"Employee Salary: "<< emp.salary << endl;
        outfile<<"Employee Contact: " << emp.contact << endl;
        outfile<<"Date of Joining: " << emp.dateofjoining << endl;
        outfile<<"--------------------------------------------------------------------------\n";
    
    
        cout << "Emloyee details have been saved\n";
        cout<< "Do you want to add another Emloyee detail\nY or N?";
        cin>>option;
    } while (option== 'Y' || option=='y' );
    outfile.close();

}//function for searching employee
void searchemployee(){
     ifstream infile("employee_details.txt");
    if (!infile) {
        cout << "Error";
        return;
    }

    string searchname;
    int searchid;
    char option;
    
    do
    {
        cout << "Enter the employee id to search: ";
        cin>>searchid;
        cin.ignore();
        cout << "Enter the employee name to search: ";
        getline(cin, searchname);

        string line;
        bool found = false;

        infile.clear();  // Clear infile
        infile.seekg(0, ios::beg);  // back to start

        while (getline(infile, line)) {
        if (line=="Employee ID: " + to_string(searchid)){
        getline(infile, line);
        if (line=="Employee Name: " + searchname ) {
            found=true;
            cout<<"Employee details found:\n";
            cout<<"Employee Name "<<searchname<<"\n";
            cout<<"Employee ID: "<<searchid<<"\n";
            for (int i = 0; i < 4; i++) {
                        if (getline(infile, line)) {
                            cout << line << endl;
                        }
                    }
                    break; 
        }
        }
        }
        if(!found){
        cout<<"Employee with name "<<searchname<<" and id "<<searchid<<" not found.\n";
            }
        cout<<"Do you want to search another employe \nY or N?";
        cin>>option;
        
        }while(option== 'Y'||option=='y');
    
    infile.close();
 }
//function for managing bank----------------------------------------------------------=----
void financialdetails(){
    char choice,choice2;
    double balance=12398000;
    double amount;
    cout<<"select what do you wnat to do\n";
    cout<<"A:Check balance\nB:Transfer money\nC:add funds\n";
    cin>>choice;
    switch (choice)
    {
    case'A':
        cout<<balance;
        break;
     case'B':
        do{
            cout<<"enter the amount you want to transfer:";
            cin>>amount;
        if(amount<balance){
            cout<<amount<<" amount transfrered successfully:)";
            balance=balance-amount;
            cout<<"the remaining balance is "<<balance<<"\n";
        }
        else{
        cout<<"insufficient balance :(";
        }
        cout<<"do you want to make another transaction??";
        cin>>choice2;
        }while (choice2== 'Y'|| choice2=='y');
        
        break;
    case'C':
        do{
            cout<<"enter the amount you want to deposit:";
        cin>>amount;
        cout<<amount<<" amount depsoite is a success:)";
        balance=balance+amount;
        cout<<"the remaining balance is "<<balance<<endl;
        
        cout<<"do you want to make another deposite??";
        cin>>choice2;}

         while (choice2== 'Y'|| choice2=='y');
        
        break;
    
    default:
        break;
    }
}
//function for calculating pay--------------------------------------------------------------
void paycalculator(){
    int pay;
    int hours;
    int salary,salary2;
    cout<<"how many hors do you work daily?";
    cin>>hours;
    cout<<"how much do you get paid per hour?";
    cin>>pay;
    salary=pay*hours;
    cout<<"your salaray as per day is RS"<<salary<<endl;
    salary2=salary*27;
    cout<<"your salary as per month is RS"<<salary2<<endl;
}