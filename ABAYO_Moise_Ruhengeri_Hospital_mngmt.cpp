#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <sstream>
#include <ctime>

using namespace std;

// Structs for Linked List Nodes
struct Patient {
    int patient_id;
    string name;
    string dob;
    string gender;

    Patient* next;
};

struct Doctor {
    int doctor_id;
    string name;
    string specialization;

    Doctor* next;
};

struct Appointment {
    int appointment_id;
    int patient_id;
    int doctor_id;
    string appointment_date;

    Appointment* next;
};

// Head pointers for our Linked Lists
Patient* patientsHead = nullptr;
Doctor* doctorsHead = nullptr;
Appointment* appointmentsHead = nullptr;

// Helper function to check if Patient ID exists
bool patientExists(int id) {
    Patient* temp = patientsHead;
    while (temp != nullptr) {
        if (temp->patient_id == id) return true;
        temp = temp->next;
    }
    return false;
}

// Helper function to check if Doctor ID exists
bool doctorExists(int id) {
    Doctor* temp = doctorsHead;
    while (temp != nullptr) {
        if (temp->doctor_id == id) return true;
        temp = temp->next;
    }
    return false;
}

// Helper function to check if Appointment ID exists
bool appointmentExists(int id) {
    Appointment* temp = appointmentsHead;
    while (temp != nullptr) {
        if (temp->appointment_id == id) return true;
        temp = temp->next;
    }
    return false;
}

// Helper function to get a string with spaces using getline
string readString(const string& prompt) {
    string input;
    cout << prompt;
    cin >> ws; // Clear leading whitespace
    getline(cin, input);
    return input;
}

// Helper function to safely read integers and handle invalid inputs
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        } else {
            cout << "Invalid input! Please enter a valid integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Date validation
bool isValidDate(const string& dateStr) {
    int day = 0, month = 0, year = 0;
    char sep1, sep2;
    
   
    stringstream ss(dateStr);
    if (ss >> day >> sep1 >> month >> sep2 >> year) {
        if (ss.eof() && (sep1 == '/' && sep2 == '/') && (year >= 1900 && year <= 2100)) {
            goto validate;
        }
    }
    

    ss.clear();
    ss.str(dateStr);
    if (ss >> year >> sep1 >> month >> sep2 >> day) {
        if (ss.eof() && (sep1 == '-' && sep2 == '-') && (year >= 1900 && year <= 2100)) {
            goto validate;
        }
    }
    
    return false;

validate:
    if (month < 1 || month > 12) return false;
    if (day < 1) return false;
    
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    // Check leap year
    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (isLeap) {
            if (day > 29) return false;
        } else {
            if (day > 28) return false;
        }
    } else {
        if (day > daysInMonth[month - 1]) return false;
    }
    return true;
}

bool isDateInPast(const string& dateStr) {
    int day = 0, month = 0, year = 0;
    char sep1, sep2;
    stringstream ss(dateStr);
    
    if (ss >> day >> sep1 >> month >> sep2 >> year) {
        if (ss.eof() && (sep1 == '/' && sep2 == '/')) goto check;
    }
    
    ss.clear();
    ss.str(dateStr);
    if (ss >> year >> sep1 >> month >> sep2 >> day) {
        if (ss.eof() && (sep1 == '-' && sep2 == '-')) goto check;
    }
    return false;

check:
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int currYear = now->tm_year + 1900;
    int currMonth = now->tm_mon + 1;
    int currDay = now->tm_mday;

    if (year < currYear) return true;
    if (year == currYear) {
        if (month < currMonth) return true;
        if (month == currMonth) {
            return day < currDay;
        }
    }
    return false;
}

// Gender validation
bool isValidGender(const string& genderStr) {
    string s = genderStr;
    for (char &c : s) c = tolower(c);
    return (s == "male" || s == "female" || s == "other");
}

string normalizeGender(const string& genderStr) {
    string s = genderStr;
    for (char &c : s) c = tolower(c);
    return s;
}

// Registering a Patient
void registerPatient() {
    cout<<"\n PATIENT REGISTRATION";
    cout << "\n=====================================\n";
    int id = readInt("ID: ");

    if (patientExists(id)) {
        cout << "Error: Patient with ID " << id << " already exists!\n";
        return;
    }

    string name = readString("NAME: ");
    
    string dob;
    while (true) {
        dob = readString("DoB: ");
        if (isValidDate(dob)) {
            if (isDateInPast(dob)) {
                break;
            } else {
                cout << "Date of Birth must be in the past.\n";
            }
        } else {
            cout << "Invalid date format or value. Please try again format DD/MM/YYYY or YYYY-MM-DD.\n";
        }
    }
    
    string gender;
    while (true) {
        gender = readString("GENDER: ");
        if (isValidGender(gender)) {
            gender = normalizeGender(gender);
            break;
        }
        cout << "Invalid gender. Please enter 'male', 'female', or 'other'.\n";
    }
    
    Patient* newPatient = new Patient{id, name, dob, gender, nullptr};

    newPatient->next = patientsHead;
    patientsHead = newPatient;
}

