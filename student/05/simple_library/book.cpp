#include "book.hh"
#include "date.hh"
#include <iostream>

Book::Book(const std::string &writer, const std::string &name):
    name_(name), writer_(writer), on_loan_(false)
{

}

void Book::loan(const Date &loan_date)
{
    if (on_loan_){
        std::cout << "Already loaned: cannot be loaned" << std::endl;
        return;
    }
    on_loan_ = true;
    loan_date_ = loan_date;
    // Advance 28 days
    due_date_ = loan_date;
    due_date_.advance(28);

}

void Book::print() const
{
    std::cout << writer_ << " : " << name_ << std::endl;
    if (!on_loan_){
        std::cout << "- available" << std::endl;
    } else {
        std::cout << "- loaned: ";
        loan_date_.print();

        std::cout << "- to be returned: ";
        due_date_.print();
    }
}

void Book::give_back()
{
    if (!on_loan_){
        std::cout << "Not loaned: cannot be renewed" << std::endl;
        return;
    }
    on_loan_ = false;

}

void Book::renew()
{
    if (!on_loan_){
        std::cout << "Not loaned: cannot be renewed" << std::endl;
        return;
    }
    due_date_.advance(28);

}
