#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Patient Class
class Patient {
private:
    int id;
    string name;
    int age;
    string disease;
    string doctor;
    double bill;
    
public:
    Patient() : id(0), name(""), age(0), disease(""), doctor(""), bill(0.0) {}
    
    Patient(int pid, string pname, int page, string pdisease, string pdoctor, double pbill) {
        id = pid;
        name = pname;
        age = page;
        disease = pdisease;
        doctor = pdoctor;
        bill = pbill;
    }
    
    // Getters
    int getId() { return id; }
    string getName() { return name; }
    int getAge() { return age; }
    string getDisease() { return disease; }
    string getDoctor() { return doctor; }
    double getBill() { return bill; }
    
    // Setters
    void setBill(double b) { bill = b; }
    
    // Display patient info
    void display() {
        cout << left << setw(10) << id 
             << setw(20) << name 
             << setw(10) << age 
             << setw(20) << disease 
             << setw(20) << doctor 
             << setw(10) << "$" << bill << endl;
    }
    
    // Save to file
    void saveToFile(ofstream &out) {
        out << id << "," << name << "," << age << "," 
            << disease << "," << doctor << "," << bill << endl;
    }
};

// Hospital Management System Class
class HospitalSystem {
private:
    vector<Patient> patients;
    int nextId;
    
public:
    HospitalSystem() {
        nextId = 1;
        loadFromFile();
    }
    
    // Add new patient
    void addPatient() {
        string name, disease, doctor;
        int age;
        double bill;
        
        cout << "\n=== ADD NEW PATIENT ===\n";
        cout << "Enter Patient Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Disease: ";
        cin.ignore();
        getline(cin, disease);
        cout << "Enter Doctor Name: ";
        getline(cin, doctor);
        cout << "Enter Bill Amount: $";
        cin >> bill;
        
        Patient newPatient(nextId++, name, age, disease, doctor, bill);
        patients.push_back(newPatient);
        
        cout << "\n✅ Patient added successfully! Patient ID: " << nextId-1 << endl;
        saveToFile();
    }
    
    // Display all patients
    void displayAllPatients() {
        if(patients.empty()) {
            cout << "\n📭 No patients in the system.\n";
            return;
        }
        
        cout << "\n=== ALL PATIENTS ===\n";
        cout << left << setw(10) << "ID" 
             << setw(20) << "Name" 
             << setw(10) << "Age" 
             << setw(20) << "Disease" 
             << setw(20) << "Doctor" 
             << setw(10) << "Bill" << endl;
        cout << string(90, '-') << endl;
        
        for(auto &patient : patients) {
            patient.display();
        }
    }
    
    // Search patient by ID
    void searchPatient() {
        int id;
        cout << "\nEnter Patient ID to search: ";
        cin >> id;
        
        for(auto &patient : patients) {
            if(patient.getId() == id) {
                cout << "\n✅ Patient Found:\n";
                cout << string(50, '=') << endl;
                cout << "ID: " << patient.getId() << endl;
                cout << "Name: " << patient.getName() << endl;
                cout << "Age: " << patient.getAge() << endl;
                cout << "Disease: " << patient.getDisease() << endl;
                cout << "Doctor: " << patient.getDoctor() << endl;
                cout << "Bill: $" << patient.getBill() << endl;
                return;
            }
        }
        cout << "\n❌ Patient with ID " << id << " not found.\n";
    }
    
    // Update patient bill
    void updateBill() {
        int id;
        double newBill;
        
        cout << "\nEnter Patient ID to update bill: ";
        cin >> id;
        
        for(auto &patient : patients) {
            if(patient.getId() == id) {
                cout << "Current Bill: $" << patient.getBill() << endl;
                cout << "Enter New Bill Amount: $";
                cin >> newBill;
                patient.setBill(newBill);
                cout << "\n✅ Bill updated successfully!\n";
                saveToFile();
                return;
            }
        }
        cout << "\n❌ Patient with ID " << id << " not found.\n";
    }
    
