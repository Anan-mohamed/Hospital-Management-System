// hospitall.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype> 
using namespace std;

struct Patient {
    string id;
    string name;
    int age;
    string gender;
    string DOB;
    int roomNumber;
    double billAmount;

    Patient* next;
};

class PatientList {
private:
    Patient* head;

public:
    PatientList(){
        head = NULL;
    }

    void insertPatient() {
        Patient* newPatient = new Patient();

        // ID
        string temp;
        do {
            cout << "Enter Patient ID (14 digits): ";
            cin >> temp;
            if (temp.length() != 14 || !all_of(temp.begin(), temp.end(), ::isdigit)) {
                cout << "ID must be exactly 14 digits.\n";
            }
        } while (temp.length() != 14 || !all_of(temp.begin(), temp.end(), ::isdigit));
        newPatient->id = temp;
        cin.ignore(); 

        // Name
        cout << "Enter Name: ";
        getline(cin, newPatient->name);  // allows spaces

        // Age
        while (true) {
            cout << "Enter Age: ";
            cin >> newPatient->age;
            if (cin.fail() || newPatient->age <= 0) {
                cout << "Invalid age. Please enter a positive number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else {
                break;
            }
        }
        // Gender
        int x;
        cout << "Pick your gender:\n1. Female\n2. Male\n";
        cin >> x;
        newPatient->gender = (x == 1) ? "female" : "male";

        // Date of Birth
        int day, month, year;
        cout << "Enter birthdate:\nDay: ";
        cin >> day;
        cout << "Month: ";
        cin >> month;
        cout << "Year: ";
        cin >> year;
        newPatient->DOB = to_string(day) + "/" + to_string(month) + "/" + to_string(year);

        // Room Number
        while (true) {
            cout << "Enter Room number: ";
            cin >> newPatient->roomNumber;
            if (cin.fail() || newPatient->roomNumber <= 0) {
                cout << "Invalid room. Please enter a positive number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else {
                break;
            }
        }

        // Bill Amount
        while (true) {
            cout << "Enter bill Amount: ";
            cin >> newPatient->billAmount;
            if (cin.fail() || newPatient->billAmount <= 0) {
                cout << "Invalid age. Please enter a positive number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else {
                break;
            }
        }

        // Insert at head
        newPatient->next = head;
        head = newPatient;

        cout << "Patient record added successfully.\n";
    }

    void deletePatient(string id) {       //by ID
        Patient* curr = head;
        Patient* before = head;
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }
        
            if (head->id == id) {
                Patient* temp = head;
                head = head->next;
                delete temp;
                cout << "Patient record deleted successfully.\n";
                return;
            }

