#ifndef BOOK_HH
#define BOOK_HH

#include <string>
#include "date.hh"

class Book
{
public:
    Book(const std::string& writer, const std::string& name);

    void loan(const Date& loan_date);

    void print() const;

    void give_back();

    void renew();


private:

    std::string name_;
    std::string writer_;
    bool        on_loan_;
    Date        loan_date_;
    Date        due_date_;



};

#endif // BOOK_HH
