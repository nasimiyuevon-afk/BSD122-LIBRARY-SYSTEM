#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Book {
private:
    string title;
    string author;
    string isbn;
    bool isAvailable;

public:
    Book(string t, string a, string i) {
        title = t;
        author = a;
        isbn = i;
        isAvailable = true;
    }

    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getIsbn() { return isbn; }
    bool checkStatus() { return isAvailable; }

    void setAvailability(bool status) { isAvailable = status; }
};

class LibrarySystem {
private:
    vector<Book> inventory;

public:
    void addNewBook(Book newBook) {
        inventory.push_back(newBook);
        cout << ">>> Success: '" << newBook.getTitle() << "' has been added to our catalog." << endl;
    }

    void findBook(string bookTitle) {
        cout << "\nLooking for '" << bookTitle << "' in our shelves..." << endl;
        
        for (int i = 0; i < inventory.size(); i++) {
            if (inventory[i].getTitle() == bookTitle) {
                cout << "Found it! '" << inventory[i].getTitle() << "' by " << inventory[i].getAuthor();
                if (inventory[i].checkStatus()) {
                    cout << " is currently AVAILABLE." << endl;
                } else {
                    cout << " is currently BORROWED." << endl;
                }
                return;
            }
        }
        cout << "Sorry, we couldn't find a book with that title in our system." << endl;
    }

    void borrowBook(string bookTitle) {
        for (int i = 0; i < inventory.size(); i++) {
            if (inventory[i].getTitle() == bookTitle) {
                if (inventory[i].checkStatus()) {
                    inventory[i].setAvailability(false);
                    cout << "Transaction Complete: You have borrowed '" << bookTitle << "'. Please return it on time!" << endl;
                } else {
                    cout << "Notice: '" << bookTitle << "' is already out. Check back later." << endl;
                }
                return;
            }
        }
        cout << "Error: Cannot borrow a book that doesn't exist in our catalog." << endl;
    }
};

int main() {
    LibrarySystem myLib;

    cout << "--- Welcome to the Zetech Online Library Management System ---\n" << endl;

    myLib.addNewBook(Book("C++ for Beginners", "John Smith", "ISBN-101"));
    myLib.addNewBook(Book("Discrete Mathematics", "Dr. Zetech", "ISBN-202"));

    myLib.findBook("C++ for Beginners");
    myLib.borrowBook("C++ for Beginners");
    
    cout << "\nAttempting a second borrow..." << endl;
    myLib.borrowBook("C++ for Beginners");

    cout << "\n--- Thank you for using our Library System ---" << endl;

    return 0;
}