    // Delete patient
    void deletePatient() {
        int id;
        cout << "\nEnter Patient ID to delete: ";
        cin >> id;
        
        for(auto it = patients.begin(); it != patients.end(); ++it) {
            if(it->getId() == id) {
                patients.erase(it);
                cout << "\n✅ Patient deleted successfully!\n";
                saveToFile();
                return;
            }
        }
        cout << "\n❌ Patient with ID " << id << " not found.\n";
    }
    
    // Appointment scheduling
    void scheduleAppointment() {
        int id;
        string date, time;
        
        cout << "\n=== SCHEDULE APPOINTMENT ===\n";
        cout << "Enter Patient ID: ";
        cin >> id;
        
        for(auto &patient : patients) {
            if(patient.getId() == id) {
                cout << "Patient: " << patient.getName() << endl;
                cout << "Doctor: " << patient.getDoctor() << endl;
                cout << "Enter Appointment Date (DD/MM/YYYY): ";
                cin.ignore();
                getline(cin, date);
                cout << "Enter Appointment Time: ";
                getline(cin, time);
                
                // Save appointment to file
                ofstream appointFile("appointments.txt", ios::app);
                appointFile << id << "," << patient.getName() << "," 
                           << patient.getDoctor() << "," << date << "," << time << endl;
                appointFile.close();
                
                cout << "\n✅ Appointment scheduled for " << date << " at " << time << endl;
                return;
            }
        }
        cout << "\n❌ Patient not found!\n";
    }
    
    // Generate bill report
    void generateBillReport() {
        double totalRevenue = 0;
        int patientCount = patients.size();
        
        cout << "\n=== BILLING REPORT ===\n";
        cout << "Total Patients: " << patientCount << endl;
        
        for(auto &patient : patients) {
            totalRevenue += patient.getBill();
        }
        
        cout << "Total Revenue: $" << totalRevenue << endl;
        cout << "Average Bill: $" << (patientCount > 0 ? totalRevenue/patientCount : 0) << endl;
        cout << string(30, '=') << endl;
    }
    
    // Save to file
    void saveToFile() {
        ofstream outFile("patients.txt");
        for(auto &patient : patients) {
            patient.saveToFile(outFile);
        }
        outFile.close();
    }
    
    // Load from file
    void loadFromFile() {
        ifstream inFile("patients.txt");
        if(!inFile) return;
        
        string line;
        while(getline(inFile, line)) {
            size_t pos = 0;
            vector<string> tokens;
            
            while((pos = line.find(',')) != string::npos) {
                tokens.push_back(line.substr(0, pos));
                line.erase(0, pos + 1);
            }
            tokens.push_back(line);
            
            if(tokens.size() == 6) {
                int id = stoi(tokens[0]);
                string name = tokens[1];
                int age = stoi(tokens[2]);
                string disease = tokens[3];
                string doctor = tokens[4];
                double bill = stod(tokens[5]);
                
                Patient p(id, name, age, disease, doctor, bill);
                patients.push_back(p);
                if(id >= nextId) nextId = id + 1;
            }
        }
        inFile.close();
    }
    
    // Main menu
    void menu() {
        int choice;
        do {
            cout << "\n🏥 HOSPITAL MANAGEMENT SYSTEM 🏥\n";
            cout << string(40, '=') << endl;
            cout << "1. ➕ Add New Patient\n";
            cout << "2. 📋 View All Patients\n";
            cout << "3. 🔍 Search Patient\n";
            cout << "4. 💰 Update Bill\n";
            cout << "5. ❌ Delete Patient\n";
            cout << "6. 📅 Schedule Appointment\n";
            cout << "7. 📊 Generate Bill Report\n";
            cout << "8. 🚪 Exit\n";
            cout << string(40, '=') << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: addPatient(); break;
                case 2: displayAllPatients(); break;
                case 3: searchPatient(); break;
                case 4: updateBill(); break;
                case 5: deletePatient(); break;
                case 6: scheduleAppointment(); break;
                case 7: generateBillReport(); break;
                case 8: cout << "\n👋 Thank you for using Hospital System!\n"; break;
                default: cout << "\n❌ Invalid choice! Try again.\n";
            }
        } while(choice != 8);
    }
};

// Main function
int main() {
    HospitalSystem hospital;
    hospital.menu();
    return 0;
}
