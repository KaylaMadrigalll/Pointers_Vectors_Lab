#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class Book
{
private:
    string title;
    string author;
    double price;

public:
    Book(const string& bookTitle, const string& bookAuthor, double bookPrice) : title(bookTitle), author(bookAuthor), price(bookPrice) {}
    void displayInfo() const
    {
        cout << "Title: \"" << title << "\", Author: " << author << ", Price: $" << fixed << setprecision(2) << price << endl;
    }
};

class Inventory
{
    private:
    vector<Book*> books;

    public:
    Inventory() = default;
    ~Inventory()
    {
        for (Book* bookPtr : books)
        {
            delete bookPtr;
        }
        books.clear();
    }
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    void addBook(Book* bookPtr)
    {
        if (bookPtr != nullptr)
        {
            books.push_back(bookPtr);
        }
    }

    void displayAll() const
    {
        if (books.empty())
        {
            cout << endl << "Inventory is empty..." << endl;
            return;
        }

        cout << endl << "     Current Inventory: " << books.size() << " books     " << endl;
        for (size_t i = 0; i < books.size(); ++i)
        {
            cout << "[" << i << "] ";
            books[i]->displayInfo();
        }
        cout << endl;
    }
    void removeBook(int index)
    {
        if (index < 0 || static_cast<size_t>(index) >= books.size())
        {
            cout << "Error: Invalid index. No book removed." << endl;
            return;
        }
        delete books[index];
        books.erase(books.begin() + index);

        cout << "Book at index " << index << " successfully removed." << endl;
    }
};

void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void printMenu()
{
    cout << endl << "     Book Inventory Menu     " << endl
    << "1. Add New Book" << endl
    << "2. Display All Books" << endl
    << "3. Remove Books" << endl
    << "4. Quit" << endl <<
        "Enter choice (1-4): ";

}

int main()
{
    Inventory store;
    int choice = 0;
    while (choice != 4)
    {
        printMenu();
        if (!(cin >> choice))
        {
            cout << "Invalid input... Please enter a number between 1 and 4." << endl;
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
            case 1:
                {
                    string title;
                    string author;
                    double price = 0.0;

                    cout << endl << "Enter book title: ";
                    getline(cin, title);

                    cout << "Enter price: $";
                    while (!(cin >> price) || price < 0.0)
                    {
                        cout << "Invalid price... Please enter a non-negative number: $";
                        clearInputBuffer();
                    }
                    clearInputBuffer();

                    Book* newBook = new Book(title, author, price);
                    store.addBook(newBook);

                    cout << "Book added to inventory successfully." << endl;
                    break;
                }
        case 2:
            store.displayAll();
            break;

            case 3:
                {
                    int index = -1;
                    cout << "Enter index of the book to remove: ";
                    if (cin >> index)
                    {
                        store.removeBook(index);
                    } else
                    {
                        cout << "Invalid input... Index must be an integer." << endl;
                    }
                    clearInputBuffer();
                    break;
                }
        case 4:
            cout << endl << "Exiting inventory system..." << endl;
            break;

        default:
            cout << "Invalid choice... Please select an option from 1 to 4." << endl;
            break;
        }
    }

    return 0;
}