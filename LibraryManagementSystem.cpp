#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    int quantity;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore(); // to ignore newline after integer input
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void display() {
        cout << "ID: " << id << "\nTitle: " << title << "\nAuthor: " << author << "\nQuantity: " << quantity << "\n";
    }
};

void addBook() {
    Book b;
    b.input();

    ofstream fout("books.dat", ios::binary | ios::app);
    fout.write((char*)&b, sizeof(Book));
    fout.close();

    cout << "Book added successfully!\n";
}

void displayBooks() {
    ifstream fin("books.dat", ios::binary);
    if (!fin) {
        cout << "No books found.\n";
        return;
    }

    Book b;
    cout << "\n--- Book List ---\n";
    while (fin.read((char*)&b, sizeof(Book))) {
        b.display();
        cout << "-----------------\n";
    }
    fin.close();
}

void searchBook() {
    int searchId;
    cout << "Enter Book ID to search: ";
    cin >> searchId;

    ifstream fin("books.dat", ios::binary);
    if (!fin) {
        cout << "No books found.\n";
        return;
    }

    Book b;
    bool found = false;
    while (fin.read((char*)&b, sizeof(Book))) {
        if (b.id == searchId) {
            cout << "Book found:\n";
            b.display();
            found = true;
            break;
        }
    }
    fin.close();

    if (!found) {
        cout << "Book with ID " << searchId << " not found.\n";
    }
}

void deleteBook() {
    int deleteId;
    cout << "Enter Book ID to delete: ";
    cin >> deleteId;

    ifstream fin("books.dat", ios::binary);
    if (!fin) {
        cout << "No books found.\n";
        return;
    }

    ofstream fout("temp.dat", ios::binary);
    Book b;
    bool found = false;

    while (fin.read((char*)&b, sizeof(Book))) {
        if (b.id == deleteId) {
            found = true;
            continue; // skip writing this book to temp file
        }
        fout.write((char*)&b, sizeof(Book));
    }

    fin.close();
    fout.close();

    if (found) {
        remove("books.dat");
        rename("temp.dat", "books.dat");
        cout << "Book deleted successfully.\n";
    } else {
        remove("temp.dat");
        cout << "Book with ID " << deleteId << " not found.\n";
    }
}

void updateBook() {
    int updateId;
    cout << "Enter Book ID to update: ";
    cin >> updateId;

    fstream file("books.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "No books found.\n";
        return;
    }

    Book b;
    bool found = false;
    while (!file.eof()) {
        streampos pos = file.tellg();
        if (file.read((char*)&b, sizeof(Book))) {
            if (b.id == updateId) {
                cout << "Current details:\n";
                b.display();
                cout << "\nEnter new details:\n";
                b.input();

                file.seekp(pos);
                file.write((char*)&b, sizeof(Book));
                cout << "Book updated successfully.\n";
                found = true;
                break;
            }
        }
    }
    file.close();

    if (!found) {
        cout << "Book with ID " << updateId << " not found.\n";
    }
}

int main() {
    int choice;
    do {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Delete Book by ID\n";
        cout << "5. Update Book by ID\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: updateBook(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
