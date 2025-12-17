#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>   // for table formatting
#include <cctype>
using namespace std;

// ------------------- ENUM FOR GENRE -------------------
enum class Genre { fiction, nonfiction, periodical, biography, children };

string genreToString(Genre g) {
    switch (g) {
        case Genre::fiction: return "Fiction";
        case Genre::nonfiction: return "Nonfiction";
        case Genre::periodical: return "Periodical";
        case Genre::biography: return "Biography";
        case Genre::children: return "Children";
        default: return "Unknown";
    }
}

// ------------------- CLASS BOOK -------------------
class Book {
private:
    string ISBN;
    string Title;
    string Author;
    int Copyright_date;
    bool Checked_out;
    Genre genre;

public:
    Book(string isbn, string title, string author, int copyright, Genre g)
        : ISBN(isbn), Title(title), Author(author),
          Copyright_date(copyright), Checked_out(false), genre(g) {}

    string getISBN() const { return ISBN; }
    string getTitle() const { return Title; }
    string getAuthor() const { return Author; }
    int getCopyrightDate() const { return Copyright_date; }
    bool isCheckedOut() const { return Checked_out; }
    Genre getGenre() const { return genre; }

    void checkOut() { Checked_out = true; }
    void checkIn() { Checked_out = false; }
};

// ------------------- CLASS PATRON -------------------
class Patron {
private:
    string User_name;
    string Card_number;
    int Owed_fees;

public:
    Patron(string name, string card, int fees = 0)
        : User_name(name), Card_number(card), Owed_fees(fees) {}

    string getUserName() const { return User_name; }
    string getCardNumber() const { return Card_number; }
    int getOwedFees() const { return Owed_fees; }
    bool owesFees() const { return Owed_fees > 0; }
    void setFees(int fees) { Owed_fees = fees; }
};

// ------------------- CLASS TRANSACTION -------------------
class Transaction {
private:
    Book book;
    Patron patron;
    string activity;
    string date;

public:
    Transaction(const Book& b, const Patron& p, const string& act, const string& d)
        : book(b), patron(p), activity(act), date(d) {}

    string getActivity() const { return activity; }
    string getDate() const { return date; }
    const Book& getBook() const { return book; }
    const Patron& getPatron() const { return patron; }
};

// ------------------- CLASS LIBRARY -------------------
class Library {
private:
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    vector<Book>::iterator findBookByISBN(const string& isbn) {
        return find_if(books.begin(), books.end(),
                       [&](const Book& b){ return b.getISBN() == isbn; });
    }
    vector<Patron>::iterator findPatronByCard(const string& card) {
        return find_if(patrons.begin(), patrons.end(),
                       [&](const Patron& p){ return p.getCardNumber() == card; });
    }

public:
    void addBook(const Book& b) { books.push_back(b); }
    void addPatron(const Patron& p) { patrons.push_back(p); }

    void checkOutBook(const string& isbn, const string& card, const string& date) {
        auto bookIt = findBookByISBN(isbn);
        if (bookIt == books.end()) { cout << "Error: Book not found.\n"; return; }

        auto patronIt = findPatronByCard(card);
        if (patronIt == patrons.end()) { cout << "Error: Patron not found.\n"; return; }

        if (patronIt->owesFees()) { cout << "Error: Patron owes fees, cannot check out.\n"; return; }
        if (bookIt->isCheckedOut()) { cout << "Error: Book already checked out.\n"; return; }

        bookIt->checkOut();
        transactions.emplace_back(*bookIt, *patronIt, "Check Out", date);
        cout << "Checkout successful.\n";
    }

    void checkInBook(const string& isbn, const string& card, const string& date) {
        auto bookIt = findBookByISBN(isbn);
        if (bookIt == books.end()) { cout << "Error: Book not found.\n"; return; }

        auto patronIt = findPatronByCard(card);
        if (patronIt == patrons.end()) { cout << "Error: Patron not found.\n"; return; }

        if (!bookIt->isCheckedOut()) { cout << "Error: Book is not checked out.\n"; return; }

        bookIt->checkIn();
        transactions.emplace_back(*bookIt, *patronIt, "Check In", date);
        cout << "Check-in successful.\n";
    }

    void displayTransactions() const {
        if (transactions.empty()) {
            cout << "No transactions yet.\n";
            return;
        }
        cout << left << setw(25) << "Book Title"
             << setw(15) << "ISBN"
             << setw(20) << "Patron"
             << setw(15) << "Card"
             << setw(12) << "Activity"
             << setw(12) << "Date" << "\n";
        cout << string(99, '-') << "\n";

        for (const auto& t : transactions) {
            cout << left << setw(25) << t.getBook().getTitle()
                 << setw(15) << t.getBook().getISBN()
                 << setw(20) << t.getPatron().getUserName()
                 << setw(15) << t.getPatron().getCardNumber()
                 << setw(12) << t.getActivity()
                 << setw(12) << t.getDate()
                 << "\n";
        }
    }

    void showPatronsWithFees() const {
        cout << left << setw(20) << "Name"
             << setw(15) << "Card Number"
             << setw(10) << "Fees" << "\n";
        cout << string(45, '-') << "\n";

        bool any = false;
        for (const auto& p : patrons) {
            if (p.owesFees()) {
                cout << left << setw(20) << p.getUserName()
                     << setw(15) << p.getCardNumber()
                     << setw(10) << p.getOwedFees()
                     << "\n";
                any = true;
            }
        }
        if (!any) cout << "None.\n";
    }

