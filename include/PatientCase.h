#ifndef PATIENT_CASE_H
#define PATIENT_CASE_H

#include <iostream>
#include <string>

// The base class stores information shared by every emergency patient.
// It is abstract because the application must create a Standard, Urgent,
// or Critical case rather than a generic PatientCase object.
class PatientCase {
private:
    std::string caseId;
    std::string patientName;
    int age;
    std::string symptoms;
    int priority;                 // 1 = lowest, 5 = highest
    std::string status;           // Waiting, In Treatment, Discharged
    int bedId;                    // 0 means no bed assigned

public:
    // Default constructor creates a safe, empty patient object.
    PatientCase();

    // Parameterized constructor initializes all patient details.
    PatientCase(const std::string& id, const std::string& name, int patientAge,
                const std::string& patientSymptoms, int patientPriority);

    // Copy constructor copies all patient values into a new object.
    PatientCase(const PatientCase& other);

    // Virtual destructor makes deletion through a base-class pointer safe.
    virtual ~PatientCase() = default;

    // Pure virtual functions make this an abstract base class.
    virtual std::string getCaseType() const = 0;
    virtual PatientCase* clone() const = 0;

    // Getters return information without allowing direct access to private data.
    const std::string& getCaseId() const;
    const std::string& getName() const;
    int getAge() const;
    const std::string& getSymptoms() const;
    int getPriority() const;
    const std::string& getStatus() const;
    int getBedId() const;

    // Setters validate values before changing patient information.
    void setName(const std::string& name);
    void setAge(int patientAge);
    void setSymptoms(const std::string& patientSymptoms);
    void setPriority(int patientPriority);
    void setStatus(const std::string& newStatus);
    void setBedId(int newBedId);

    // Comparison operators support duplicate checking and priority ordering.
    bool operator==(const PatientCase& other) const;
    bool operator<(const PatientCase& other) const;

    // Virtual display method prints common patient details.
    virtual void display(std::ostream& out) const;
};

// Each derived class supplies its own case type and cloning behavior.
class StandardCase : public PatientCase {
public:
    StandardCase();
    StandardCase(const std::string& id, const std::string& name, int age,
                 const std::string& symptoms, int priority = 2);
    StandardCase(const StandardCase& other);
    std::string getCaseType() const override;
    PatientCase* clone() const override;
};

class UrgentCase : public PatientCase {
public:
    UrgentCase();
    UrgentCase(const std::string& id, const std::string& name, int age,
               const std::string& symptoms, int priority = 4);
    UrgentCase(const UrgentCase& other);
    std::string getCaseType() const override;
    PatientCase* clone() const override;
};

class CriticalCase : public PatientCase {
public:
    CriticalCase();
    CriticalCase(const std::string& id, const std::string& name, int age,
                 const std::string& symptoms, int priority = 5);
    CriticalCase(const CriticalCase& other);
    std::string getCaseType() const override;
    PatientCase* clone() const override;
};

// Output operator delegates to the virtual display function (polymorphism).
std::ostream& operator<<(std::ostream& out, const PatientCase& patient);

#endif
