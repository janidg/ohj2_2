#include "person.hh"
#include <iostream>

Person::Person(const string& name, const string& email, const string& address):
    name_(name), email_(email), address_(address)
{
}

Person::~Person()
{
}

string Person::get_name() const
{
    return name_;
}

void Person::print_info(ostream &output) const
{
    output << "Name: " << name_ << endl
           << "Email: " << email_ << endl
           << "Address: " << address_ << endl;
}

void Person::print_name(ostream &output) const
{
    output << name_;
}
