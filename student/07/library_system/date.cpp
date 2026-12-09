#include "date.hh"
#include <iostream>

// Definition and initialization of today object
Date today = Date(21, 8, 2026);

Date::Date(unsigned int day, unsigned int month, unsigned int year)
{
    set(day, month, year);
}

Date::~Date()
{

}

void Date::set(unsigned int day, unsigned int month, unsigned int year)
{
    day_ = day;
    month_ = month;
    year_ = year;
    if ( month_ > 12 or month_ < 1 ){
        month_ = 1;
    }
    if ( day_ > MONTH_SIZES[month_ - 1]
         or (month_ == 2 and is_leap_year()
             and day > MONTH_SIZES[month - 1 ] + 1) ){
        day_ = 1;
    }
}

void Date::advance_by(unsigned int number_of_days)
{
    day_ = day_ + number_of_days;
    while ( day_ > MONTH_SIZES[month_ - 1] ){
        if ( month_ == 2 and day_ == 29 ){
            return;
        }
        day_ = day_ - MONTH_SIZES[month_ - 1];
        if ( month_ == 2 and is_leap_year() ){
            day_--;
        }
        month_++;

        if ( month_ > 12 ){
            month_ = month_ - 12;
            year_++;
        }
    }
}

void Date::show_today(ostream &output) const
{
    output << "Today is ";
    output << date_as_string() << endl;
}

void Date::show(ostream &output) const
{
    output << date_as_string();
}

string Date::date_as_string() const
{
    string str = "" + to_string(day_) + '.' + to_string(month_) + '.'
                    + to_string(year_);
    return str;
}

bool Date::operator==(const Date &rhs) const
{
    return day_ == rhs.day_ and month_ == rhs.month_ and year_ == rhs.year_ ;
}

bool Date::operator<(const Date &rhs) const
{
    return (year_ * 10000 + month_ * 100 + day_ ) <
            ( rhs.year_ * 10000 + rhs.month_ * 100 + rhs.day_);
}

bool Date::is_leap_year() const
{
    return (year_ % 4 == 0) and ((year_ % 100 != 0) or (year_ % 400 == 0));
}