// Registering a Doctor
void registerDoctor() {
    cout<<"\n DOCTOR REGISTRATION\n";
    cout << "\n=====================================\n";
    int id = readInt("ID: ");

    if (doctorExists(id)) {
        cout << "Error: Doctor with ID " << id << " already exists!\n";
        return;
    }

    string name = readString("NAME: ");
    string specialization = readString("SPECIALIZATION: ");

    Doctor* newDoctor = new Doctor{id, name, specialization, nullptr};

    newDoctor->next = doctorsHead;
    doctorsHead = newDoctor;
}

// Registering an Appointment
void registerAppointment() {
    cout<<"\n APPOINTMENT REGISTRATION";
    cout << "\n=====================================\n";
    int appId = readInt("ID: ");

    if (appointmentExists(appId)) {
        cout << "Error: Appointment with ID " << appId << " already exists!\n";
        return;
    }

    int patId = readInt("P_ID: ");
    if (!patientExists(patId)) {
        cout << "Error: Patient with ID " << patId << " does not exist!\n";
        return;
    }

    int docId = readInt("D_ID: ");
    if (!doctorExists(docId)) {
        cout << "Error: Doctor with ID " << docId << " does not exist!\n";
        return;
    }

    string date;
    while (true) {
        date = readString("DATE: ");
        if (isValidDate(date)) {
            break;
        }
        cout << "Invalid date format or value. Please try again format: DD/MM/YYYY or YYYY-MM-DD.\n";
    }

    Appointment* newAppt = new Appointment{appId, patId, docId, date, nullptr};

    newAppt->next = appointmentsHead;
    appointmentsHead = newAppt;
}

// Displaying Patients
void displayPatients() {
    if (patientsHead == nullptr) {
        cout << "No patients registered yet.\n";
        return;
    }
    
    Patient* temp = patientsHead;
    while (temp != nullptr) {
        cout << "Patient ID: " << temp->patient_id 
             << ", Name: " << temp->name 
             << ", DOB: " << temp->dob 
             << ", Gender: " << temp->gender << "\n";
        temp = temp->next;
    }
}

// Displaying Doctors
void displayDoctors() {
    if (doctorsHead == nullptr) {
        cout << "No doctors registered yet.\n";
        return;
    }
    
 Doctor* temp = doctorsHead;
    while (temp != nullptr) {
        cout << "Doctor ID: " << temp->doctor_id 
             << ", Name: " << temp->name 
             << ", Specialization: " << temp->specialization << "\n";
        temp = temp->next;
    }
}

// Displaying Appointments
void displayAppointments() {
    if (appointmentsHead == nullptr) {
        cout << "No appointments registered yet.\n";
        return;
    }
    
    Appointment* temp = appointmentsHead;
    while (temp != nullptr) {
        cout << "Appointment ID: " << temp->appointment_id 
             << ", Patient ID: " << temp->patient_id 
             << ", Doctor ID: " << temp->doctor_id 
             << ", Date: " << temp->appointment_date << "\n";
        temp = temp->next;
    }
}

void cleanupMemory() {
    while (patientsHead != nullptr) {
        Patient* temp = patientsHead;
        patientsHead = patientsHead->next;
        delete temp;
    }
    while (doctorsHead != nullptr) {
        Doctor* temp = doctorsHead;
        doctorsHead = doctorsHead->next;
        delete temp;
    }
    while (appointmentsHead != nullptr) {
        Appointment* temp = appointmentsHead;
        appointmentsHead = appointmentsHead->next;
        delete temp;
    }
}

int main() {
    cout << "\n***************************************\n";
    cout << "   Ruhengeri Referral Hospital System\n";
    cout << "***************************************\n";
    int choice;
    do {
        cout << "\nMenu:\n";
        cout << "1. Register a Patient\n";
        cout << "2. Register a Doctor\n";
        cout << "3. Register an Appointment\n";
        cout << "4. Display Patients\n";
        cout << "5. Display Doctors\n";
        cout << "6. Display Appointments\n";
        cout << "7. Exit\n";
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: registerPatient(); break;
            case 2: registerDoctor(); break;
            case 3: registerAppointment(); break;
            case 4: displayPatients(); break;
            case 5: displayDoctors(); break;
            case 6: displayAppointments(); break;
            case 7: 
                cout << "Bye... \n";
                cleanupMemory();
                break;
            default: cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}