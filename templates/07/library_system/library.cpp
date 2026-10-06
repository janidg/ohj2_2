#include "library.hh"
#include "date.hh"
#include <iostream>

// Error messages.
const string MISSING_AUTHOR_ERROR = "Error: Book must have at least one author."s;
const string DUPLICATE_PERSON_ERROR = "Error: People should have unique names."s;
const string CANT_FIND_BOOK_ERROR = "Error: Can't find book with given title."s;
const string CANT_FIND_ACCOUNT_ERROR = "Error: Can't find account with given name."s;
const string ALREADY_LOANED_ERROR = "Error: Book is already loaned."s;
const string LOAN_NOT_FOUND_ERROR = "Error: Loan can't be found from the system."s;

// And additional prints.
const string RETURN_SUCCESSFUL = "Return was completed successfully."s;
const string LOAN_INFO = "Book title : Borrower : Due date : Is late"s;
const string SEPARATOR_LINE = "--------------------------------------------"s;

Library::Library():
    books_({}),
    accounts_({})
{
}

Library::~Library()
{
}

void Library::all_books(Params, ostream &output)
{
    for ( const auto& book : books_ ){
        output << book.first << endl;
    }
}

void Library::all_books_with_info(Params, ostream &output)
{
    output << SEPARATOR_LINE << endl;
    for ( const auto& book : books_ ){
        book.second->print_info(output);
        output << SEPARATOR_LINE << endl;
    }
}

void Library::all_borrowers(Params, ostream &output)
{
    for ( const auto& borrower : accounts_ ){
        output << borrower.first << endl;
    }
}

void Library::all_borrowers_with_info(Params, ostream &output)
{
    output << SEPARATOR_LINE << endl;
    for ( auto& borrower : accounts_ ){
        borrower.second->print_info(output);
        output << SEPARATOR_LINE << endl;
    }
}

bool Library::add_book(const string &title, const vector<string> authors,
                       const string &description, const set<string> genres)
{
    if ( authors.empty() ){
        cout << MISSING_AUTHOR_ERROR << endl;
        return false;
    }
    vector<shared_ptr<Person>> author_ptrs;
    for ( string author : authors ){
        shared_ptr<Person> n_person = make_shared<Person>(author, "", "");
        author_ptrs.push_back(n_person);
    }
    shared_ptr<Book> n_book = make_shared<Book>(title, author_ptrs,
                                                description, genres);
    books_.insert({title, n_book});
    return true;
}

void Library::add_borrower(const string &name, const string &email,
                           const string &address)
{
    if ( accounts_.find(name) != accounts_.end() ){
        cout << DUPLICATE_PERSON_ERROR << endl;
        return;
    }

    shared_ptr<Person> n_person = make_shared<Person>(name, email, address);
    accounts_.insert({name, n_person});
}

void Library::set_date(Params params, ostream &output)
{
    today.set(stoi(params.at(0)), stoi(params.at(1)), stoi(params.at(2)));
    today.show_today(output);
}

void Library::advance_date(Params params, ostream &output)
{
    today.advance_by(stoi(params.at(0)));
    today.show_today(output);
}

// TODO: Implement the functions below

void Library::loaned_books(Params, ostream &output)
{

}

void Library::loans_by(Params params, ostream &output)
{

}

void Library::loan(Params params, ostream &output)
{

}

void Library::renew_loan(Params params, ostream &output)
{

}

void Library::return_loan(Params params, ostream &output)
{

}


