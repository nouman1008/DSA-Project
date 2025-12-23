#include <iostream> 
#include <string> 
using namespace std; 

struct Patient { 
int id; 
string name; 
int age; 
string gender; 
string history[10]; 
int top; 
bool inQueue; 
Patient* next; 
}; 
Patient* head = NULL; 
int nextPatientID = 1; 
 
struct Doctor { 
int id; 
string name; 
string spec; 
}; 
Doctor doctors[10]; 
int doctorCount = 0; 
int nextDoctorID = 1; 
 
int queue[20]; 
int frontQ = 0, rearQ = 0; 

void addHistory(Patient* p, string rec) { 
if (p->top < 9) p->history[++p->top] = rec; 
else cout << "History full.\n"; 
} 
void showHistory(Patient* p) { 
if (p->top == -1) { cout << "No history.\n"; return; } 
for (int i = p->top; i >= 0; i--) cout << p->history[i] << "\n"; 
} 
 
Patient* findPatient(int id) { 
Patient* temp = head; 
while (temp) { 
if (temp->id == id) return temp; 
temp = temp->next; 
} 
return NULL; 
} 
void addPatient() { 
string name, gender; 
int age; 
cout << "Name: "; cin >> ws; getline(cin, name); 
cout << "Age: "; cin >> age; 
cout << "Gender: "; cin >> ws; getline(cin, gender); 
Patient* p = new Patient; 
p->id = nextPatientID++; 
p->name = name; 
    p->age = age; 
    p->gender = gender; 
    p->top = -1; 
    p->inQueue = true; 
    p->next = NULL; 
 
    if (!head) head = p; 
    else { 
        Patient* temp = head; 
        while (temp->next) temp = temp->next; 
        temp->next = p; 
    } 
 
    queue[rearQ++] = p->id; 
    cout << "Patient added. ID: " << p->id << "\n"; 
} 
 
void showPatients() { 
    if (!head) { cout << "No patients.\n"; return; } 
    Patient* temp = head; 
    while (temp) { 
        cout << temp->id << " | " << temp->name << " | " << temp->age << " | " << temp->gender 
            << " | " << (temp->inQueue ? "Waiting" : "Done") << "\n"; 
        temp = temp->next; 
    } 
    cout << "Queue: "; 
if (frontQ == rearQ) cout << "Empty\n"; 
else for (int i = frontQ; i < rearQ; i++) cout << queue[i] << " "; 
cout << "\n"; 
} 
void servePatient() { 
if (frontQ == rearQ) { cout << "Queue empty.\n"; return; } 
int id = queue[frontQ++]; 
Patient* p = findPatient(id); 
if (p) { p->inQueue = false; cout << "Serving: " << p->name << "\n"; } 
} 
// ------------------------ 
// DOCTOR FUNCTIONS 
// ------------------------ 
void addDoctor() { 
if (doctorCount >= 10) { cout << "Full.\n"; return; } 
string name, spec; 
cout << "Doctor Name: "; cin >> ws; getline(cin, name); 
cout << "Specialization: "; cin >> ws; getline(cin, spec); 
doctors[doctorCount].id = nextDoctorID++; 
doctors[doctorCount].name = name; 
doctors[doctorCount].spec = spec; 
doctorCount++; 
cout << "Doctor added.\n"; 
} 
void showDoctors() { 
if (doctorCount == 0) { cout << "No doctors.\n"; return; } 
for (int i = 0; i < doctorCount; i++) 
cout << doctors[i].id << " | " << doctors[i].name << " | " << doctors[i].spec << "\n"; 
} 
// ------------------------ 
// MEDICAL HISTORY MENU 
// ------------------------ 
void addMedicalHistory() { 
int id; cout << "Patient ID: "; cin >> id; 
Patient* p = findPatient(id); 
if (!p) { cout << "Not found.\n"; return; } 
string rec; cout << "Record: "; cin >> ws; getline(cin, rec); 
addHistory(p, rec); 
} 
void showMedicalHistory() { 
int id; cout << "Patient ID: "; cin >> id; 
Patient* p = findPatient(id); 
if (!p) { cout << "Not found.\n"; return; } 
showHistory(p); 
} 
 
 
int main() { 
    while (true) { 
        cout << "1.Add Patient" << endl; 
        cout << "2.Show Patients" << endl; 
        cout << "3.Serve Patient" << endl; 
        cout << "4.Add Doctor" << endl; 
        cout << "5.Show Doctors" << endl;  
        cout << "6.Add History" << endl;  
        cout << "7.Show History" << endl;  
        cout << "0.Exit\nChoose: " << endl;; 
        int ch; cin >> ch; 
        switch (ch) { 
        case 1: addPatient(); break; 
        case 2: showPatients(); break; 
        case 3: servePatient(); break; 
        case 4: addDoctor(); break; 
        case 5: showDoctors(); break; 
        case 6: addMedicalHistory(); break; 
        case 7: showMedicalHistory(); break; 
        case 0: return 0; 
        default: cout << "Invalid\n"; 
        } 
} 
}
