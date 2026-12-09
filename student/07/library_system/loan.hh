#ifndef LOAN_HH
#define LOAN_HH

#include "book.hh"
#include "person.hh"
#include "date.hh"
#include <string>
#include <memory>

using namespace std;

class Loan
{
public:
    // Creates a new loan. Due date is set to today + one loan period.
    Loan(const shared_ptr<Book>& book, const shared_ptr<Person>& borrower);

    ~Loan();

    // Retruns true if this loan is about the given book.
    bool is_loan_of(const shared_ptr<Book>& book) const;

    // Returns true if the given person is the one who loaned the book
    bool is_loaned_by(const shared_ptr<Person>& borrower) const;

    // Moves the due date one loan period forward. Returns false
    // if there are no renewals left (due date stays the same then).
    bool renew();

    // Prints the loan info. If show_borrower is true the format is
    // "title : borrower : due date : is late", otherwise the borrower
    // is left out -> "title : due date : is late"
    void print_info(ostream& output, bool show_borrower) const;

    // Prints just the due date
    void print_due_date(ostream& output) const;

private:
    shared_ptr<Book> book_;
    shared_ptr<Person> borrower_;
    Date due_date_;
    unsigned int renewals_left_;

    // True if the due date has allready passed.
    bool is_late() const;
};

#endif // LOAN_HH
