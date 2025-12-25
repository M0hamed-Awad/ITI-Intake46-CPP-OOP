#include <iostream>
#include <vector>

using namespace std;

// =========================================== Author =========================================== //

// Part with Book

class Author
{
    string name;
    string nationality;

public:
    Author(string authorName, string authorNationality)
        :   name(authorName),
            nationality(authorNationality) {}

    string getName()
    {
        return name;
    }

    string getNationality()
    {
        return nationality;
    }
};

// =========================================== Book =========================================== //

// Composition between Book and Author ====> Book ("Owns") an Author

// Whole with Author, Part with Library

class Book
{
    string title;
    int publish_year;
    Author author; // Static Allocation

public:
    Book(string bookTitle, int bookPY, string authorName, string authorNationality)
        :title(bookTitle), publish_year(bookPY), author(authorName, authorNationality) {}

    string getTitle()
    {
        return title;
    }

    int getPublishYear()
    {
        return publish_year;
    }

    string getAuthorName()
    {
        return author.getName();
    }

    string getAuthorNationality()
    {
        return author.getNationality();
    }
};

// =========================================== Library =========================================== //

// Aggregation between Book and Library ====> Library ("Has") Books

// Whole with Book

class Library
{
    vector<Book> books;

public:
    void addBook(Book &b)
    {
        books.push_back(b);
    }

    void listBooks()
    {
        cout << "\n--- Library Books ---" << endl;
        for (Book b : books)
        {
            cout << b.getTitle() << " authored by: " << b.getAuthorName()
                 << " in: " << b.getPublishYear() << endl;
        }
    }
};

// =========================================== Member =========================================== //

// Association between Member and Book ====> Member ("Uses") Books

class Member
{
    string name;
    int id;
public:
    Member()=default;

    Member(string memberName,int memberId): name(memberName), id(memberId) {}

    void borrowBook(Book &b)
    {
        cout<<"Member: "<< name <<" borrowed { "<< b.getTitle() << " }" << endl;
    }

};

int main()
{
    cout << "--- Welcome to the Library! ---" << endl;

    // Create Different Books
    Book b1("The Great Gatsby", 1925, "F. Scott Fitzgerald", "American");
    Book b2("Crime and Punishment", 1866, "Fyodor Dostoevsky", "Russian");
    Book b3("One Hundred Years of Solitude", 1967, "Gabriel Garcia Marquez", "Colombian");

    // Create the Library and add the Books to it
    cout << "\n\n==========================================================\n\n";
    Library lib;
    lib.addBook(b1);
    lib.addBook(b2);
    lib.addBook(b3);
    lib.listBooks();

    // Creating Members and allow them to "Use" or Borrow some Books
    cout << "\n\n==========================================================\n\n";
    Member m1("Ahmed", 55);
    Member m2("Sherry", 66);
    m1.borrowBook(b1);
    m2.borrowBook(b2);

    // Copy Constructor
    cout << "\n\n==========================================================\n\n";
    Book b4(b1);
    cout << b4.getTitle() << endl;

    // Copy Assignment Operator
    b2 = b3;
    cout << b2.getTitle() << endl;

    cout << "\n--- End of Program ---" << endl;
    return 0;
}
