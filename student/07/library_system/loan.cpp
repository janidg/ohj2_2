/* Library system
 * File: loan.cpp
 * Implementation of class Loan.
 */

#include "loan.hh"
#include <iostream>

// Default values for renewal amount and loan period
const unsigned int RENEWAL_AMOUNT = 6;
const unsigned int LOAN_PERIOD = 28;

// Separator between the printed fields of a loan
const string FIELD_SEPARATOR = " : ";

Loan::Loan(const shared_ptr<Book>& book, const shared_ptr<Person>& borrower):
    book_(book),
    borrower_(borrower),
    due_date_(today),
    renewals_left_(RENEWAL_AMOUNT)
{
    due_date_.advance_by(LOAN_PERIOD);
}

Loan::~Loan()
{
}

bool Loan::is_loan_of(const shared_ptr<Book>& book) const
{
    return book_ == book;
}

bool Loan::is_loaned_by(const shared_ptr<Person>& borrower) const
{
    return borrower_ == borrower;
}

bool Loan::renew()
{
    if ( renewals_left_ == 0 ){
        return false;
    }
    due_date_.advance_by(LOAN_PERIOD);
    --renewals_left_;
    return true;
}

void Loan::print_info(ostream& output, bool show_borrower) const
{
    book_->print_title(output);
    output << FIELD_SEPARATOR;
    if ( show_borrower ){
        borrower_->print_name(output);
        output << FIELD_SEPARATOR;
    }
    due_date_.show(output);
    output << FIELD_SEPARATOR << is_late() << endl;
}

void Loan::print_due_date(ostream& output) const
{
    due_date_.show(output);
}

bool Loan::is_late() const
{
    return due_date_ < today;
}
