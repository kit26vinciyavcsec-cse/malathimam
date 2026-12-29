#include <iostream>
#include <map>
#include <string>
using namespace std;

struct Book {
    string title;
    string borrower;
};

int main() {
    map<string, Book> books;
    string choice, id, title, name;

    while (true) {
        cout << "\nLIBRARY BOOK TRACKING AND MANAGEMENT SYSTEM\n";
        cout << "1. Add Book\n";
        cout << "2. Issue Book\n";
        cout << "3. Return Book\n";
        cout << "4. Display Books\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        if (!getline(cin, choice)) break;

        if (choice == "1") {
            cout << "Book ID: ";
            getline(cin, id);

            cout << "Book title: ";
            getline(cin, title);

            if (id.empty() || title.empty()) {
                cout << "ID and title are required.\n";
            }
            else if (books.count(id)) {
                cout << "Book ID already exists.\n";
            }
            else {
                books[id] = {title, ""};
                cout << "Book added successfully.\n";
            }
        }

        else if (choice == "2") {
            cout << "Book ID: ";
            getline(cin, id);

            if (!books.count(id)) {
                cout << "Book not found.\n";
            }
            else if (!books[id].borrower.empty()) {
                cout << "Book is already issued.\n";
            }
            else {
                cout << "Borrower name: ";
                getline(cin, name);

                if (name.empty()) {
                    cout << "Borrower name is required.\n";
                }
                else {
                    books[id].borrower = name;
                    cout << "Book issued successfully.\n";
                }
            }
        }

        else if (choice == "3") {
            cout << "Book ID: ";
            getline(cin, id);

            if (!books.count(id)) {
                cout << "Book not found.\n";
            }
            else if (books[id].borrower.empty()) {
                cout << "Book is already available.\n";
            }
            else {
                books[id].borrower = "";
                cout << "Book returned successfully.\n";
            }
        }

        else if (choice == "4") {
            if (books.empty()) {
                cout << "No books in the library.\n";
            }

            for (const auto& entry : books) {
                string status = entry.second.borrower.empty()
                                ? "Available" : "Issued";

                string borrower = entry.second.borrower.empty()
                                  ? "-" : entry.second.borrower;

                cout << entry.first << " | "
                     << entry.second.title << " | "
                     << status << " | "
                     << borrower << "\n";
            }
        }

        else if (choice == "5") {
            cout << "Goodbye!\n";
            break;
        }

        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}