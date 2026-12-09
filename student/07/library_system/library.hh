/*
#############################################################################
# COMP.CS.110 Programming 2: Autumn 2026                                    #
# Project2: Library                                                         #
# File: library.hh                                                          #
# Description: Library system that can be used to look at books and         #
#       borrower accounts. Students should expand this system to handle     #
#       loaning as well.                                                    #
# Notes: * This is a part of an exercise program                            #
#        * Student's aren't allowed to alter public interface!              #
#        * All changes to private side are allowed.                         #
#############################################################################
*/

#ifndef LIBRARY_HH
#define LIBRARY_HH

#include "book.hh"
#include "person.hh"
#include "loan.hh"
#include <string>
#include <vector>
#include <map>

using namespace std;

using Params = const vector<string>&;

class Library
{
public:
    Library();

    ~Library();    

    /**
     * @brief add_book
     * @param title
     * @param authors
     * @param description
     * @param genres
     * Add a book into the library datastructure.
     */
    bool add_book(const string& title, const vector<string> authors,
                  const string& description, const set<string> genres = {});

    /**
     * @brief add_borrower
     * @param name
     * @param email
     * @param address
     * Add a borrower account into the library.
     */
    void add_borrower(const string& name, const string& email = "",
                      const string& address = "");

    /**
     * @brief all_books
     * @param params: an empty vector
     * @param output
     * Print only the titles of all books.
     */
    void all_books(Params params, ostream &output);

    /**
     * @brief all_books_with_info
     * @param params: an empty vector
     * @param output
     * Print all books with additional information.
     */
    void all_books_with_info(Params params, ostream &output);

    /**
     * @brief all_borrowers
     * @param params: an empty vector
     * @param output
     * Print all borrowers' names.
     */
    void all_borrowers(Params params, ostream &output);

    /**
     * @brief all_borrowers_with_info
     * @param params: an empty vector
     * @param output
     * Print all borrowers with additional information.
     */
    void all_borrowers_with_info(Params params, ostream &output);

    /**
     * @brief set_date
     * @param params: vector consisting of three numeric strings
     * @param output
     * Set today's date to given date (values found from the params vector).
     */
    void set_date(Params params, ostream &output);

    /**
     * @brief advance_date
     * @param params: vector consisting of one numeric string
     * @param output
     * Advance today's date by the value found from the params vector.
     */
    void advance_date(Params params, ostream &output);

    // TODO: Implementations are missing from the functions below

    /**
     * @brief loaned_books
     * @param params: an empty vector
     * @param output
     * Print all loaned books in the format:
     * "title : borrower : due date : is late"
     * If there's no loans, print nothing.
     */
    void loaned_books(Params params, ostream &output);

    /**
     * @brief loans_by
     * @param params: vector consisting of a string: the name of the borrower
     * @param output
     * Print all books loaned by borrower in the format:
     * "title : due date : is late "
     * If borrower can't be found, print an appropriate error.
     */
    void loans_by(Params params, ostream &output);

    /**
     * @brief loan
     * @param params: vector consisting of two strings:
     * the book title and the name of the borrower
     * @param output
     * Loan a book with title and set the borrower as borrower_id.
     * If book/borrower can't be found, or book is already loaned, print
     * an appropriate error.
     */
    void loan(Params params, ostream &output);

    /**
     * @brief renew_loan
     * @param params: vector consisting of a string: the book title
     * @param output
     * Renew the the given book if there's renewals remaining.
     * Print an appropriate message about the success or failure of renewal.
     */
    void renew_loan(Params params, ostream &output);

    /**
     * @brief return_loan
     * @param params: vector consisting of a string: the book title
     * @param output
     * Return a the given book.
     * Print an appropriate message about the success or failure of return.
     */
    void return_loan(Params params, ostream &output);


private:
    // All books in the library system.
    map<string, shared_ptr<Book>> books_;

    // All accounts of borrowers.
    map<string, shared_ptr<Person>> accounts_;

    // All the current loans, in the order they were made
        vector<shared_ptr<Loan>> loans_;

        // Finds a book by its title. If there's no such book, prints an
        // error message and retruns nullptr.
        shared_ptr<Book> find_book(const string& title, ostream& output) const;

        // Same as find_book but for borrowers. Prints an error and returns
        // nullptr if the account doesn't exsist.
        shared_ptr<Person> find_account(const string& name,
                                        ostream& output) const;

        // True if the book is currently loaned to someone
        bool is_loaned(const shared_ptr<Book>& book) const;

        // Finds the loan of the book with the given title. If the book or
        // it's loan can't be found, prints an error and returns loans_.end()
        vector<shared_ptr<Loan>>::iterator find_loan(const string& title,
                                                     ostream& output);
};

#endif // LIBRARY_HH
