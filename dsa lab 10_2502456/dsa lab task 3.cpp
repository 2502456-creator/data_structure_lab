
#include <iostream>
using namespace std;

class Registration {
public:
    int id;
    string studentName;
    string courseCode;
};

class HashTable {
    Registration table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string studentName, string courseCode) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].id = id;
        table[index].studentName = studentName;
        table[index].courseCode = courseCode;
        occupied[index] = true;
    }

    void display() {
        cout << "Index\tID\tStudent Name\tCourse Code\n";

        for (int i = 0; i < 10; i++) {
            cout << i << "\t";

            if (occupied[i]) {
                cout << table[i].id << "\t"
                     << table[i].studentName << "\t\t"
                     << table[i].courseCode;
            }
            else {
                cout << "Empty";
            }

            cout << endl;
        }
    }
};

int main() {
    HashTable h;

    h.insert(401, "Usman", "CS101");
    h.insert(411, "Fatima", "AI201");
    h.insert(421, "Hamza", "SE301");
    h.insert(406, "Zain", "CS102");
    h.insert(416, "Maryam", "AI202");
    h.insert(426, "Hassan", "SE302");
    h.insert(408, "Ayesha", "CS103");

    h.display();

    return 0;
}

