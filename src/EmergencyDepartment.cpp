#include "EmergencyDepartment.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <cerrno>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif

namespace {
bool pathExists(const std::string& path) {
#ifdef _WIN32
    return _access(path.c_str(), 0) == 0;
#else
    return access(path.c_str(), F_OK) == 0;
#endif
}

void createDirectory(const std::string& path) {
#ifdef _WIN32
    const int result = _mkdir(path.c_str());
#else
    const int result = mkdir(path.c_str(), 0777);
#endif
    if (result != 0 && errno != EEXIST)
        throw std::runtime_error("Could not create directory: " + path);
}

void copyFile(const std::string& source, const std::string& destination) {
    std::ifstream input(source.c_str(), std::ios::binary);
    if (!input) throw std::runtime_error("Could not open source file: " + source);
    std::ofstream output(destination.c_str(), std::ios::binary | std::ios::trunc);
    if (!output) throw std::runtime_error("Could not open destination file: " + destination);
    output << input.rdbuf();
    if (!output) throw std::runtime_error("Could not copy file to: " + destination);
}
}

TreatmentEvent::TreatmentEvent() : caseId(""), dateTime(""), description("") {}
TreatmentEvent::TreatmentEvent(const std::string& id, const std::string& when, const std::string& what)
    : caseId(id), dateTime(when), description(what) {}
Bed::Bed(int bedNumber) : id(bedNumber), occupied(false), patientCaseId("") {}

// Constructor creates the requested number of beds and installs the triage rule.
EmergencyDepartment::EmergencyDepartment(const std::string& folder, int bedCount)
    : patients(211),
      triageQueue([](const std::shared_ptr<PatientCase>& a, const std::shared_ptr<PatientCase>& b) {
          if (a->getPriority() != b->getPriority()) return a->getPriority() > b->getPriority();
          return a->getCaseId() < b->getCaseId();
      }), dataFolder(folder) {
    if (bedCount < 1) bedCount = 1;
    for (int i = 1; i <= bedCount; ++i) beds.emplace_back(i);
    if (!pathExists(dataFolder)) createDirectory(dataFolder);
}

std::string EmergencyDepartment::currentDateTime() const {
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
    const std::tm* localTime = std::localtime(&time);
    if (localTime) local = *localTime;
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

bool EmergencyDepartment::addPatient(const std::string& type, const std::string& id,
                                     const std::string& name, int age,
                                     const std::string& symptoms, int priority) {
    if (patients.find(id)) { std::cout << "That case ID already exists.\n"; return false; }
    std::shared_ptr<PatientCase> patient;
    if (type == "Standard") patient = std::make_shared<StandardCase>(id, name, age, symptoms, priority);
    else if (type == "Urgent") patient = std::make_shared<UrgentCase>(id, name, age, symptoms, priority);
    else if (type == "Critical") patient = std::make_shared<CriticalCase>(id, name, age, symptoms, priority);
    else throw std::invalid_argument("Case type must be Standard, Urgent or Critical.");
    if (!patients.insert(id, patient)) return false;
    triageQueue.push(patient);
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), "Patient registered"));
    return true;
}

std::shared_ptr<PatientCase> EmergencyDepartment::searchPatient(const std::string& id) const {
    const auto* found = patients.find(id);
    return found ? *found : nullptr;
}

void EmergencyDepartment::searchByName(const std::string& name) const {
    bool found = false;
    patients.forEach([&](const std::string&, const std::shared_ptr<PatientCase>& p) {
        if (p->getName().find(name) != std::string::npos) { std::cout << *p; found = true; }
    });
    if (!found) std::cout << "No patient matched that name.\n";
}

bool EmergencyDepartment::updatePatient(const std::string& id, const std::string& name,
                                        int age, const std::string& symptoms) {
    auto patient = searchPatient(id);
    if (!patient || patient->getStatus() == "Discharged") return false;
    patient->setName(name); patient->setAge(age); patient->setSymptoms(symptoms);
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), "Patient details updated"));
    return true;
}

void EmergencyDepartment::rebuildTriageQueue() {
    triageQueue.clear();
    patients.forEach([&](const std::string&, const std::shared_ptr<PatientCase>& p) {
        if (p->getStatus() == "Waiting") triageQueue.push(p);
    });
}

