#include "book.hh"
#include <iostream>

Book::Book(const string& title, vector<shared_ptr<Person>> authors,
           const string& description, set<string> genres) :
    title_(title),
    authors_(authors),
    description_(description),
    genres_(genres)
{

}

Book::~Book()
{
}

void Book::print_info(ostream &output) const
{
    output << "Title: " << title_ << endl;
    output << "Authors: ";
    for ( const auto& author : authors_ ){
        output << author->get_name();
        if ( author != authors_.back() ){
            output << ", ";
        }
    }
    output << endl;
    output << "Description: " << description_ << endl;
    output << "Genres: ";
    set<string>::iterator genre_iter = genres_.begin();
    output << *genre_iter;
    ++genre_iter;
    while ( genre_iter != genres_.end() ){
        output << ", " << *genre_iter;
        ++genre_iter;
    }
    output << endl;
}

void Book::print_title(ostream &output) const
{
    output << title_;
}

bool Book::has_keyword(const string& keyword) const
{
    if ( title_.find(keyword) != string::npos
         or description_.find(keyword) != string::npos ){
        return true;
    }

    for ( const auto& author : authors_ ){
        if ( author->get_name().find(keyword) != string::npos ){
            return true;
        }
    }

    for ( const auto& genre : genres_ ){
        if ( genre.find(keyword) != string::npos ){
            return true;
        }
    }

    return false;
}

bool Book::has_author(shared_ptr<Person> author) const
{
    for ( const auto& person : authors_ ){
        if ( person == author){
            return true;
        }
    }
    return false;
}

bool Book::has_genre(const string &genre) const
{
    return ( genres_.find(genre) != genres_.end());
}