    void displayAllBooks() const {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        cout << left << setw(15) << "ISBN"
             << setw(25) << "Title"
             << setw(20) << "Author"
             << setw(12) << "Genre"
             << setw(12) << "Status" << "\n";
        cout << string(84, '-') << "\n";

        for (const auto& b : books) {
            cout << left << setw(15) << b.getISBN()
                 << setw(25) << b.getTitle()
                 << setw(20) << b.getAuthor()
                 << setw(12) << genreToString(b.getGenre())
                 << setw(12) << (b.isCheckedOut() ? "Checked Out" : "Available")
                 << "\n";
        }
    }

    void addBookInteractive() {
        string isbn, title, author, genreStr;
        int year;
        cout << "Enter ISBN: "; getline(cin, isbn);
        cout << "Enter Title: "; getline(cin, title);
        cout << "Enter Author: "; getline(cin, author);
        cout << "Enter Copyright Year: ";
        if (!(cin >> year)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid year.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Genre (fiction, nonfiction, periodical, biography, children): ";
        getline(cin, genreStr);

        transform(genreStr.begin(), genreStr.end(), genreStr.begin(),
                  [](unsigned char c){ return static_cast<char>(tolower(c)); });

        Genre g;
        if (genreStr == "fiction") g = Genre::fiction;
        else if (genreStr == "nonfiction") g = Genre::nonfiction;
        else if (genreStr == "periodical") g = Genre::periodical;
        else if (genreStr == "biography") g = Genre::biography;
        else if (genreStr == "children") g = Genre::children;
        else { cout << "Invalid genre.\n"; return; }

        addBook(Book(isbn, title, author, year, g));
        cout << "Book added successfully!\n";
    }

    void displayAllPatrons() const {
        if (patrons.empty()) {
            cout << "No patrons registered.\n";
            return;
        }
        cout << left << setw(20) << "Name"
             << setw(15) << "Card Number"
             << setw(10) << "Fees" << "\n";
        cout << string(45, '-') << "\n";

        for (const auto& p : patrons) {
            cout << left << setw(20) << p.getUserName()
                 << setw(15) << p.getCardNumber()
                 << setw(10) << p.getOwedFees()
                 << "\n";
        }
    }

    void updatePatronFees() {
        string card;
        cout << "Enter Patron Card Number: ";
        getline(cin, card);
        auto patronIt = findPatronByCard(card);
        if (patronIt == patrons.end()) {
            cout << "Patron not found.\n";
            return;
        }
        int newFees;
        cout << "Enter new fee amount: ";
        if (!(cin >> newFees)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid fee amount.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        patronIt->setFees(newFees);
        cout << "Fees updated successfully.\n";
    }

    void addPatronInteractive() {
        string name, card;
        int fees = 0;
        cout << "Enter Patron Name: "; getline(cin, name);
        cout << "Enter Patron Card Number: "; getline(cin, card);
        cout << "Enter initial fees (0 if none): ";
        if (!(cin >> fees)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid fees value.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        addPatron(Patron(name, card, fees));
        cout << "Patron added successfully.\n";
    }
};

// ------------------- MAIN FUNCTION -------------------
int main() {
    Library lib;

    // Preloaded books
    lib.addBook(Book("SCI001", "A Brief History of Time", "Stephen Hawking", 1988, Genre::nonfiction));
    lib.addBook(Book("SCI002", "Cosmos", "Carl Sagan", 1980, Genre::nonfiction));
    lib.addBook(Book("BIO001", "Long Walk to Freedom", "Nelson Mandela", 1994, Genre::biography));
    lib.addBook(Book("STORY001", "The Alchemist", "Paulo Coelho", 1988, Genre::fiction));
    lib.addBook(Book("CHILD001", "Charlotte's Web", "E.B. White", 1952, Genre::children));

    // Preloaded patrons
    lib.addPatron(Patron("Alice", "C001", 0));
    lib.addPatron(Patron("Bob", "C002", 20));
    lib.addPatron(Patron("Clara", "C003", 0));

    cout << "=== Welcome to the Library Manager ===\n";

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Check out a book\n";
        cout << "2. Check in a book\n";
        cout << "3. Show all transactions\n";
        cout << "4. Show patrons who owe fees\n";
        cout << "5. Exit\n";
        cout << "6. Show all books\n";
        cout << "7. Add a new book\n";
        cout << "8. Show all patrons\n";
        cout << "9. Update/clear a patron's fees\n";
        cout << "10. Add a new patron\n";
        cout << "Choose option: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            string isbn, card, date;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter Patron Card Number: "; getline(cin, card);
            cout << "Enter Date (YYYY-MM-DD): "; getline(cin, date);
            lib.checkOutBook(isbn, card, date);
        } else if (choice == 2) {
            string isbn, card, date;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter Patron Card Number: "; getline(cin, card);
            cout << "Enter Date (YYYY-MM-DD): "; getline(cin, date);
            lib.checkInBook(isbn, card, date);
        } else if (choice == 3) {
            lib.displayTransactions();
        } else if (choice == 4) {
            lib.showPatronsWithFees();
        } else if (choice == 5) {
            cout << "Goodbye!\n";
            break;
        } else if (choice == 6) {
            lib.displayAllBooks();
        } else if (choice == 7) {
            lib.addBookInteractive();
        } else if (choice == 8) {
            lib.displayAllPatrons();
        } else if (choice == 9) {
            lib.updatePatronFees();
        } else if (choice == 10) {
            lib.addPatronInteractive();
        } else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}
