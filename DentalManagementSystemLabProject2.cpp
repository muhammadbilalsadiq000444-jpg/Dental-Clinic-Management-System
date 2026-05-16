#include <iostream>
#include <fstream>
using namespace std;


struct Patient {
    int id;
    string name;
    Patient* next;
};

Patient* head = NULL;

void savePatients() {
    ofstream file("patients.txt");
    Patient* temp = head;
    while (temp) {
        file << temp->id << " " << temp->name << endl;
        temp = temp->next;
    }
}

void loadPatients() {
    ifstream file("patients.txt");
    int id; string name;
    while (file >> id >> name) {
        Patient* newNode = new Patient{id, name, NULL};
        if (!head) head = newNode;
        else {
            Patient* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
    }
}

void addPatient(int id, string name) {
    Patient* newNode = new Patient{id, name, NULL};
    if (!head) { head = newNode; return; }
    Patient* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
}

void showPatients() {
    Patient* temp = head;
    while (temp) {
        cout << temp->id << " " << temp->name << endl;
        temp = temp->next;
    }
}

void searchPatient(int id) {
    Patient* temp = head;
    while (temp) {
        if (temp->id == id) {
            cout << "Found: " << temp->name << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Not Found\n";
}

void deletePatient(int id) {
    if (!head) return;

    if (head->id == id) {
        Patient* temp = head;
        head = head->next;
        delete temp;
        cout << "Deleted\n";
        return;
    }

    Patient* temp = head;
    while (temp->next && temp->next->id != id)
        temp = temp->next;

    if (temp->next) {
        Patient* del = temp->next;
        temp->next = del->next;
        delete del;
        cout << "Deleted\n";
    } else cout << "Not Found\n";
}

// ===== QUEUE (APPOINTMENTS + FILE) =====
struct NodeQ {
    int data;
    NodeQ* next;
};

NodeQ* front = NULL;
NodeQ* rear = NULL;

void saveAppointments() {
    ofstream file("appointments.txt");
    NodeQ* temp = front;
    while (temp) {
        file << temp->data << endl;
        temp = temp->next;
    }
}

void loadAppointments() {
    ifstream file("appointments.txt");
    int id;
    while (file >> id) {
        NodeQ* newNode = new NodeQ{id, NULL};
        if (!rear) front = rear = newNode;
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }
}

void addAppointment(int id) {
    NodeQ* newNode = new NodeQ{id, NULL};
    if (!rear) { front = rear = newNode; return; }
    rear->next = newNode;
    rear = newNode;
}

void removeAppointment() {
    if (!front) { cout << "No appointments\n"; return; }
    NodeQ* temp = front;
    front = front->next;
    delete temp;
}

void showAppointments() {
    NodeQ* temp = front;
    while (temp) {
        cout << "Patient ID: " << temp->data << endl;
        temp = temp->next;
    }
}


struct NodeS {
    string data;
    NodeS* next;
};

NodeS* top = NULL;

void saveTreatments() {
    ofstream file("treatments.txt");
    NodeS* temp = top;
    while (temp) {
        file << temp->data << endl;
        temp = temp->next;
    }
}

void loadTreatments() {
    ifstream file("treatments.txt");
    string t;
    while (file >> t) {
        NodeS* newNode = new NodeS{t, top};
        top = newNode;
    }
}

void addTreatment(string t) {
    NodeS* newNode = new NodeS{t, top};
    top = newNode;
}

void removeTreatment() {
    if (!top) { cout << "No treatments\n"; return; }
    NodeS* temp = top;
    top = top->next;
    delete temp;
}

void showTreatments() {
    NodeS* temp = top;
    while (temp) {
        cout << temp->data << endl;
        temp = temp->next;
    }
}


void generateBill() {
    int amount;
    cout << "Enter amount: ";
    cin >> amount;
    cout << "Total Bill: " << amount << " PKR\n";
}

// ===== MAIN =====
int main() {
    loadPatients();
    loadAppointments();
    loadTreatments();

    int choice;
    do {
        cout << "\n--- Dental System ---\n";
        cout << "1. Add Patient\n2. Show Patients\n3. Search Patient\n4. Delete Patient\n";
        cout << "5. Add Appointment\n6. Show Appointments\n7. Remove Appointment\n";
        cout << "8. Add Treatment\n9. Show Treatments\n10. Remove Treatment\n";
        cout << "11. Generate Bill\n0. Exit\n";
        cin >> choice;

        if (choice == 1) {
            int id; string name;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: "; cin >> name;
            addPatient(id, name);
            savePatients();
        }
        else if (choice == 2) showPatients();
        else if (choice == 3) {
            int id; cout << "Enter ID: "; cin >> id;
            searchPatient(id);
        }
        else if (choice == 4) {
            int id; cout << "Enter ID: "; cin >> id;
            deletePatient(id);
            savePatients();
        }
        else if (choice == 5) {
            int id; cout << "Enter Patient ID: "; cin >> id;
            addAppointment(id);
            saveAppointments();
        }
        else if (choice == 6) showAppointments();
        else if (choice == 7) {
            removeAppointment();
            saveAppointments();
        }
        else if (choice == 8) {
            string t; cout << "Enter Treatment: "; cin >> t;
            addTreatment(t);
            saveTreatments();
        }
        else if (choice == 9) showTreatments();
        else if (choice == 10) {
            removeTreatment();
            saveTreatments();
        }
        else if (choice == 11) generateBill();

    } while (choice != 0);

    return 0;
}