
#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string doctor;
};

class Node {
public:
    Patient data;
    Node* next;

    Node(Patient p) {
        data = p;
        next = NULL;
    }
};

class HashTable {
private:
    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            table[i] = NULL;
        }
    }

    int hashFunction(int id) {
        return id % 10;
    }

    Node* search(int id) {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->data.id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    void insert(Patient p) {
        if (search(p.id) != NULL) {
            cout << "Patient ID already exists!\n";
            return;
        }

        int index = hashFunction(p.id);

        Node* newNode = new Node(p);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Patient inserted successfully!\n";
    }

    void deletePatient(int id) {
        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL) {
            if (temp->data.id == id) {
                if (prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Patient deleted successfully!\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void updatePatient(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Patient not found!\n";
            return;
        }

        cout << "Enter new patient name: ";
        getline(cin >> ws, temp->data.name);

        cout << "Enter new age: ";
        cin >> temp->data.age;

        cout << "Enter new doctor's name: ";
        getline(cin >> ws, temp->data.doctor);

        cout << "Patient updated successfully!\n";
    }

    void displayPatient(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Patient not found!\n";
            return;
        }

        cout << "\nPatient ID: " << temp->data.id;
        cout << "\nName: " << temp->data.name;
        cout << "\nAge: " << temp->data.age;
        cout << "\nDoctor: " << temp->data.doctor << endl;
    }

    void displayAll() {
        cout << "\n===== ALL PATIENT RECORDS =====\n";

        for (int i = 0; i < 10; i++) {
            Node* temp = table[i];

            while (temp != NULL) {
                cout << "ID: " << temp->data.id
                     << " | Name: " << temp->data.name
                     << " | Age: " << temp->data.age
                     << " | Doctor: " << temp->data.doctor
                     << endl;

                temp = temp->next;
            }
        }
    }

    void display() {
        cout << "\n===== HOSPITAL HASH TABLE =====\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            Node* temp = table[i];

            while (temp != NULL) {
                cout << temp->data.id << " ";
                temp = temp->next;
            }

            cout << endl;
        }
    }
};

int main() {
    HashTable ht;

    Patient patients[] = {
        {401, "Ali", 25, "Dr. Ahmed"},
        {411, "Sara", 30, "Dr. Khan"},
        {421, "Usman", 35, "Dr. Ali"},
        {402, "Ayesha", 22, "Dr. Fatima"},
        {412, "Hamza", 40, "Dr. Ahmed"},
        {422, "Zain", 28, "Dr. Khan"},
        {403, "Fatima", 32, "Dr. Sara"}
    };

    for (int i = 0; i < 7; i++) {
        ht.insert(patients[i]);
    }

    ht.display();

    int choice, id;

    do {
        cout << "\n===== HOSPITAL PATIENT MANAGEMENT =====\n";
        cout << "1. Insert Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Delete Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Display All Patients\n";
        cout << "6. Display Hash Table\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            Patient p;

            cout << "Enter Patient ID: ";
            cin >> p.id;

            if (ht.search(p.id) != NULL) {
                cout << "Patient ID already exists!\n";
                break;
            }

            cout << "Enter Patient Name: ";
            getline(cin >> ws, p.name);

            cout << "Enter Age: ";
            cin >> p.age;

            cout << "Enter Doctor Name: ";
            getline(cin >> ws, p.doctor);

            ht.insert(p);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Patient ID: ";
            cin >> id;
            ht.displayPatient(id);
            ht.display();
            break;

        case 3:
            cout << "Enter Patient ID: ";
            cin >> id;
            ht.deletePatient(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Patient ID: ";
            cin >> id;
            ht.updatePatient(id);
            ht.display();
            break;

        case 5:
            ht.displayAll();
            ht.display();
            break;

        case 6:
            ht.display();
            break;

        case 7:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}

