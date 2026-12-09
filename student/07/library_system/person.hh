/*
#############################################################################
# COMP.CS.110 Programming 2, Autumn 2026                                    #
# Project2: Library                                                         #
# File: person.hh                                                           #
# Description: Represents a single person, either an author or a borrower.  #
# Notes: * This is a part of an exercise program                            #
#        * Student's can add new methods if necessary.                      #
#############################################################################
*/

#ifndef PERSON_HH
#define PERSON_HH

#include <string>

using namespace std;

class Person
{
public:
    /**
     * @brief Person
     * @param name
     * @param email
     * @param address
     */
    Person(const string& name, const string& email, const string& address);

    ~Person();

    /**
     * @brief get_name
     * @return person's name
     */
    string get_name() const;

    /**
     * @brief print_info
     * @param output
     * Print person's info neatly.
     */
    void print_info(ostream &output) const;

    /**
     * @brief print_name
     * @param output
     * Print person's name only
     */
    void print_name(ostream &output) const;

private:
    string name_;
    string email_;
    string address_;
};

#endif // PERSON_HH
