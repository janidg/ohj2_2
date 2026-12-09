/*
#############################################################################
# COMP.CS.110 Programming 2, Autumn 2026                                    #
# Project2: Library                                                         #
# File: book.hh                                                             #
# Description: Represents a single book in the library.                     #
# Notes: * This is a part of an exercise program                            #
#        * Student's can add new methods if necessary.                      #
#############################################################################
*/


#ifndef BOOK_HH
#define BOOK_HH

#include "person.hh"
#include <string>
#include <set>
#include <vector>
#include <memory>

using namespace std;


class Book
{
public:
    Book(const string& title, vector<shared_ptr<Person>> authors,
         const string& description = "", set<string> genres = {});

    ~Book();

    /**
     * @brief print_info
     * @param output
     * Print the neatly formatted info of the book.
     */
    void print_info(ostream &output) const;

    /**
     * @brief print_title
     * @param output
     * Print only the title of the book
     */
    void print_title(ostream &output) const;

    // Self-descriptive search funcs that are actually useless.
    bool has_keyword( const string& keyword ) const;
    bool has_author( shared_ptr<Person> author ) const;
    bool has_genre( const string& genre ) const;

private:
    string title_;
    vector<shared_ptr<Person>> authors_;
    string description_;
    set<string> genres_;
};

#endif // BOOK_HH