        while (curr!= NULL) {
            if (curr->id == id) {
                before->next = curr->next;
                delete curr;
                cout << "Patient record deleted successfully.\n";
                return;
             }
            else {
                before = curr;
                curr = curr->next;
            }
        }
        cout << "Patient not found.\n";

    }
    void searchPatient(string id) {       // by ID
        Patient* curr = head;
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }
        while (curr != NULL) {
            if (curr->id == id) {
                cout << "patient found:\n";
                cout << "patient id:" << curr->id<<endl;
                cout << "patient name:" << curr->name << endl;
                cout << "patient age:" << curr->age << endl;
                cout << "patient gender:" << curr->gender << endl;
                cout << "patient birthdate:"<< curr->DOB << endl;
                cout << "patient room:" << curr->roomNumber << endl;
                cout << "patient bill:" <<  curr->billAmount << endl;
                return;
            }
            else
               curr = curr->next;
        }
        cout << " Patient not found";
        
    }
    void sortPatients() {
        if (head == NULL || head->next == NULL) {
            return;
        }

        bool swapped;
        do {
            swapped = false;
            Patient* prev = NULL;
            Patient* curr = head;

            while (curr != NULL && curr->next != NULL) {
                if (curr->name > curr->next->name) {
                    Patient* nextNode = curr->next;
                    curr->next = nextNode->next;
                    nextNode->next = curr;

                    if (prev == NULL) {
                        head = nextNode;
                    }
                    else {
                        prev->next = nextNode;
                    }

                    swapped = true;
                    prev = nextNode;
                }
                else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        } while (swapped);
    }


    void displayPatients() {
        if (head == NULL) {
            cout << "No patients in the list.\n";
            return;
        }

        Patient* curr = head;
        while (curr != NULL) {
            cout << "----------------------------" << endl;
            cout << "Patient ID: " << curr->id << endl;
            cout << "Patient Name: " << curr->name << endl;
            cout << "Patient Age: " << curr->age << endl;
            cout << "Patient Gender: " << curr->gender << endl;
            cout << "Patient Birthdate: " << curr->DOB << endl;
            cout << "Patient Room Number: " << curr->roomNumber << endl;
            cout << "Patient Bill Amount: " << curr->billAmount << endl;
            cout << "----------------------------" << endl;

            curr = curr->next;
        }
    }

    void findMaxBill() {
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }

        Patient* curr = head;
        Patient* maxBillPatient = head;

        while (curr != NULL) {
            if (curr->billAmount > maxBillPatient->billAmount) {
                maxBillPatient = curr;
            }
            curr = curr->next;
        }

        cout << "Patient with the highest bill:\n";
        cout << "ID: " << maxBillPatient->id << endl;
        cout << "Name: " << maxBillPatient->name << endl;
        cout << "Bill: " << maxBillPatient->billAmount << endl;
    }

    void calculateAverageBill() {
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }

        int count = 0;
        double total = 0.0;
        Patient* curr = head;

        while (curr != NULL) {
            total += curr->billAmount;
            count++;
            curr = curr->next;
        }

        double average = total / count;
        cout << "Average bill amount: " << average << endl;
    }
    ~PatientList() {
        while (head) {
            Patient* temp = head;
            head = head->next;
            delete temp;
        }
    }


};
struct Doctor {
    string id;
    string name;
    string specialization;
    string shiftTime;

    Doctor* next;
};

class DoctorList {
private:
    Doctor* head;

public:
    DoctorList() {
        head = NULL;
    }

    void insertDoctor() {
        Doctor* newDoctor = new Doctor();
        
        // ID (14 digits)
        string temp;
        do {
            cout << "Enter Doctor ID (14 digits): ";
            cin >> temp;
            if (temp.length() != 14 || !all_of(temp.begin(), temp.end(), ::isdigit)) {
                cout << "ID must be exactly 14 digits.\n";
            }
        } while (temp.length() != 14 || !all_of(temp.begin(), temp.end(), ::isdigit));
        newDoctor->id = temp;

        cin.ignore();

        // Name
        cout << "Enter Full Name: ";
        getline(cin, newDoctor->name);

        // Specialization
        cout << "Enter Specialization: ";
        getline(cin, newDoctor->specialization);

        // Shift Time
        int choice;
        cout << "Choose Shift Time:\n1. Morning\n2. Evening\n3. Night\n";
        cin >> choice;
        switch (choice) {
        case 1:
            newDoctor->shiftTime = "Morning";
            break;
        case 2:
            newDoctor->shiftTime = "Evening";
            break;
        case 3:
            newDoctor->shiftTime = "Night";
            break;
        default:
            newDoctor->shiftTime = "Unspecified";
            break;
        }

        // Insert at head
        newDoctor->next = head;
        head = newDoctor;

        cout << "Doctor record added successfully.\n";
    }

    void deleteDoctor(string id) {
        if (head == NULL) {
            cout << "Doctor list is empty.\n";
            return;
        }
        if (head->id == id) {
            Doctor* temp = head;
            head = head->next;
            delete temp;
            cout << "Doctor record deleted successfully.\n";
            return;
        }
        Doctor* before = head;
        Doctor* curr = head->next;

        while (curr != NULL) {
            if (curr->id == id) {
                before->next = curr->next;
                delete curr;
                cout << "Doctor record deleted successfully.\n";
                return;
            }
            before = curr;
            curr = curr->next;
        }

        cout << "Doctor not found.\n";
    }

    void searchDoctor(string id) {
        Doctor* curr = head;

        if (head == NULL) {
            cout << "Doctor list is empty.\n";
            return;
        }

        while (curr != NULL) {
            if (curr->id == id) {
                cout << "Doctor found:\n";
                cout << "Doctor ID: " << curr->id << endl;
                cout << "Doctor Name: " << curr->name << endl;
                cout << "Specialization: " << curr->specialization << endl;
                cout << "Shift Time: " << curr->shiftTime << endl;
                return;
            }
            curr = curr->next;
        }

        cout << "Doctor not found.\n";
    }

