

#include <iostream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    string department;
    int semester;
};

class Node {
public:
    Student data;
    Node* next;

    Node(Student s) {
        data = s;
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

    void insert(Student s) {
        int index = hashFunction(s.id);

        Node* newNode = new Node(s);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Student inserted successfully!\n";
    }

    Node* search(int id) {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->data.id == id) {
                return temp;
            }
            temp = temp->next;
        }

        return NULL;
    }

    void deleteStudent(int id) {
        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL) {
            if (temp->data.id == id) {

                if (prev == NULL) {
                    table[index] = temp->next;
                }
                else {
                    prev->next = temp->next;
                }

                delete temp;
                cout << "Student deleted successfully!\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    void updateStudent(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Student not found!\n";
            return;
        }

        cout << "Enter new name: ";
        getline(cin >> ws, temp->data.name);

        cout << "Enter new department: ";
        getline(cin, temp->data.department);

        cout << "Enter new semester: ";
        cin >> temp->data.semester;

        cout << "Student updated successfully!\n";
    }

    void display() {
        cout << "\n----- HASH TABLE -----\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            Node* temp = table[i];
            int count = 0;

            while (temp != NULL) {
                cout << temp->data.id << " ";
                temp = temp->next;
                count++;
            }

            cout << "| Total Students: " << count << endl;
        }
    }

    void displayStudent(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Student not found!\n";
            return;
        }

        cout << "\nStudent ID: " << temp->data.id;
        cout << "\nName: " << temp->data.name;
        cout << "\nDepartment: " << temp->data.department;
        cout << "\nSemester: " << temp->data.semester << endl;
    }
};

int main() {
    HashTable ht;

    Student students[] = {
        {105, "Ali", "Data Science", 3},
        {115, "Ahmed", "Computer Science", 2},
        {125, "Sara", "Software Engineering", 3},
        {135, "Ayesha", "Data Science", 4},
        {106, "Usman", "Computer Science", 2},
        {116, "Fatima", "Data Science", 3},
        {126, "Hamza", "Software Engineering", 4}
    };

    for (int i = 0; i < 7; i++) {
        ht.insert(students[i]);
    }

    int choice, id;

    do {
        cout << "\n===== STUDENT RECORD MANAGEMENT =====\n";
        cout << "1. Insert Student\n";
        cout << "2. Search Student\n";
        cout << "3. Delete Student\n";
        cout << "4. Update Student\n";
        cout << "5. Display Hash Table\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            Student s;

            cout << "Enter Student ID: ";
            cin >> s.id;

            if (ht.search(s.id) != NULL) {
                cout << "Student ID already exists!\n";
                break;
            }

            cout << "Enter Name: ";
            getline(cin >> ws, s.name);

            cout << "Enter Department: ";
            getline(cin, s.department);

            cout << "Enter Semester: ";
            cin >> s.semester;

            ht.insert(s);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Student ID: ";
            cin >> id;
            ht.displayStudent(id);
            break;

        case 3:
            cout << "Enter Student ID: ";
            cin >> id;
            ht.deleteStudent(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Student ID: ";
            cin >> id;
            ht.updateStudent(id);
            ht.display();
            break;

        case 5:
            ht.display();
            break;

        case 6:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}

