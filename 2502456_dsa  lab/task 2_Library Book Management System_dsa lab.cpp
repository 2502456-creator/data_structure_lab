
#include <iostream>
#include <string>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
};

class Node {
public:
    Book data;
    Node* next;

    Node(Book b) {
        data = b;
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
            if (temp->data.id == id) {
                return temp;
            }
            temp = temp->next;
        }

        return NULL;
    }

    void insert(Book b) {
        if (search(b.id) != NULL) {
            cout << "Book ID already exists!\n";
            return;
        }

        int index = hashFunction(b.id);

        Node* newNode = new Node(b);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Book inserted successfully!\n";
    }

    void deleteBook(int id) {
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
                cout << "Book deleted successfully!\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    void updateBook(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Book not found!\n";
            return;
        }

        cout << "Enter new book title: ";
        getline(cin >> ws, temp->data.title);

        cout << "Enter new author name: ";
        getline(cin, temp->data.author);

        cout << "Book updated successfully!\n";
    }

    void displayBook(int id) {
        Node* temp = search(id);

        if (temp == NULL) {
            cout << "Book not found!\n";
            return;
        }

        cout << "\nBook ID: " << temp->data.id;
        cout << "\nTitle: " << temp->data.title;
        cout << "\nAuthor: " << temp->data.author << endl;
    }

    void display() {
        cout << "\n===== LIBRARY HASH TABLE =====\n";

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

    Book books[] = {
        {201, "C++ Programming", "Bjarne"},
        {211, "Data Structures", "Mark"},
        {221, "Algorithms", "Thomas"},
        {202, "Database Systems", "Elmasri"},
        {212, "Computer Networks", "Tanenbaum"},
        {222, "Operating Systems", "Galvin"},
        {203, "Artificial Intelligence", "Russell"}
    };

    for (int i = 0; i < 7; i++) {
        ht.insert(books[i]);
    }

    int choice, id;

    do {
        cout << "\n===== LIBRARY BOOK MANAGEMENT =====\n";
        cout << "1. Insert Book\n";
        cout << "2. Search Book\n";
        cout << "3. Delete Book\n";
        cout << "4. Update Book\n";
        cout << "5. Display Hash Table\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            Book b;

            cout << "Enter Book ID: ";
            cin >> b.id;

            if (ht.search(b.id) != NULL) {
                cout << "Book ID already exists!\n";
                break;
            }

            cout << "Enter Book Title: ";
            getline(cin >> ws, b.title);

            cout << "Enter Author Name: ";
            getline(cin, b.author);

            ht.insert(b);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Book ID: ";
            cin >> id;

            ht.displayBook(id);
            break;

        case 3:
            cout << "Enter Book ID: ";
            cin >> id;

            ht.deleteBook(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Book ID: ";
            cin >> id;

            ht.updateBook(id);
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

