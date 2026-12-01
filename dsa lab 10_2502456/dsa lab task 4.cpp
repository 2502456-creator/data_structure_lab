
#include <iostream>
using namespace std;

class Order {
public:
    int id;
    string customerName;
    string productName;
};

class HashTable {
    Order table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string customerName, string productName) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].id = id;
        table[index].customerName = customerName;
        table[index].productName = productName;
        occupied[index] = true;
    }

    void display() {
        cout << "Index\tID\tCustomer Name\tProduct Name\n";

        for (int i = 0; i < 10; i++) {
            cout << i << "\t";

            if (occupied[i]) {
                cout << table[i].id << "\t"
                     << table[i].customerName << "\t\t"
                     << table[i].productName;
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

    h.insert(501, "Ali", "Laptop");
    h.insert(511, "Ahmed", "Mobile");
    h.insert(521, "Sara", "Headphones");
    h.insert(506, "Bilal", "Keyboard");
    h.insert(516, "Ayesha", "Mouse");
    h.insert(526, "Hassan", "Monitor");
    h.insert(508, "Fatima", "Printer");
    h.insert(518, "Usman", "Tablet");

    h.display();

    return 0;
}

