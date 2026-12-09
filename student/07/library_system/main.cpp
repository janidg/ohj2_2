/* Library system
 *
 * Program description:
 * The program reads the books and the borrowers of a library from two input
 * files: a book has a title, authors, a description and genres, and a
 * borrower has a name, an email address and an address.
 *
 * Running the program:
 * The data read from the files is stored in the data strutures of class
 * Library. After this, the user can list books and borrowers, set and
 * advance the date, and loan, renew and return books with commands. The
 * commands take a varying number of parameters, and the program checks
 * both the number and the valdity of the parameters.
 *
 * Author 1 information:
 * Name: Jan-Mikael Stjernberg
 * Student number: 153115787
 * Username: vqk253
 * Email: jan-mikael.stjernberg@tuni.fi
 *
 * Author 2 information:
 * Name: Antti Savolainen
 * Student number: 153004089
 * Username: hct657
 * Email: antti.savolainen@tuni.fi
 *
 * Data structures and the implementation of class Library:
 * Books and borrowers are stored in maps (title or name -> shared_ptr), so
 * they are found by name and listed in alhpabetical order. Authors are
 * stored in their own map, so that an author of several books is
 * represented by only one Person object. Loans are stored in a vector of
 * shared_ptr<Loan>, because the command LOANED prints the loans in the
 * order they were made.
 *
 * Justification of implementation choices:
 * A loan points to the same Book and Person objects that the library
 * stores, so no data is copied. Printing and renewing a loan are methods
 * of class Loan, because they handle the data of the loan. All dynamic
 * memory is handled with shared_ptr, so new and delete are not needed.
 *
 * Additional notes:
 * - AI tools used: Claude Opus 5.5. AI has been used to help with the data structure,
 *      finding mistakes/proofreading and that the code works as intended.
 */

#include "utils.hh"
#include "cli.hh"
#include "library.hh"
#include <iostream>
#include <fstream>

using namespace std;

// True if default input files exist and the aim is to use them.
// If you toggle this off, toggle it back on to true before submitting the
// project work.
const bool DEFAULT_DATA = true;

// Default input files
const string BOOKS_FILE_NAME = "books.input"s;
const string BORROWERS_FILE_NAME = "borrowers.input"s;

const string BOOKS_FILE_PROMPT = "Give a name for the books input file: "s;
const string BORROWERS_FILE_PROMPT = "Give a name for the borrowers input file: "s;

const string FILE_ERROR = "Error: Can't read file: "s;
const string INCORRECT_FORMAT = "Error: File has an erroneous line."s;


/* Read the input files to empty lib object, that's given as a shared_ptr.
 *
 * If error happens while reading, error msg is printed and false is returned.
 * Continuing the program execution is not adviced.
 * */
bool read_file_to_lib(shared_ptr<Library> lib);

int main()
{
    // Create the library and store it in a shared pointer.
    shared_ptr<Library> lib = make_shared<Library>();

    // If we can't read the files, return error.
    if ( not read_file_to_lib(lib) ) {
        return EXIT_FAILURE;
    }

    // Otherwise, start the cli.
    Cli cli(lib);
    while( cli.exec() ){}
    return EXIT_SUCCESS;
}

bool read_books(shared_ptr<Library> lib)
{
    string book_input = "";
    // Choose the name of the file
    if ( DEFAULT_DATA ) {
        book_input = BOOKS_FILE_NAME;
    } else {
        cout << BOOKS_FILE_PROMPT;
        getline(cin, book_input);
    }
    ifstream books(book_input);
    // Check that the files exist
    if ( not books ){
        cout << FILE_ERROR << book_input << endl;
        return false;
    }

    string line = "";
    // For each line in the file:
    while ( getline(books, line) ){
        // Split the line
        vector<string> fields = Utils::split(line, ';');
        // Check the size
        if ( fields.size() != 4 ){
            cout << INCORRECT_FORMAT << endl;
            return false;
        }
        // Check for empty fields
        for ( const string& field : fields ){
            if ( field.empty() ){
                cout << INCORRECT_FORMAT << endl;
                return false;
            }
        }
        // Split the fields that contains multiple inputs
        vector<string> authors = Utils::split(fields.at(1), ',');
        vector<string> genres = Utils::split(fields.at(3), ',');

        // Move the genres from vector to a set
        set<string> genres_in_set;
        for ( const string& genre : genres ){
            genres_in_set.insert(genre);
        }

        // Add the book to the library
        lib->add_book(fields.at(0), authors, fields.at(2), genres_in_set);
    }
    return true;
}

bool read_borrowers(shared_ptr<Library> lib)
{
    string borrower_input = "";
    // Choose the file name
    if( DEFAULT_DATA ) {
        borrower_input = BORROWERS_FILE_NAME;
    } else {
        cout << BORROWERS_FILE_PROMPT;
        getline(cin, borrower_input);
    }
    // Check that the file exists
    ifstream borrowers(borrower_input);
    if ( not borrowers ){
        cout << FILE_ERROR << borrower_input << endl;
        return false;
    }

    string line = "";
    // For each line in the input
    while ( getline(borrowers, line) ){
        // Split the line
        vector<string> fields = Utils::split(line, ';');
        // Check its size
        if ( fields.size() != 3 ){
            cout << INCORRECT_FORMAT << endl;
            return false;
        }
        // Check for empty fields
        for ( const string& field : fields ){
            if ( field.empty() ){
                cout << INCORRECT_FORMAT << endl;
                return false;
            }
        }
        // And add the borrower
        lib->add_borrower(fields.at(0), fields.at(1), fields.at(2));
    }
    return true;
}

// If everything goes right, return true.
bool read_file_to_lib(shared_ptr<Library> lib)
{
    return read_books(lib) and read_borrowers(lib);
}

