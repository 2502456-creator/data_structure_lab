
#include <iostream>
#include <string>
using namespace std;

struct Employee {
    int id;
    string name;
    double salary;
};

class Node {
public:
    Employee data;
    Node* next;

    Node(Employee e) {
        data = e;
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

    void insert(Employee e) {
        if (search(e.id) != NULL) {
            cout << "Employee ID already exists!\n";
            return;
        }

        int index = hashFunction(e.id);

        Node* newNode = new Node(e);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Employee inserted successfully!\n";
    }

    void deleteEmployee(int id) {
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
                cout << "Employee deleted successfully!\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void updateEmployee(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Employee not found!\n";
            return;
        }

        cout << "Enter new employee name: ";
        getline(cin >> ws, temp->data.name);

        cout << "Enter new salary: ";
        cin >> temp->data.salary;

        cout << "Employee updated successfully!\n";
    }

    void displayEmployee(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Employee not found!\n";
            return;
        }

        cout << "\nEmployee ID: " << temp->data.id;
        cout << "\nName: " << temp->data.name;
        cout << "\nSalary: " << temp->data.salary << endl;
    }

    void displayAll() {
        cout << "\n===== ALL EMPLOYEE RECORDS =====\n";

        for (int i = 0; i < 10; i++) {
            Node* temp = table[i];

            while (temp != NULL) {
                cout << "ID: " << temp->data.id
                     << " | Name: " << temp->data.name
                     << " | Salary: " << temp->data.salary
                     << endl;

                temp = temp->next;
            }
        }
    }

    void display() {
        cout << "\n===== EMPLOYEE HASH TABLE =====\n";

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

    Employee employees[] = {
        {301, "Ali", 50000},
        {311, "Ahmed", 55000},
        {321, "Sara", 60000},
        {302, "Ayesha", 45000},
        {312, "Usman", 52000},
        {322, "Fatima", 58000}
    };

    for (int i = 0; i < 6; i++) {
        ht.insert(employees[i]);
    }

    ht.display();

    int choice, id;

    do {
        cout << "\n===== EMPLOYEE MANAGEMENT SYSTEM =====\n";
        cout << "1. Insert Employee\n";
        cout << "2. Search Employee\n";
        cout << "3. Delete Employee\n";
        cout << "4. Update Employee\n";
        cout << "5. Display All Employees\n";
        cout << "6. Display Hash Table\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            Employee e;

            cout << "Enter Employee ID: ";
            cin >> e.id;

            if (ht.search(e.id) != NULL) {
                cout << "Employee ID already exists!\n";
                break;
            }

            cout << "Enter Employee Name: ";
            getline(cin >> ws, e.name);

            cout << "Enter Salary: ";
            cin >> e.salary;

            ht.insert(e);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Employee ID: ";
            cin >> id;
            ht.displayEmployee(id);
            ht.display();
            break;

        case 3:
            cout << "Enter Employee ID: ";
            cin >> id;
            ht.deleteEmployee(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Employee ID: ";
            cin >> id;
            ht.updateEmployee(id);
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

