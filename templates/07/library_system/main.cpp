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

