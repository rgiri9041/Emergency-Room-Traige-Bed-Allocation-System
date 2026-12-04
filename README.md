# Emergency Room Triage & Bed Allocation System
 


## 1. What the program does

This menu-driven C++ program manages fictional emergency-room patient cases. It registers patients, assigns triage priorities, searches patients, re-triages waiting patients, allocates beds, records treatment events, discharges patients, generates reports, saves and reloads data, and measures performance.

The program is an educational demonstration, not a clinical decision-making tool. Priority values are entered by the operator and must not be used to make real medical decisions.

## 2. Files and their purpose

- `src/main.cpp` – starts the program, loads saved records, displays menus, reads user input and calls the department functions.

- `include/PatientCase.h` – declares the abstract base class and three derived patient types.

- `src/PatientCase.cpp` – defines patient constructors, getters, validated setters, comparisons, display and polymorphic cloning.

- `include/DataStructures.tpp` – contains three custom template data structures: `LinkedList<T>`, `PriorityQueue<T>` and `HashTable<T>`.

- `include/EmergencyDepartment.h` – declares the hospital manager, bed/event records and its public operations.

- `src/EmergencyDepartment.cpp` – implements registration, searching, re-triage, bed allocation, discharge, reports, persistence, backup and benchmarks.

- `data/patients.csv` – saved patient records, created when the program saves.

- `data/treatments.csv` – saved treatment-event history, created when the program saves.

- `data/performance.log` – benchmark results, appended when the performance menu is used.


## 3. Menu guide

1. **Patient Records** – add a Standard, Urgent or Critical case; display all patients.
2. **Search / View** – search by unique case ID or full/partial name.
3. **Update / Re-triage** – change patient details or change a waiting patient's priority.
4. **Assign Next Bed** – assign an available bed to the highest-priority waiting patient.
5. **Discharge / Cancel** – discharge a patient and free the bed, or cancel a mistaken registration.
6. **Treatment Events** – add and display treatment notes.
7. **Reports** – summary counts, priority-ranked patients and available beds.
8. **Persistence** – save, reload, export backup and view status.
9. **Performance Benchmark** – measure hash-table insertion, search, deletion and a full hash-table traversal/report operation at several synthetic data sizes.
10. **Seed Demonstration Data** – add fictional records for a quick demonstration.
0. **Save and Exit** – save files and exit.

## 4. Object-oriented design

- **Encapsulation:** patient fields are private; public getters and validated setters are used.
- **Inheritance:** `StandardCase`, `UrgentCase` and `CriticalCase` derive from `PatientCase`.

- **Polymorphism:** the application stores derived objects through `shared_ptr<PatientCase>` and calls virtual `getCaseType()` / `display()` behavior.

- **Composition:** `EmergencyDepartment` owns/uses patient records, beds, a triage queue and treatment-event history.

- **Copy constructors:** the base `PatientCase` and each derived case have copy constructors. The linked-list template also has a deep-copy constructor and copy assignment operator.

- **Operator overloading:** `operator<<` displays a patient; `operator==` compares case IDs; `operator<` compares patient priority.

- **Templates/cascading templates:** custom `HashTable<T>`, `PriorityQueue<T>` and `LinkedList<T>` are templates. Examples include `HashTable<shared_ptr<PatientCase>>` and `LinkedList<TreatmentEvent>`.

- **Header guards:** each header/template file has an include guard.

## 5. Data structures and expected complexity

- Custom max-heap priority queue: insert and remove highest priority are `O(log n)`; peek is `O(1)`.
- Custom hash table: insert/search/delete are average `O(1)` with a good distribution, but can become `O(n)` with many collisions.
- Custom singly linked list: append is `O(n)` in this simple implementation; traversal is `O(n)`.

The patient name search and sorted ranking report are `O(n)` and `O(n log n)` respectively.

## 6. Persistence format

The application writes pipe-delimited text files (a simple CSV-like format):

`patients.csv`: `id|type|name|age|symptoms|priority|status|bed`  
`treatments.csv`: `case_id|date_time|description`

Do not enter the `|` character in names, symptoms or notes because it separates fields. The program loads files at startup and saves on normal exit. The Persistence submenu also supports manual save, reload and backup.

 

## 7. Important limitations and assumptions

- All records are fictional demonstration data.

- Triage priority is an operator-entered integer from 1 (lowest) to 5 (highest); this is not a medical scoring protocol.

- Ten beds are created by default. The bed count can be changed in the `EmergencyDepartment` constructor call in `main.cpp`.

- Text fields must not contain the pipe separator `|` because the persistence format uses it as a delimiter.

- The benchmark uses synthetic data and reports local elapsed times; results vary by computer and do not prove Big-O complexity by themselves.

- The benchmark traverses all stored values for its report measurement, so that operation is O(n). Insert, search and delete are average O(1) for a well-distributed hash table, but can degrade with collisions.

## 8. Portfolio evidence still to complete

The separate instruction PDF also requires two UML diagrams, a professional poster, a 10–15-slide PowerPoint, a YouTube presentation/demo and a LinkedIn post tagging Dr. Victor Govindaswamy. These should be created after the code is finalized and tested so that the diagrams, screenshots and performance results match the actual program. GitHub must show genuine development commits across at least four separate days; do not fabricate commit history or timing results.


## 9. UML Diagram

1. ![Organizational Chart](UML%20Diagram/OrganizationalChart.png)

## Be In Touch Through

LinkedIn Link: https://www.linkedin.com/in/raj-kumar-giri-348763192/

