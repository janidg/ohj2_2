/*
#############################################################################
# COMP.CS.110 Programming 2, Autumn 2026                                    #
# Project2: Library                                                         #
# File: date.hh                                                             #
# Description: Represents a single date that can be compared and advanced   #
#              by some number of days                                       #
# Notes: * This is a part of an exercise program                            #
#        * Student's can add new methods if necessary.                      #
#############################################################################
*/

#ifndef DATE_HH
#define DATE_HH

#include <string>
#include <vector>

using namespace std;

// Month lengths. Leap year february is handled in the code.
const unsigned int MONTH_SIZES[12] = { 31, 28, 31, 30, 31, 30,
                                       31, 31, 30, 31, 30, 31 };

class Date
{
public:    
    /**
     * @brief Date
     * @param day
     * @param month
     * @param year
     * Create a new Date object by calling the set function.
     */
    Date(unsigned int day, unsigned int month, unsigned int year);

    ~Date();

    /**
     * @brief set
     * @param day
     * @param month
     * @param year
     * If any of the params is out of sensible limits, default value 1 is used
     * instead.
     */
    void set(unsigned int day, unsigned int month, unsigned int year);

    /**
     * @brief advance_by
     * @param number_of_days
     * Advance the date with given amount of days.
     * Can't be anvanced by negative amounts.
     */
    void advance_by(unsigned int number_of_days);

    /**
     * @brief show_today
     * @param output
     * Print today's date.
     */
    void show_today(ostream &output) const;

    /**
     * @brief show
     * @param output
     * Print the date.
     */
    void show(ostream &output) const;

    /**
     * @brief date_as_string
     * @return string representation of the date: dd.mm.yyyy.
     */
    string date_as_string() const;

    // Comparison operators
    bool operator==(const Date& rhs) const;
    bool operator<(const Date& rhs) const;

private:
    unsigned int day_;
    unsigned int month_;
    unsigned int year_;

    /**
     * @brief is_leap_year
     * @return true if and only if year_ is a leap year.
     */
    bool is_leap_year() const;
};

/**
 * @brief today
 * Declaration of today object (definition is in date.cpp)
 * The keyword extern makes today a global variable, so that each file that
 * includes date.hh can see today. More precisely, external keyword stands for
 * external linkage such that there is only one definition of this variable
 * somewhere (in this case in date.cpp). Without the extern keyword, there
 * would be several definitions of today (in all files that include date.hh),
 * which would produce a linkage error.
 */
extern Date today;

#endif // DATE_HH
