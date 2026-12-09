#include "library.hh"
#include "date.hh"
#include <iostream>

// Error messages.
const string MISSING_AUTHOR_ERROR = "Error: Book must have at least one author."s;
const string DUPLICATE_PERSON_ERROR = "Error: People should have unique names."s;
const string CANT_FIND_BOOK_ERROR = "Error: Can't find book with given title."s;
const string CANT_FIND_ACCOUNT_ERROR = "Error: Can't find account with given name."s;
const string ALREADY_LOANED_ERROR = "Error: Book is already loaned."s;
const string OUT_OF_RENEWALS_ERROR = "Error: Loan is out of renewals."s;
const string LOAN_NOT_FOUND_ERROR = "Error: Loan can't be found from the system."s;

// And additional prints.
const string RETURN_SUCCESSFUL = "Return was completed successfully."s;
const string RENEWAL_SUCCESSFUL = "Renewal was successful. New due date: "s;
const string LOAN_INFO = "Book title : Borrower : Due date : Is late"s;
const string SEPARATOR_LINE = "--------------------------------------------"s;

Library::Library():
    books_({}),
    accounts_({}),
    loans_({})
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
    if ( loans_.empty() ){
        return;
    }
    output << LOAN_INFO << endl;
    for ( const auto& loan : loans_ ){
        loan->print_info(output, true);
    }
}

void Library::loans_by(Params params, ostream &output)
{
    shared_ptr<Person> borrower = find_account(params.at(0), output);
    if ( borrower == nullptr ){
        return;
    }
    for ( const auto& loan : loans_ ){
        if ( loan->is_loaned_by(borrower) ){
            loan->print_info(output, false);
        }
    }
}

void Library::loan(Params params, ostream &output)
{
    shared_ptr<Book> book = find_book(params.at(0), output);
    if ( book == nullptr ){
        return;
    }
    shared_ptr<Person> borrower = find_account(params.at(1), output);
    if ( borrower == nullptr ){
        return;
    }
    if ( is_loaned(book) ){
        output << ALREADY_LOANED_ERROR << endl;
        return;
    }
    loans_.push_back(make_shared<Loan>(book, borrower));
}
void Library::renew_loan(Params params, ostream &output)
{
    vector<shared_ptr<Loan>>::iterator loan_iter = find_loan(params.at(0),
                                                             output);
    if ( loan_iter == loans_.end() ){
        return;
    }
    if ( not (*loan_iter)->renew() ){
        output << OUT_OF_RENEWALS_ERROR << endl;
        return;
    }
    output << RENEWAL_SUCCESSFUL;
    (*loan_iter)->print_due_date(output);
    output << endl;
}

void Library::return_loan(Params params, ostream &output)
{
    vector<shared_ptr<Loan>>::iterator loan_iter = find_loan(params.at(0),
                                                             output);
    if ( loan_iter == loans_.end() ){
        return;
    }
    loans_.erase(loan_iter);
    output << RETURN_SUCCESSFUL << endl;
}


shared_ptr<Book> Library::find_book(const string &title,
                                    ostream &output) const
{
    map<string, shared_ptr<Book>>::const_iterator book_iter =
            books_.find(title);
    if ( book_iter == books_.end() ){
        output << CANT_FIND_BOOK_ERROR << endl;
        return nullptr;
    }
    return book_iter->second;
}

shared_ptr<Person> Library::find_account(const string &name,
                                         ostream &output) const
{
    map<string, shared_ptr<Person>>::const_iterator account_iter =
            accounts_.find(name);
    if ( account_iter == accounts_.end() ){
        output << CANT_FIND_ACCOUNT_ERROR << endl;
        return nullptr;
    }
    return account_iter->second;
}

bool Library::is_loaned(const shared_ptr<Book> &book) const
{
    for ( const auto& loan : loans_ ){
        if ( loan->is_loan_of(book) ){
            return true;
        }
    }
    return false;
}

vector<shared_ptr<Loan>>::iterator Library::find_loan(const string &title,
                                                      ostream &output)
{
    shared_ptr<Book> book = find_book(title, output);
    if ( book == nullptr ){
        return loans_.end();
    }
    for ( vector<shared_ptr<Loan>>::iterator loan_iter = loans_.begin();
          loan_iter != loans_.end(); ++loan_iter ){
        if ( (*loan_iter)->is_loan_of(book) ){
            return loan_iter;
        }
    }
    output << LOAN_NOT_FOUND_ERROR << endl;
    return loans_.end();
}
