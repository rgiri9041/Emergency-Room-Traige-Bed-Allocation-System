#include "EmergencyDepartment.h"
#include <iostream>
#include <limits>
#include <string>

// Reads an integer safely. Invalid text is cleared instead of crashing the menu.
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return value; }
        if (std::cin.eof()) return 0; // Treat end-of-input as the menu's save-and-exit option.
        std::cout << "Please enter a whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Reads a complete line so names and symptoms may contain spaces.
std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// Shows the patient registration submenu and collects a new patient record.
void recordsMenu(EmergencyDepartment& hospital) {
    std::cout << "\n--- Patient Records ---\n1. Add patient\n2. Display all patients\n3. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        std::string type = readLine("Case type (Standard/Urgent/Critical): ");
        std::string id = readLine("Unique case ID: ");
        std::string name = readLine("Patient name (fictional): ");
        int age = readInt("Age: ");
        std::string symptoms = readLine("Symptoms: ");
        int priority = readInt("Priority (1 low - 5 highest): ");
        try {
            if (hospital.addPatient(type, id, name, age, symptoms, priority))
                std::cout << "Patient registered successfully.\n";
            else std::cout << "Patient was not registered. Check the case ID.\n";
        } catch (const std::exception& e) { std::cout << "Input error: " << e.what() << '\n'; }
    } else if (choice == 2) hospital.displayAllPatients();
    else if (choice != 3) std::cout << "Invalid submenu choice.\n";
}

// Searches by case ID or by part of the patient's name.
void searchMenu(const EmergencyDepartment& hospital) {
    std::cout << "\n--- Search / View ---\n1. Search by case ID\n2. Search by name\n3. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        std::string id = readLine("Enter case ID: ");
        auto patient = hospital.searchPatient(id);
        if (patient) std::cout << *patient; else std::cout << "Patient not found.\n";
    } else if (choice == 2) hospital.searchByName(readLine("Enter full or partial name: "));
    else if (choice != 3) std::cout << "Invalid submenu choice.\n";
}

// Updates details or performs the distinctive emergency re-triage operation.
void updateMenu(EmergencyDepartment& hospital) {
    std::cout << "\n--- Update / Re-triage ---\n1. Update patient details\n2. Change triage priority\n3. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        std::string id = readLine("Case ID: ");
        std::string name = readLine("New name: ");
        int age = readInt("New age: ");
        std::string symptoms = readLine("New symptoms: ");
        try { std::cout << (hospital.updatePatient(id, name, age, symptoms) ? "Details updated.\n" : "Patient not found or already discharged.\n"); }
        catch (const std::exception& e) { std::cout << "Update error: " << e.what() << '\n'; }
    } else if (choice == 2) {
        std::string id = readLine("Case ID: ");
        int priority = readInt("New priority (1-5): ");
        try { std::cout << (hospital.retriagePatient(id, priority) ? "Priority updated; queue reordered.\n" : "Waiting patient not found.\n"); }
        catch (const std::exception& e) { std::cout << "Re-triage error: " << e.what() << '\n'; }
    } else if (choice != 3) std::cout << "Invalid submenu choice.\n";
}

// Discharges a treated patient or removes a mistaken registration.
void dischargeMenu(EmergencyDepartment& hospital) {
    std::cout << "\n--- Discharge / Cancel ---\n1. Discharge patient\n2. Cancel registration\n3. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        std::string id = readLine("Case ID: ");
        std::cout << (hospital.dischargePatient(id) ? "Patient discharged and bed released.\n" : "Patient not found or already discharged.\n");
    } else if (choice == 2) {
        std::string id = readLine("Case ID to cancel/remove: ");
        std::cout << (hospital.cancelPatient(id) ? "Registration cancelled and record removed.\n" : "Patient not found.\n");
    } else if (choice != 3) std::cout << "Invalid submenu choice.\n";
}

// Records a treatment note for a patient and displays the treatment history.
void treatmentMenu(EmergencyDepartment& hospital) {
    std::cout << "\n--- Treatment Events ---\n1. Add treatment note\n2. View treatment history\n3. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        std::string id = readLine("Case ID: ");
        std::string note = readLine("Treatment note: ");
        try { std::cout << (hospital.addTreatment(id, note) ? "Treatment event recorded.\n" : "Patient not found or discharged.\n"); }
        catch (const std::exception& e) { std::cout << "Treatment error: " << e.what() << '\n'; }
    } else if (choice == 2) hospital.displayTreatmentHistory();
    else if (choice != 3) std::cout << "Invalid submenu choice.\n";
}

// Controls manual save, reload, backup and current persistence information.
void persistenceMenu(EmergencyDepartment& hospital) {
    std::cout << "\n--- Persistence ---\n1. Save\n2. Load / Reload\n3. Export backup\n4. Status\n5. Back\n";
    int choice = readInt("Choose: ");
    if (choice == 1) std::cout << (hospital.save() ? "Data saved.\n" : "Save failed.\n");
    else if (choice == 2) hospital.load();
    else if (choice == 3) std::cout << (hospital.backup("backup") ? "Backup created in backup folder.\n" : "Backup failed.\n");
    else if (choice == 4) hospital.persistenceStatus();
    else if (choice != 5) std::cout << "Invalid submenu choice.\n";
}

int main() {
    EmergencyDepartment hospital("data", 15); // create department with fifteen beds
    hospital.load();                         // restore saved patients when the app starts

    bool running = true;
    while (running) {
        std::cout << "\n===================================================\n"
                  << " EMERGENCY ROOM TRIAGE & BED ALLOCATION SYSTEM\n"
                  << "====================================================\n"
                  << "1. Patient Records\n2. Search / View\n3. Update / Re-triage\n"
                  << "4. Assign Next Bed\n5. Discharge / Cancel\n6. Treatment Events\n"
                  << "7. Reports\n8. Persistence\n9. Performance Benchmark\n"
                  << "10. Seed Demonstration Data\n0. Save and Exit\n";
        int choice = readInt("Select an option: ");
        try {
            switch (choice) {
                case 1: recordsMenu(hospital); break;
                case 2: searchMenu(hospital); break;
                case 3: updateMenu(hospital); break;
                case 4: hospital.assignNextBed(); break;
                case 5: dischargeMenu(hospital); break;
                case 6: treatmentMenu(hospital); break;
                case 7: hospital.reports(); break;
                case 8: persistenceMenu(hospital); break;
                case 9: hospital.runBenchmark(); break;
                case 10: hospital.seedDemoData(); break;
                case 0:
                    if (hospital.save()) std::cout << "Data saved. Thank you!\n";
                    else std::cout << "Warning: data could not be saved.\n";
                    running = false;
                    break;
                default: std::cout << "Invalid menu option. Please choose again.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "The operation could not be completed: " << e.what() << '\n';
        }
    }
    return 0; // automatic objects clean up their owned resources
}
