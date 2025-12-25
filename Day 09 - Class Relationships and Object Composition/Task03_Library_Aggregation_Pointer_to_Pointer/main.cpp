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
        :   name{authorName},
            nationality{authorNationality} {}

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
    Author* author; // Dynamic Allocation

public:
    Book(string bookTitle, int bookPY, string authorName, string authorNationality)
        :title(bookTitle), publish_year(bookPY)
    {
        author= new Author(authorName,authorNationality);   // Dynamic Allocation
    }

    // Copy Constructor
    Book(const Book& other)
    {
        this ->title = other.title;
        this ->publish_year = other.publish_year;
        this ->author = new Author(other.author->getName(), other.author->getNationality());

        cout << "Copy Constructor called!" << endl;
    }

    // Copy Assignment Operator
    Book& operator=(const Book& other)
    {
        // No Self Assignment
        if (this == &other)
        {
            return *this;
        }

        delete author;

        this ->title = other.title;
        this ->publish_year = other.publish_year;
        this ->author = new Author(other.author->getName(), other.author->getNationality());

        cout << "Copy Assignment Operator called!" << endl;
        return *this;
    }

    string getTitle()
    {
        return title;
    }

    int getPubYear()
    {
        return publish_year;
    }

    string getAuthorName()
    {
        return author->getName();
    }

    string getAuthorNationality()
    {
        return author->getNationality();
    }

    // Destructor
    ~Book()
    {
        cout << "Destructor is called for Book with Author name: " << author->getName() << "!" << endl;
        delete author;   // MUST delete the [Author] when deleting the [Book] ===> Composition
    }
};

// =========================================== Library =========================================== //

// Aggregation between Book and Library ====> Library ("Has") Books

// Whole with Book

class Library
{
    // Pointer to Pointers
    Book** books;
    int size;
    int capacity;

public:
    Library(int initialCapacity): size(0), capacity(initialCapacity)
    {
        books = new Book*[capacity];
    }

    // Copy Constructor
    Library(const Library& other)
    {
        this ->size = other.size;
        this ->capacity = other.capacity;
        this ->books = new Book*[capacity];

        for(int i = 0; i < size; i++)
        {
            books[i] = other.books[i];
        }

        cout << "Copy Constructor called!" << endl;
    }

    // Copy Assignment Operator
    Library& operator=(const Library& other)
    {
        // No Self Assignment
        if (this == &other)
        {
            return *this;
        }

        delete[] books;

        this ->size = other.size;
        this ->capacity = other.capacity;
        this ->books = new Book*[capacity];

        for(int i = 0; i < size; i++)
        {
            books[i] = other.books[i];
        }

        cout << "Copy Assignment Operator called!" << endl;
        return *this;
    }

    void addBooks(Book* b)
    {
        if (!(size == capacity))
        {
            books[size] = b;
            size++;
        }
        else
        {
            cout << "\nThere is not Space for New Books to be Added in the Library!\n";
        }
    }

    void listBooks()
    {
        cout << "\n--- Library Books ---" << endl;
        for(int i = 0; i < size; i++)
        {
            cout << "\"" << books[i]->getTitle() << "\"" << " authored by: " << books[i]->getAuthorName()
                 << " in: " << books[i]->getPubYear() << endl;
        }
    }

    ~Library()
    {
        delete[] books; // ONLY delete the array of pointers, NOT the books themselves (Aggregation).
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
        cout<<"Member: "<< name <<" borrowed "<< b.getTitle() << endl;
    }

};

int main()
{
    cout << "--- Welcome to the Library! ---" << endl;

    // Create the books on their own
    Book b1("The Great Gatsby", 1925, "F. Scott Fitzgerald", "American");
    Book b2("Crime and Punishment", 1866, "Fyodor Dostoevsky", "Russian");
    Book b3("One Hundred Years of Solitude", 1967, "Gabriel Garcia Marquez", "Colombian");

    // Library "has" books (Aggregation)
    cout << "\n\n==========================================================\n\n";
    Library lib(20);
    lib.addBooks(&b1);
    lib.addBooks(&b2);
    lib.addBooks(&b3);
    lib.listBooks();

    cout << "\n\n==========================================================\n\n";
    Member m1("Ahmed", 55);
    Member m2("Sherry", 66);
    m1.borrowBook(b1);
    m2.borrowBook(b2);

    // Testing Copy Functions
    cout << "\n\n==========================================================\n\n";
    Book b4(b1); // Copy Constructor
    cout << b4.getTitle() << endl;

    b2 = b3;      // Copy Assignment
    cout << b2.getTitle() << endl;

    cout << "\n--- End of Program ---" << endl;
    return 0;
}