bool EmergencyDepartment::retriagePatient(const std::string& id, int newPriority) {
    auto patient = searchPatient(id);
    if (!patient || patient->getStatus() != "Waiting") return false;
    patient->setPriority(newPriority);
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), "Triage priority changed to " + std::to_string(newPriority)));
    rebuildTriageQueue();
    return true;
}

bool EmergencyDepartment::occupyBed(const std::shared_ptr<PatientCase>& patient) {
    for (auto& bed : beds) if (!bed.occupied) {
        bed.occupied = true; bed.patientCaseId = patient->getCaseId();
        patient->setBedId(bed.id); patient->setStatus("In Treatment");
        treatmentEvents.pushBack(TreatmentEvent(patient->getCaseId(), currentDateTime(), "Assigned bed " + std::to_string(bed.id)));
        return true;
    }
    return false;
}

void EmergencyDepartment::releaseBed(const std::shared_ptr<PatientCase>& patient) {
    for (auto& bed : beds) if (bed.occupied && bed.patientCaseId == patient->getCaseId()) {
        bed.occupied = false; bed.patientCaseId.clear(); break;
    }
    patient->setBedId(0);
}

void EmergencyDepartment::assignNextBed() {
    rebuildTriageQueue();
    if (triageQueue.empty()) { std::cout << "There are no waiting patients.\n"; return; }
    if (std::none_of(beds.begin(), beds.end(), [](const Bed& b) { return !b.occupied; })) {
        std::cout << "All beds are occupied. No bed was assigned.\n"; return;
    }
    auto patient = triageQueue.pop();
    if (occupyBed(patient)) std::cout << "Bed assigned to " << patient->getName() << " (case " << patient->getCaseId() << ").\n";
}

bool EmergencyDepartment::dischargePatient(const std::string& id) {
    auto patient = searchPatient(id);
    if (!patient || patient->getStatus() == "Discharged") return false;
    releaseBed(patient); patient->setStatus("Discharged");
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), "Patient discharged"));
    rebuildTriageQueue();
    return true;
}

bool EmergencyDepartment::cancelPatient(const std::string& id) {
    auto patient = searchPatient(id);
    if (!patient) return false;
    releaseBed(patient);
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), "Registration cancelled and record removed"));
    patients.erase(id);
    rebuildTriageQueue();
    return true;
}

bool EmergencyDepartment::addTreatment(const std::string& id, const std::string& description) {
    auto patient = searchPatient(id);
    if (!patient || patient->getStatus() == "Discharged") return false;
    if (description.empty()) throw std::invalid_argument("Treatment description cannot be empty.");
    treatmentEvents.pushBack(TreatmentEvent(id, currentDateTime(), description));
    return true;
}

void EmergencyDepartment::displayAllPatients() const {
    if (patients.size() == 0) { std::cout << "No patient records found.\n"; return; }
    patients.forEach([](const std::string&, const std::shared_ptr<PatientCase>& p) { std::cout << *p << "-----------------------------\n"; });
}

void EmergencyDepartment::reports() const {
    int waiting = 0, inTreatment = 0, discharged = 0, occupied = 0;
    std::vector<std::shared_ptr<PatientCase>> ranked;
    patients.forEach([&](const std::string&, const std::shared_ptr<PatientCase>& p) {
        ranked.push_back(p);
        if (p->getStatus() == "Waiting") ++waiting;
        else if (p->getStatus() == "In Treatment") ++inTreatment;
        else ++discharged;
    });
    for (const auto& b : beds) if (b.occupied) ++occupied;
    std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
        if (a->getPriority() != b->getPriority()) return a->getPriority() > b->getPriority();
        return a->getCaseId() < b->getCaseId();
    });
    std::cout << "\n--- Emergency Department Summary ---\n"
              << "Total registered: " << patients.size() << "\nWaiting: " << waiting
              << "\nIn treatment: " << inTreatment << "\nDischarged: " << discharged
              << "\nBeds occupied: " << occupied << "/" << beds.size() << "\n";
    std::cout << "\n--- Priority-ranked patient report ---\n";
    for (const auto& p : ranked) std::cout << p->getCaseId() << " | " << p->getName()
        << " | priority " << p->getPriority() << " | " << p->getStatus() << '\n';
    std::cout << "\n--- Available beds ---\n";
    for (const auto& b : beds) if (!b.occupied) std::cout << "Bed " << b.id << " is available\n";
}