    void displayDoctors() {
        if (head == NULL) {
            cout << "No doctors in the list.\n";
            return;
        }

        Doctor* curr = head;
        while (curr != NULL) {
            cout << "Doctor ID: " << curr->id << endl;
            cout << "Doctor Name: " << curr->name << endl;
            cout << "Specialization: " << curr->specialization << endl;
            cout << "Shift Time: " << curr->shiftTime << endl;
            cout << "----------------------------" << endl;

            curr = curr->next;
        }
    }

    void sortDoctors() {
        if (head == NULL || head->next == NULL) {
            return;
        }

        bool swapped;
        do {
            swapped = false;
            Doctor* prev = NULL;
            Doctor* curr = head;

            while (curr != NULL && curr->next != NULL) {
                if (curr->name > curr->next->name) {
                    Doctor* nextNode = curr->next;


                    curr->next = nextNode->next;
                    nextNode->next = curr;

                    if (prev == NULL) {
                        head = nextNode;
                    }
                    else {
                        prev->next = nextNode;
                    }
                    swapped = true;
                    prev = nextNode;
                }
                else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        } while (swapped);
    }
    ~DoctorList() {
        while (head) {
            Doctor* temp = head;
            head = head->next;
            delete temp;
        }
    }

};

    int main() {
        PatientList hospital;
        DoctorList doctorList;
        int mainChoice, subChoice;

        do {
            cout << "\n--- Hospital Management System ---\n";
            cout << "1. Manage Patients\n2. Manage Doctors\n3. Exit\n";
            cout << "Enter your choice: ";
            cin >> mainChoice;

            switch (mainChoice) {
            case 1:
                do {
                    cout << "\n--- Patient Management ---\n";
                    cout << "1. Insert Patient\n2. Delete Patient\n3. Search Patient\n";
                    cout << "4. Sort Patients\n5. Display Patients\n6. Max Bill\n7. Avg Bill\n8. Back\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                    case 1:
                        hospital.insertPatient();
                        break;
                    case 2: {
                        string id;
                        cout << "Enter Patient ID to delete: ";
                        cin >> id;
                        hospital.deletePatient(id);
                        break;
                    }
                    case 3: {
                        string id;
                        cout << "Enter Patient ID to search: ";
                        cin >> id;
                        hospital.searchPatient(id);
                        break;
                    }
                    case 4:
                        hospital.sortPatients();
                        break;
                    case 5:
                        hospital.displayPatients();
                        break;
                    case 6:
                        hospital.findMaxBill();
                        break;
                    case 7:
                        hospital.calculateAverageBill();
                        break;
                    case 8:
                        cout << "Returning to main menu...\n";
                        break;
                    default:
                        cout << "Invalid choice.\n";
                    }
                } while (subChoice != 8);
                break;
            case 2:
                do {
                    cout << "\n--- Doctor Management ---\n";
                    cout << "1. Insert Doctor\n2. Delete Doctor\n3. Search Doctor\n";
                    cout << "4. Sort Doctors\n5. Display Doctors\n6. Back\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                    case 1:
                        doctorList.insertDoctor();
                        break;
                    case 2: {
                        string id;
                        cout << "Enter Doctor ID to delete: ";
                        cin >> id;
                        doctorList.deleteDoctor(id);
                        break;
                    }
                    case 3: {
                        string id;
                        cout << "Enter Doctor ID to search: ";
                        cin >> id;
                        doctorList.searchDoctor(id);
                        break;
                    }
                    case 4:
                        doctorList.sortDoctors();

                        break;
                    case 5:
                        doctorList.displayDoctors();
                        break;
                    default:
                        cout << "Invalid choice.\n";
                    }

                } while (subChoice != 6);
                break;

            case 3:
                cout << "Exiting program...\n"; return 0;

            default:
                cout << "Invalid choice.\n";
                continue;
            }
        } while (mainChoice != 3);
        return 0;
    }
