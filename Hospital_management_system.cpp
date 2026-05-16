#include <iostream>
#include <fstream>
#include <string>
using namespace std;

/* =====================================================
   DOCTOR LINKED LIST
   ===================================================== */
struct Doctor {
    int id;
    string name;
    string specialization;
    Doctor* next;
};

Doctor* doctorHead = NULL;

void loadDoctors() {
    Doctor* d1 = new Doctor{1, "Dr. Ali", "Dermatology", NULL};
    Doctor* d2 = new Doctor{2, "Dr. Sara", "Cardiology", NULL};
    Doctor* d3 = new Doctor{3, "Dr. Ahmed", "Neurology", NULL};
    Doctor* d4 = new Doctor{4, "Dr. Hina", "Orthopedics", NULL};

    doctorHead = d1;
    d1->next = d2;
    d2->next = d3;
    d3->next = d4;
}

void displayDoctors() {
    Doctor* temp = doctorHead;
    cout << "\n--- Available Doctors ---\n";
    while (temp) {
        cout << "ID: " << temp->id
             << " | Name: " << temp->name
             << " | Specialization: " << temp->specialization << endl;
        temp = temp->next;
    }
}

Doctor* findDoctorBySpecialization(string spec) {
    Doctor* temp = doctorHead;
    while (temp) {
        if (temp->specialization == spec)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

/* =====================================================
   PATIENT LINKED LIST WITH FILE HANDLING
   ===================================================== */
struct Patient {
    int id;
    string name;
    string illnessCategory;
    Patient* next;
};

Patient* patientHead = NULL;

// FILE HANDLING FUNCTIONS
void savePatientsToFile() {
    ofstream file("patients.txt");
    Patient* temp = patientHead;
    while (temp) {
        file << temp->id << endl;
        file << temp->name << endl;
        file << temp->illnessCategory << endl;
        temp = temp->next;
    }
    file.close();
    cout << "Patients data saved to file!\n";
}

void loadPatientsFromFile() {
    ifstream file("patients.txt");
    if (!file) {
        cout << "No previous patients data found.\n";
        return;
    }
    
    int id;
    string name, illness;
    
    // Temporary array to store data
    int ids[100];
    string names[100];
    string illnesses[100];
    int count = 0;
    
    // Read all data first
    while (getline(file, name)) {  // Actually reading ID as string first
        // Convert first line (ID) to integer
        id = stoi(name);
        
        // Read name and illness
        getline(file, name);
        getline(file, illness);
        
        // Store in arrays
        ids[count] = id;
        names[count] = name;
        illnesses[count] = illness;
        count++;
    }
    file.close();
    
    // Add patients in reverse order (to maintain original order)
    for (int i = count - 1; i >= 0; i--) {
        Patient* p = new Patient;
        p->id = ids[i];
        p->name = names[i];
        p->illnessCategory = illnesses[i];
        p->next = patientHead;
        patientHead = p;
    }
    
    cout << "Loaded " << count << " patients from file.\n";
}

bool patientIdExists(int id) {
    Patient* temp = patientHead;
    while (temp) {
        if (temp->id == id)
            return true;
        temp = temp->next;
    }
    return false;
}

void addPatient() {
    Patient* p = new Patient;

    do {
        cout << "Enter Patient ID: ";
        cin >> p->id;
        if (patientIdExists(p->id))
            cout << "ID already exists. Try another.\n";
    } while (patientIdExists(p->id));

    cin.ignore();
    cout << "Enter Patient Name: ";
    getline(cin, p->name);

    cout << "\nSelect Illness Category:\n";
    cout << "1. Skin related (acne, hairfall, rash)\n";
    cout << "2. Heart related (chest pain, BP)\n";
    cout << "3. Brain related (headache, seizures)\n";
    cout << "4. Bone related (fracture, joint pain)\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    if (choice == 1) p->illnessCategory = "Skin";
    else if (choice == 2) p->illnessCategory = "Heart";
    else if (choice == 3) p->illnessCategory = "Brain";
    else if (choice == 4) p->illnessCategory = "Bone";
    else p->illnessCategory = "Unknown";

    p->next = patientHead;
    patientHead = p;

    cout << "Patient registered successfully.\n";
}

void displayPatients() {
    Patient* temp = patientHead;
    cout << "\n--- Registered Patients ---\n";
    if (!temp) {
        cout << "No patients registered yet.\n";
        return;
    }
    while (temp) {
        cout << "ID: " << temp->id
             << " | Name: " << temp->name
             << " | Category: " << temp->illnessCategory << endl;
        temp = temp->next;
    }
}

/* =====================================================
   TREE: ILLNESS CATEGORY → SPECIALIZATION
   ===================================================== */
struct TreeNode {
    string category;
    string specialization;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* createNode(string c, string s) {
    TreeNode* node = new TreeNode;
    node->category = c;
    node->specialization = s;
    node->left = node->right = NULL;
    return node;
}

TreeNode* buildTree() {
    TreeNode* root = createNode("Skin", "Dermatology");
    root->left = createNode("Heart", "Cardiology");
    root->right = createNode("Brain", "Neurology");
    root->left->left = createNode("Bone", "Orthopedics");
    return root;
}

string findSpecialization(TreeNode* root, string category) {
    if (!root) return "";
    if (root->category == category) return root->specialization;

    string left = findSpecialization(root->left, category);
    if (left != "") return left;

    return findSpecialization(root->right, category);
}

/* =====================================================
   APPOINTMENT QUEUE (ARRAY) WITH FILE HANDLING
   ===================================================== */
struct Appointment {
    int patientId;
    int doctorId;
};

Appointment queueArr[20];
int front = -1, rear = -1;

// FILE HANDLING FOR APPOINTMENTS
void saveAppointmentsToFile() {
    ofstream file("appointments.txt");
    if (front == -1) {
        file.close();
        return;
    }
    
    for (int i = front; i <= rear; i++) {
        file << queueArr[i].patientId << " "
             << queueArr[i].doctorId << endl;
    }
    file.close();
    cout << "Appointments saved to file!\n";
}

void loadAppointmentsFromFile() {
    ifstream file("appointments.txt");
    if (!file) {
        cout << "No previous appointments found.\n";
        return;
    }
    
    int pid, did;
    front = -1;
    rear = -1;
    
    while (file >> pid >> did) {
        if (rear == 19) break;  // Queue full
        
        if (front == -1) front = 0;
        rear++;
        queueArr[rear].patientId = pid;
        queueArr[rear].doctorId = did;
    }
    file.close();
    
    if (front != -1)
        cout << "Loaded " << (rear - front + 1) << " appointments from file.\n";
}

void bookAppointment(int pid, int did) {
    if (rear == 19) {
        cout << "Appointment queue full.\n";
        return;
    }
    if (front == -1) front = 0;
    rear++;
    queueArr[rear].patientId = pid;
    queueArr[rear].doctorId = did;
    cout << "Appointment booked successfully.\n";
}

void showAppointments() {
    if (front == -1) {
        cout << "No appointments.\n";
        return;
    }
    cout << "\n--- Appointments ---\n";
    for (int i = front; i <= rear; i++) {
        cout << "Patient ID: " << queueArr[i].patientId
             << " -> Doctor ID: " << queueArr[i].doctorId << endl;
    }
}

/* =====================================================
   VISIT HISTORY STACK (ARRAY) WITH FILE HANDLING
   ===================================================== */
struct Visit {
    int patientId;
    int doctorId;
};

Visit stackArr[20];
int top = -1;

// FILE HANDLING FOR VISITS
void saveVisitsToFile() {
    ofstream file("visits.txt");
    for (int i = 0; i <= top; i++) {
        file << stackArr[i].patientId << " "
             << stackArr[i].doctorId << endl;
    }
    file.close();
    cout << "Visits history saved to file!\n";
}

void loadVisitsFromFile() {
    ifstream file("visits.txt");
    if (!file) {
        cout << "No previous visits history found.\n";
        return;
    }
    
    int pid, did;
    top = -1;
    
    while (file >> pid >> did) {
        if (top == 19) break;
        top++;
        stackArr[top].patientId = pid;
        stackArr[top].doctorId = did;
    }
    file.close();
    
    if (top != -1)
        cout << "Loaded " << (top + 1) << " visits from history.\n";
}

void addVisit(int pid, int did) {
    if (top == 19) return;
    stackArr[++top].patientId = pid;
    stackArr[top].doctorId = did;
}

void showLastVisit() {
    if (top == -1) {
        cout << "No visit history.\n";
        return;
    }
    cout << "Last Visit -> Patient ID: " << stackArr[top].patientId
         << ", Doctor ID: " << stackArr[top].doctorId << endl;
}

/* =====================================================
   MAIN MENU WITH COMPLETE FILE HANDLING
   ===================================================== */
int main() {
    // Load all data from files when program starts
    cout << "===== Loading Data from Files =====\n";
    loadDoctors();
    loadPatientsFromFile();
    loadAppointmentsFromFile();
    loadVisitsFromFile();
    
    TreeNode* tree = buildTree();

    int choice;
    do {
        cout << "\n===== THEEEE HOSPITAL! =====\n";
        cout << "===== [HOSPITAL MANAGEMENT SYSTEM] =====\n";
        cout << "1. View Doctors\n";
        cout << "2. Register Patient & Book Appointment\n";
        cout << "3. View Patients\n";
        cout << "4. View Appointments\n";
        cout << "5. View Last Visit\n";
        cout << "6. Save All Data (Manual Save)\n";
        cout << "0. Exit & Save All Data\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            displayDoctors();
        }
        else if (choice == 2) {
            addPatient();
            Patient* p = patientHead;

            string spec = findSpecialization(tree, p->illnessCategory);
            Doctor* d = findDoctorBySpecialization(spec);

            if (d) {
                cout << "Assigned Doctor: " << d->name
                     << " (" << d->specialization << ")\n";
                bookAppointment(p->id, d->id);
                addVisit(p->id, d->id);
            } else {
                cout << "No doctor available Sorry!.\n";
            }
        }
        else if (choice == 3) {
            displayPatients();
        }
        else if (choice == 4) {
            showAppointments();
        }
        else if (choice == 5) {
            showLastVisit();
        }
        else if (choice == 6) {
            // Manual save option
            savePatientsToFile();
            saveAppointmentsToFile();
            saveVisitsToFile();
            cout << "All data saved manually!\n";
        }
        else if (choice == 0) {
            // Exit and save
            savePatientsToFile();
            saveAppointmentsToFile();
            saveVisitsToFile();
            cout << "\nAll data saved successfully.\n";
            cout << "Thank you for visiting us. Indeed the cure is in the hands of Almighty Allah!\n";
        }
        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}