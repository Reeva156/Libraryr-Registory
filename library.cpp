#include <iostream>
#include <string>

using namespace std;

// ==========================================
// 1. BASE CLASS
// ==========================================

class LibraryItem {
public:
    string title;
    string author;
    string dueDate; // Variable to store the due date

    // DEFAULT CONSTRUCTOR used automatically

    // Pure Virtual Functions
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;
};

// ==========================================
// 2. DERIVED CLASS: BOOK
// ==========================================

class Book : public LibraryItem {
public:
    void checkOut() {
        // Since we set the date during "Add", we just show a message here.
        cout << ">> Processing Check OUT for Book: " << title << endl;
    }

    void returnItem() {
        dueDate = ""; // Clear the due date
        cout << ">> Returned Book: " << title << endl;
    }

    void displayDetails() {
        cout <<"[DVD] Title:  \n" << title ;
        cout<< "Author :  " << author;
        if (dueDate != "") {
            cout << " | Due: " << dueDate;
        }
        cout << endl;
    }
};

// ==========================================
// 3. DERIVED CLASS: DVD
// ==========================================

class DVD : public LibraryItem {
public:
    int duration;

    void checkOut() {
        cout << ">> Processing Check OUT for DVD: " << title << endl;
    }

    void returnItem() {
        dueDate = ""; 
        cout << ">> Returned DVD: " << title << endl;
    }

    void displayDetails() {
        cout <<"[DVD] Title:  \n" << title ;
        cout<< "Author :  " << author;
        cout<< "Duration(" << duration << " mins)";
        if (dueDate != "") {
            cout << " | Due: " << dueDate;
        }
        cout << endl;
    }
};

int main() {
    LibraryItem* items[10]; 
    int count = 0;
    
    int choice;
    string t, a, date;
    int d;

    while (true) {
        cout << "\n1. Add Book\n2. Add DVD\n3. Show All\n4. Checkout\n5. Return\n6. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Title: "; cin >> t;
            cout << "Author: "; cin >> a;
            cout << "Due Date: "; cin >> date; 

            items[count] = new Book(); 
            
            items[count]->title = t;
            items[count]->author = a;
            items[count]->dueDate = date;
            
            count++;
        }
        else if (choice == 2) {
            cout << "Title: "; cin >> t;
            cout << "Director: "; cin >> a;
            cout << "Duration: "; cin >> d;

            items[count] = new DVD();
            
            items[count]->title = t;
            items[count]->author = a;

            items[count]->dueDate = ""; 
            ((DVD*)items[count])->duration = d;
            
            count++;
        }
        else if (choice == 3) {
            cout << "--- Library List ---" << endl;
            for (int k = 0; k < count; k++) {
                items[k]->displayDetails();
            }
        }
        else if (choice == 4) {
            cout << "Enter Title to Checkout: ";
            cin >> t;
            for (int k = 0; k < count; k++) {
                if (items[k]->title == t) {
                    items[k]->checkOut();
                }
            }
        }
        else if (choice == 5) {
            cout << "Enter Title to Return: ";
            cin >> t;
            for (int k = 0; k < count; k++) {
                if (items[k]->title == t) {
                    items[k]->returnItem();
                }
            }
        }
        else if (choice == 6) {
            break;
        }
    }

    for (int k = 0; k < count; k++) {
        delete items[k];
    }

    return 0;
}