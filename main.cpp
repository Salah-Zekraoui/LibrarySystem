#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Book {
private:
    string title;
    string author;
    int year;
    bool isBorrowed;

public:
    Book(string t, string a, int y) : title(t), author(a), year(y), isBorrowed(false) {}

    string getTitle() {
        return title;
    }

    string getAuthor() {
        return author;
    }

    int getYear() {
        return year;
    }

    bool isBookBorrowed() {
        return isBorrowed;
    }

    void borrowBook() {
        if (!isBorrowed) {
            isBorrowed = true;
            cout << "Book " << title << " borrowed successfully!" << endl;
        } else {
            cout << "Sorry, book " << title << " is already borrowed." << endl;
        }
    }

    void returnBook() {
        if (isBorrowed) {
            isBorrowed = false;
            cout << "Book " << title << " returned successfully!" << endl;
        } else {
            cout << "This book was not borrowed." << endl;
        }
    }

    void displayInfo() {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Year: " << year << endl;
        cout << "Status: " << (isBorrowed ? "Borrowed" : "Available") << endl;
        cout << "------------------------" << endl;
    }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook(string title, string author, int year) {
        books.push_back(Book(title, author, year));
        cout << "Book " << title << " added to the library!" << endl;
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "No books in the library." << endl;
            return;
        }

        cout << "\n=== Library Books ===" << endl;
        for (int i = 0; i < books.size(); i++) {
            cout << "Book " << (i + 1) << ":" << endl;
            books[i].displayInfo();
        }
    }

    void searchBook(string title) {
        bool found = false;
        for (int i = 0; i < books.size(); i++) {
            if (books[i].getTitle() == title) {
                cout << "Book found:" << endl;
                books[i].displayInfo();
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Book " << title << " not found in the library." << endl;
        }
    }

    Book* getBook(string title) {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].getTitle() == title) {
                return &books[i];
            }
        }
        return nullptr;
    }

    int getTotalBooks() {
        return books.size();
    }
};

int main() {
    Library lib;
    int choice;
    string title, author;
    int year;

    cout << "Welcome to the Library Management System!" << endl;

    do {
        // Display menu
        cout << "\n=== Library Menu ===" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Display All Books" << endl;
        cout << "3. Search Book" << endl;
        cout << "4. Borrow Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice (1-6): ";
        
        cin >> choice;

        while (choice < 1 || choice > 6) {
            cout << "Invalid choice! Please enter a number between 1 and 6: ";
            cin >> choice;
        }

        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "\n=== Add New Book ===" << endl;
            cout << "Enter book title: ";
            getline(cin, title);
            cout << "Enter author name: ";
            getline(cin, author);
            cout << "Enter publication year: ";
            cin >> year;
            cin.ignore();

            lib.addBook(title, author, year);
            break;
        }

        case 2: {
            cout << "\n=== All Books ===" << endl;
            lib.displayBooks();
            break;
        }

        case 3: {
            cout << "\n=== Search Book ===" << endl;
            cout << "Enter book title to search: ";
            getline(cin, title);
            lib.searchBook(title);
            break;
        }

        case 4: {
            cout << "\n=== Borrow Book ===" << endl;
            cout << "Enter book title to borrow: ";
            getline(cin, title);
            
            Book* book = lib.getBook(title);
            if (book != nullptr) {
                book->borrowBook();
            } else {
                cout << "Book " << title << " not found in the library." << endl;
            }
            break;
        }

        case 5: {
            cout << "\n=== Return Book ===" << endl;
            cout << "Enter book title to return: ";
            getline(cin, title);
            
            Book* book = lib.getBook(title);
            if (book != nullptr) {
                book->returnBook();
            } else {
                cout << "Book " << title << " not found in the library." << endl;
            }
            break;
        }

        case 6: {
            cout << "\nThank you for using the Library Management System!" << endl;
            cout << "Total books in library: " << lib.getTotalBooks() << endl;
            cout << "Goodbye!" << endl;
            break;
        }
        }

    } while (choice != 6);

    return 0;
}
