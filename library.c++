#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 10;

/*  ABSTRACT BASE CLASS  */
class LibraryItem {
private:
    string title;
    string author;
    string dueDate;

public:
    // Constructor
    LibraryItem(string t, string a, string d) {
        title = t;
        author = a;
        dueDate = d;
    }

    // Getters
    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getDueDate() { return dueDate; }

    // Setters
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setDueDate(string d) { dueDate = d; }

    // Pure Virtual Functions (Abstraction)
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    // Virtual Destructor
    virtual ~LibraryItem() {}
};

/* BOOK CLASS  */
class Book : public LibraryItem {
private:
    int pages;

public:
    Book(string t, string a, string d, int p)
        : LibraryItem(t, a, d) {
        if (p <= 0)
            throw "Pages cannot be negative!";
        pages = p;
    }

    void checkOut() override {
        cout << "Book checked out successfully.\n";
    }

    void returnItem() override {
        cout << "Book returned successfully.\n";
    }

    void displayDetails() override {
        cout << "Type: Book\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Pages: " << pages << endl;
    }
};

/*  DVD CLASS  */
class DVD : public LibraryItem {
private:
    int duration;

public:
    DVD(string t, string a, string d, int dur)
        : LibraryItem(t, a, d) {
        if (dur <= 0)
            throw "Invalid DVD duration!";
        duration = dur;
    }

    void checkOut() override {
        cout << "DVD checked out successfully.\n";
    }

    void returnItem() override {
        cout << "DVD returned successfully.\n";
    }

    void displayDetails() override {
        cout << "Type: DVD\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Duration: " << duration << " minutes\n";
    }
};

/*  MAGAZINE CLASS  */
class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(string t, string a, string d, int issue)
        : LibraryItem(t, a, d) {
        if (issue <= 0)
            throw "Invalid Issue Number!";
        issueNumber = issue;
    }

    void checkOut() override {
        cout << "Magazine checked out successfully.\n";
    }

    void returnItem() override {
        cout << "Magazine returned successfully.\n";
    }

    void displayDetails() override {
        cout << "Type: Magazine\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Issue Number: " << issueNumber << endl;
    }
};

/*  MAIN FUNCTION  */
int main() {
    LibraryItem* library[MAX_ITEMS];
    int count = 0;
    int choice;

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. Display All Items\n";
        cout << "5. Check Out Item\n";
        cout << "6. Return Item\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        try {
            if (choice == 1 && count < MAX_ITEMS) {
                string t, a, d;
                int p;
                cin.ignore();
                cout << "Title: "; getline(cin, t);
                cout << "Author: "; getline(cin, a);
                cout << "Due Date: "; getline(cin, d);
                cout << "Pages: "; cin >> p;

                library[count++] = new Book(t, a, d, p);
            }
            else if (choice == 2 && count < MAX_ITEMS) {
                string t, a, d;
                int dur;
                cin.ignore();
                cout << "Title: "; getline(cin, t);
                cout << "Author: "; getline(cin, a);
                cout << "Due Date: "; getline(cin, d);
                cout << "Duration: "; cin >> dur;

                library[count++] = new DVD(t, a, d, dur);
            }
            else if (choice == 3 && count < MAX_ITEMS) {
                string t, a, d;
                int issue;
                cin.ignore();
                cout << "Title: "; getline(cin, t);
                cout << "Author: "; getline(cin, a);
                cout << "Due Date: "; getline(cin, d);
                cout << "Issue Number: "; cin >> issue;

                library[count++] = new Magazine(t, a, d, issue);
            }
            else if (choice == 4) {
                for (int i = 0; i < count; i++) {
                    library[i]->displayDetails();
                    cout << "-----------------\n";
                }
            }
            else if (choice == 5) {
                int index;
                cout << "Enter item number: ";
                cin >> index;
                library[index]->checkOut();
            }
            else if (choice == 6) {
                int index;
                cout << "Enter item number: ";
                cin >> index;
                library[index]->returnItem();
            }
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
        catch (...) {
            cout << "Unknown error occurred!\n";
        }

    } while (choice != 0);

    // Free memory
    for (int i = 0; i < count; i++) {
        delete library[i];
    }

    cout << "Program Ended.\n";
    return 0;
}