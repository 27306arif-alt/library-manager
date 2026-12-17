
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool available;
};

vector<Book> books;

// Add a new book
void addBook() {
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;

    for (const Book& book : books) {
        if (book.id == b.id) {
            cout << "Error: Book ID already exists!\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.available = true;
    books.push_back(b);

    cout << "\nBook added successfully!\n";
}

// Display all books
void displayBooks() {
    cout << "\n========== ALL BOOKS ==========\n";

    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }

    for (const Book& b : books) {
        cout << "\nBook ID: " << b.id;
        cout << "\nTitle: " << b.title;
        cout << "\nAuthor: " << b.author;
        cout << "\nStatus: "
             << (b.available ? "Available" : "Issued");
        cout << "\n------------------------------\n";
    }
}

// Search book by ID
void searchBook() {
    int id;

    cout << "\nEnter Book ID to search: ";
    cin >> id;

    for (const Book& b : books) {
        if (b.id == id) {
            cout << "\nBook Found!\n";
            cout << "ID: " << b.id << endl;
            cout << "Title: " << b.title << endl;
            cout << "Author: " << b.author << endl;
            cout << "Status: "
                 << (b.available ? "Available" : "Issued")
                 << endl;
            return;
        }
    }

    cout << "Book not found!\n";
}

// Issue a book
void issueBook() {
    int id;

    cout << "\nEnter Book ID to issue: ";
    cin >> id;

    for (Book& b : books) {
        if (b.id == id) {
            if (!b.available) {
                cout << "Book is already issued!\n";
                return;
            }

            b.available = false;
            cout << "Book issued successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

// Return a book
void returnBook() {
    int id;

    cout << "\nEnter Book ID to return: ";
    cin >> id;

    for (Book& b : books) {
        if (b.id == id) {
            if (b.available) {
                cout << "Book is already available!\n";
                return;
            }

            b.available = true;
            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n================================\n";
        cout << "       LIBRARY MANAGEMENT\n";
        cout << "================================\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "0. Exit\n";
        cout << "================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 0:
                cout << "\nThank you for using Library Manager!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
