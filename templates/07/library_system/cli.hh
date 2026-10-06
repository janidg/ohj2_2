/*
#############################################################################
# COMP.CS.110 Programming 2, Autumn 2026                                    #
# Project2: Library                                                         #
# File: cli.hh                                                              #
# Description: Commandline interface for the program.                       #
# Notes: * This is a part of an exercise program                            #
#        * Student's don't touch this file.                                 #
#        * Understanding how the module works isn't necessary to complete   #
#          this exercise.                                                   #
#        * This is also an example how you can use function pointers to     #
#          a class' functions.                                              #
#        * This could be upgraded to have commandhistory with a relative    #
#          ease.                                                            #
#############################################################################
*/

#ifndef CLI_HH
#define CLI_HH

#include "library.hh"
#include <string>
#include <iostream>
#include <vector>
#include <memory>

using namespace std;

/**
 * Declares a type of function called.
 */
using MemberFunc = void (Library::*)(const vector<string>& params,
                                     ostream& output);

/**
 * @brief The Cmd struct 'defines' a command function.
 */
struct Cmd {
    string cmd_type;
    vector<string> aliases;
    vector<string> params;
    MemberFunc func_ptr;
};

class Cli
{
public:
    /**
     * @brief Cli
     * @param library pointer to the Library obj
     */
    Cli(shared_ptr<Library> library);

    /**
     * @brief exec the cli
     * @return false if execution should end, true if it should continue.
     */
    bool exec();

private:
    /**
     * @brief find_command
     * @param cmd
     * @return Cmd pointer if one with given alias is found.
     */
    Cmd* find_command(const string& cmd);

    const string PROMPT = "CMD> ";
    bool can_start_;
    shared_ptr<Library> library_;

    /**
     * @brief Vector that stores all command info.
     */
    vector<Cmd> cmds_ =
    {
        {"Q",{"QUIT","Q","EXIT"},{},nullptr},
        {"",{"BOOKS"},{},&Library::all_books},
        {"",{"BOOK INFO"},{},&Library::all_books_with_info},
        {"",{"BORROWERS"},{},&Library::all_borrowers},
        {"",{"BORROWER INFO"},{},&Library::all_borrowers_with_info},
        {"N",{"SET DATE","DATE"},{"dd","mm","yyyy"},&Library::set_date},
        {"",{"LOANED","LOANS"},{},&Library::loaned_books},
        {"",{"LOANS BY","LB"},{"id"},&Library::loans_by},
        {"",{"LOAN"},{"title","id"},&Library::loan},
        {"",{"RENEW"},{"title"},&Library::renew_loan},
        {"",{"RETURN"},{"title"},&Library::return_loan},
        {"N",{"ADVANCE"},{"days"},&Library::advance_date},
    };
};

#endif // CLI_HH

