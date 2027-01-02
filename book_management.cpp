#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Book {
    int id;
    string name;
    string author;
    bool issued;
};

Book books[100];
int totalBooks = 0;

// Save Books
void saveBooks() {
    ofstream file("library.txt");

    for (int i = 0; i < totalBooks; i++) {
        file << books[i].id << endl;
        file << books[i].name << endl;
        file << books[i].author << endl;
        file << books[i].issued << endl;
    }
    file.close();
}

// Load Books
void loadBooks() {
    ifstream file("library.txt");

    while (totalBooks < 100 && file >> books[totalBooks].id) {
        file.ignore();
        getline(file, books[totalBooks].name);
        getline(file, books[totalBooks].author);
        file >> books[totalBooks].issued;
        file.ignore();

        totalBooks++;
    }
    file.close();
}

// Add Book
void addBook() {
    if (totalBooks >= 100) {
        cout << "Library is full!\\n";
        return;
    }

    cout << "Enter Book ID: ";
    cin >> books[totalBooks].id;

    for (int i = 0; i < totalBooks; i++) {
        if (books[i].id == books[totalBooks].id) {
            cout << "Book ID already exists!\\n";
            return;
        }
    }

    cin.ignore();
    cout << "Enter Book Name: ";
    getline(cin, books[totalBooks].name);

    cout << "Enter Author Name: ";
    getline(cin, books[totalBooks].author);

    books[totalBooks].issued = false;
    totalBooks++;
    saveBooks();

    cout << "Book Added Successfully!\\n";
}
