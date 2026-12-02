#ifndef EMERGENCY_DEPARTMENT_H
#define EMERGENCY_DEPARTMENT_H

#include "PatientCase.h"
#include "DataStructures.tpp"
#include <memory>
#include <vector>
#include <string>

// A treatment event records one action taken for a patient.
struct TreatmentEvent {
    std::string caseId;
    std::string dateTime;
    std::string description;
    TreatmentEvent();
    TreatmentEvent(const std::string& id, const std::string& when, const std::string& what);
};

// Bed represents one hospital bed and whether it is currently occupied.
struct Bed {
    int id;
    bool occupied;
    std::string patientCaseId;
    explicit Bed(int bedNumber = 0);
};

// EmergencyDepartment composes the patient records, beds, triage queue and events.
class EmergencyDepartment {
private:
    HashTable<std::shared_ptr<PatientCase>> patients; // fast case-ID lookup
    PriorityQueue<std::shared_ptr<PatientCase>> triageQueue; // highest priority first
    LinkedList<TreatmentEvent> treatmentEvents; // chronological event history
    std::vector<Bed> beds;
    std::string dataFolder;

    // Rebuilds the waiting queue after a patient's priority or status changes.
    void rebuildTriageQueue();
    // Finds an available bed and marks it occupied; returns false if full.
    bool occupyBed(const std::shared_ptr<PatientCase>& patient);
    // Releases a patient's bed when the patient is discharged.
    void releaseBed(const std::shared_ptr<PatientCase>& patient);
    // Creates a readable timestamp for treatment and performance records.
    std::string currentDateTime() const;

public:
    explicit EmergencyDepartment(const std::string& folder = "data", int bedCount = 10);

    // Registers a patient after checking the unique ID and valid data.
    bool addPatient(const std::string& type, const std::string& id, const std::string& name,
                    int age, const std::string& symptoms, int priority);
    // Looks up a patient by unique case ID in the custom hash table.
    std::shared_ptr<PatientCase> searchPatient(const std::string& id) const;
    // Searches all patient records for a matching name (case-insensitive not required).
    void searchByName(const std::string& name) const;
    // Changes patient information through validated setters.
    bool updatePatient(const std::string& id, const std::string& name, int age,
                       const std::string& symptoms);
    // Changes triage priority and rebuilds the waiting priority queue.
    bool retriagePatient(const std::string& id, int newPriority);
    // Assigns the next available bed to the most urgent waiting patient.
    void assignNextBed();
    // Discharges a patient, frees their bed and records the event.
    bool dischargePatient(const std::string& id);
    // Cancels/removes a mistaken registration and releases any assigned bed.
    bool cancelPatient(const std::string& id);
    // Adds a treatment note to the linked-list history.
    bool addTreatment(const std::string& id, const std::string& description);

    // Displays all patients, including patients who have been discharged.
    void displayAllPatients() const;
    // Prints three useful hospital reports.
    void reports() const;
    // Prints the complete treatment-event history.
    void displayTreatmentHistory() const;

    // Saves patient and event records to CSV files.
    bool save() const;
    // Loads records from CSV files, replacing the current in-memory records.
    bool load();
    // Exports a second copy of the data as a backup.
    bool backup(const std::string& backupFolder) const;
    // Prints current record, bed and waiting-queue counts.
    void persistenceStatus() const;
    // Measures search, insertion, deletion and report traversal at different sizes.
    void runBenchmark() const;
    // Creates fictional records for a quick demonstration.
    void seedDemoData();
};

#endif
