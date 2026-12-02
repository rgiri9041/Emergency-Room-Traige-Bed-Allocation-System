#include "PatientCase.h"
#include <stdexcept>

PatientCase::PatientCase() : caseId(""), patientName(""), age(0), symptoms(""),
                             priority(1), status("Waiting"), bedId(0) {}

PatientCase::PatientCase(const std::string& id, const std::string& name, int patientAge,
                         const std::string& patientSymptoms, int patientPriority)
    : caseId(id), patientName(name), age(patientAge), symptoms(patientSymptoms),
      priority(patientPriority), status("Waiting"), bedId(0) {
    if (id.empty()) throw std::invalid_argument("Case ID cannot be empty.");
    setName(name);
    setAge(patientAge);
    setSymptoms(patientSymptoms);
    setPriority(patientPriority);
}

PatientCase::PatientCase(const PatientCase& other)
    : caseId(other.caseId), patientName(other.patientName), age(other.age),
      symptoms(other.symptoms), priority(other.priority), status(other.status), bedId(other.bedId) {}

const std::string& PatientCase::getCaseId() const { return caseId; }
const std::string& PatientCase::getName() const { return patientName; }
int PatientCase::getAge() const { return age; }
const std::string& PatientCase::getSymptoms() const { return symptoms; }
int PatientCase::getPriority() const { return priority; }
const std::string& PatientCase::getStatus() const { return status; }
int PatientCase::getBedId() const { return bedId; }

void PatientCase::setName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("Name cannot be empty.");
    patientName = name;
}
void PatientCase::setAge(int patientAge) {
    if (patientAge < 0 || patientAge > 120) throw std::invalid_argument("Age must be between 0 and 120.");
    age = patientAge;
}
void PatientCase::setSymptoms(const std::string& patientSymptoms) {
    if (patientSymptoms.empty()) throw std::invalid_argument("Symptoms cannot be empty.");
    symptoms = patientSymptoms;
}
void PatientCase::setPriority(int patientPriority) {
    if (patientPriority < 1 || patientPriority > 5) throw std::invalid_argument("Priority must be from 1 to 5.");
    priority = patientPriority;
}
void PatientCase::setStatus(const std::string& newStatus) {
    if (newStatus != "Waiting" && newStatus != "In Treatment" && newStatus != "Discharged")
        throw std::invalid_argument("Invalid patient status.");
    status = newStatus;
}
void PatientCase::setBedId(int newBedId) {
    if (newBedId < 0) throw std::invalid_argument("Bed ID cannot be negative.");
    bedId = newBedId;
}

bool PatientCase::operator==(const PatientCase& other) const { return caseId == other.caseId; }
bool PatientCase::operator<(const PatientCase& other) const {
    if (priority != other.priority) return priority < other.priority;
    return caseId > other.caseId; // for equal priority, earlier/smaller ID wins consistently
}

void PatientCase::display(std::ostream& out) const {
    out << "Case ID: " << caseId << " | Name: " << patientName << " | Age: " << age
        << " | Type: " << getCaseType() << " | Priority: " << priority
        << " | Status: " << status << " | Bed: ";
    if (bedId == 0) out << "Not assigned"; else out << bedId;
    out << "\nSymptoms: " << symptoms << '\n';
}

StandardCase::StandardCase() : PatientCase() {}
StandardCase::StandardCase(const std::string& id, const std::string& name, int age,
                           const std::string& symptoms, int priority)
    : PatientCase(id, name, age, symptoms, priority) {}
StandardCase::StandardCase(const StandardCase& other) : PatientCase(other) {}
std::string StandardCase::getCaseType() const { return "Standard"; }
PatientCase* StandardCase::clone() const { return new StandardCase(*this); }

UrgentCase::UrgentCase() : PatientCase() {}
UrgentCase::UrgentCase(const std::string& id, const std::string& name, int age,
                       const std::string& symptoms, int priority)
    : PatientCase(id, name, age, symptoms, priority) {}
UrgentCase::UrgentCase(const UrgentCase& other) : PatientCase(other) {}
std::string UrgentCase::getCaseType() const { return "Urgent"; }
PatientCase* UrgentCase::clone() const { return new UrgentCase(*this); }

CriticalCase::CriticalCase() : PatientCase() {}
CriticalCase::CriticalCase(const std::string& id, const std::string& name, int age,
                           const std::string& symptoms, int priority)
    : PatientCase(id, name, age, symptoms, priority) {}
CriticalCase::CriticalCase(const CriticalCase& other) : PatientCase(other) {}
std::string CriticalCase::getCaseType() const { return "Critical"; }
PatientCase* CriticalCase::clone() const { return new CriticalCase(*this); }

std::ostream& operator<<(std::ostream& out, const PatientCase& patient) {
    patient.display(out);
    return out;
}