void EmergencyDepartment::displayTreatmentHistory() const {
    if (treatmentEvents.size() == 0) { std::cout << "No treatment events recorded.\n"; return; }
    treatmentEvents.forEach([](const TreatmentEvent& e) {
        std::cout << e.dateTime << " | Case " << e.caseId << " | " << e.description << '\n';
    });
}

bool EmergencyDepartment::save() const {
    try {
        std::ofstream patientFile(dataFolder + "/patients.csv");
        if (!patientFile) throw std::runtime_error("Could not open patients.csv for writing.");
        patientFile << "id|type|name|age|symptoms|priority|status|bed\n";
        patients.forEach([&](const std::string&, const std::shared_ptr<PatientCase>& p) {
            patientFile << p->getCaseId() << '|' << p->getCaseType() << '|' << p->getName() << '|'
                        << p->getAge() << '|' << p->getSymptoms() << '|' << p->getPriority() << '|'
                        << p->getStatus() << '|' << p->getBedId() << '\n';
        });
        patientFile.close();
        std::ofstream eventFile(dataFolder + "/treatments.csv");
        if (!eventFile) throw std::runtime_error("Could not open treatments.csv for writing.");
        eventFile << "case_id|date_time|description\n";
        treatmentEvents.forEach([&](const TreatmentEvent& e) {
            eventFile << e.caseId << '|' << e.dateTime << '|' << e.description << '\n';
        });
        return true;
    } catch (const std::exception& error) {
        std::cerr << "Save error: " << error.what() << '\n'; return false;
    }
}

bool EmergencyDepartment::load() {
    std::ifstream patientFile(dataFolder + "/patients.csv");
    if (!patientFile) { std::cout << "No saved patient file found. Starting with an empty system.\n"; return false; }
    patients = HashTable<std::shared_ptr<PatientCase>>(211);
    treatmentEvents.clearAll();
    for (auto& bed : beds) { bed.occupied = false; bed.patientCaseId.clear(); }
    std::string line; std::getline(patientFile, line); // skip CSV heading
    try {
        while (std::getline(patientFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line); std::string id, type, name, ageText, symptoms, priorityText, status, bedText;
            std::getline(ss, id, '|'); std::getline(ss, type, '|'); std::getline(ss, name, '|');
            std::getline(ss, ageText, '|'); std::getline(ss, symptoms, '|'); std::getline(ss, priorityText, '|');
            std::getline(ss, status, '|'); std::getline(ss, bedText, '|');
            int age = std::stoi(ageText), priority = std::stoi(priorityText), bedId = std::stoi(bedText);
            std::shared_ptr<PatientCase> p;
            if (type == "Standard") p = std::make_shared<StandardCase>(id, name, age, symptoms, priority);
            else if (type == "Urgent") p = std::make_shared<UrgentCase>(id, name, age, symptoms, priority);
            else if (type == "Critical") p = std::make_shared<CriticalCase>(id, name, age, symptoms, priority);
            else continue;
            p->setStatus(status); p->setBedId(bedId); patients.insert(id, p);
            if (status == "In Treatment" && bedId > 0 && static_cast<std::size_t>(bedId) <= beds.size()) {
                beds[bedId - 1].occupied = true; beds[bedId - 1].patientCaseId = id;
            }
        }
        patientFile.close();
        std::ifstream eventFile(dataFolder + "/treatments.csv");
        if (eventFile) {
            std::getline(eventFile, line);
            while (std::getline(eventFile, line)) {
                std::stringstream ss(line); std::string id, when, what;
                std::getline(ss, id, '|'); std::getline(ss, when, '|'); std::getline(ss, what);
                treatmentEvents.pushBack(TreatmentEvent(id, when, what));
            }
        }
        rebuildTriageQueue();
        std::cout << "Loaded " << patients.size() << " patient record(s).\n";
        return true;
    } catch (const std::exception& error) {
        std::cerr << "Load/parse error: " << error.what() << '\n'; return false;
    }
}

bool EmergencyDepartment::backup(const std::string& backupFolder) const {
    try {
        if (!pathExists(backupFolder)) createDirectory(backupFolder);
        if (pathExists(dataFolder + "/patients.csv"))
            copyFile(dataFolder + "/patients.csv", backupFolder + "/patients_backup.csv");
        if (pathExists(dataFolder + "/treatments.csv"))
            copyFile(dataFolder + "/treatments.csv", backupFolder + "/treatments_backup.csv");
        return true;
    } catch (const std::exception& e) { std::cerr << "Backup error: " << e.what() << '\n'; return false; }
}

void EmergencyDepartment::persistenceStatus() const {
    std::cout << "Data folder: " << dataFolder << "\nPatient records in memory: " << patients.size()
              << "\nBeds: " << beds.size() << "\nTreatment events: " << treatmentEvents.size() << '\n';
}

void EmergencyDepartment::runBenchmark() const {
    std::ofstream log(dataFolder + "/performance.log", std::ios::app);
    if (!log) { std::cout << "Could not open performance log.\n"; return; }
    log << "\nBenchmark run: " << currentDateTime() << '\n';
    std::cout << "\nBenchmark results (synthetic records; elapsed microseconds):\n";
    for (int n : {100, 500, 1000, 5000}) {
        HashTable<int> testTable(static_cast<std::size_t>(n * 2 + 1));
        auto startInsert = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) testTable.insert("CASE" + std::to_string(i), i);
        auto endInsert = std::chrono::steady_clock::now();
        auto startSearch = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) (void)testTable.find("CASE" + std::to_string(i));
        auto endSearch = std::chrono::steady_clock::now();
        auto startDelete = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) testTable.erase("CASE" + std::to_string(i));
        auto endDelete = std::chrono::steady_clock::now();
        auto startReport = std::chrono::steady_clock::now();
        volatile long long reportTotal = 0;
        testTable.forEach([&](const std::string&, int value) { reportTotal += value; });
        (void)reportTotal;
        auto endReport = std::chrono::steady_clock::now();
        auto insertUs = std::chrono::duration_cast<std::chrono::microseconds>(endInsert - startInsert).count();
        auto searchUs = std::chrono::duration_cast<std::chrono::microseconds>(endSearch - startSearch).count();
        auto deleteUs = std::chrono::duration_cast<std::chrono::microseconds>(endDelete - startDelete).count();
        auto reportUs = std::chrono::duration_cast<std::chrono::microseconds>(endReport - startReport).count();
        std::cout << "N=" << n << " | insert=" << insertUs << " | search=" << searchUs
                  << " | delete=" << deleteUs << " | count-report=" << reportUs << "\n";
        log << "N=" << n << " insert_us=" << insertUs << " search_us=" << searchUs
            << " delete_us=" << deleteUs << " traversal_report_us=" << reportUs
            << " interpretation=hash insert/search/delete are average O(1) subject to collisions; full traversal is O(n)\n";
    }
    std::cout << "Results appended to " << dataFolder << "/performance.log\n";
}

void EmergencyDepartment::seedDemoData() {
    const struct Demo { const char* type; const char* id; const char* name; int age; const char* symptoms; int priority; } demo[] = {
        {"Standard", "ER1001", "Alex Morgan", 24, "Minor ankle injury", 2},
        {"Urgent", "ER1002", "Taylor Smith", 41, "Deep cut requiring assessment", 4},
        {"Critical", "ER1003", "Jordan Lee", 56, "Severe breathing difficulty", 5},
        {"Standard", "ER1004", "Casey Brown", 19, "High fever", 2},
        {"Urgent", "ER1005", "Riley Davis", 67, "Possible fracture", 4}
    };
    int added = 0;
    for (const auto& d : demo) if (!patients.find(d.id)) {
        addPatient(d.type, d.id, d.name, d.age, d.symptoms, d.priority); ++added;
    }
    std::cout << added << " synthetic patient(s) added.\n";
}
