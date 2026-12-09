/*
#############################################################################
# COMP.CS.110 Programming 2, Autumn 2026                                    #
# Project2: Library                                                         #
# File: utils.hh                                                            #
# Description: Utility functions for the program.                           #
# Notes: * This is a part of an exercise program                            #
#        * Student's don't touch this file.                                 #
#        * Understanding how the module works isn't necessary to complete   #
#          this exercise.                                                   #
#############################################################################
*/

#ifndef UTILS_HH
#define UTILS_HH

#include <string>
#include <vector>

using namespace std;


namespace Utils
{
/**
 * @brief split
 * @param str
 * @param delim
 * @return vector containing the parts, no delim chars
 * Splits the given string at every delim char.
 */
vector<string> split(const string& str, char delim);

/**
 * @brief pop_front
 * @param vec
 * vector utility func that erases the first element of given vector.
 *
 * @note All iterators to the container are invalitaded
 */
void pop_front(vector<string>& vec);

/**
 * @brief is_number
 * @param str
 * @return true if given string is a number
 */
bool is_number(const vector<string> num_strs);

/**
 * @brief is_empty
 * @param str
 * @return true if str consists only of empty spaces, otherwise false
 * Checks if the given string contains only empty spaces.
 */
bool is_empty(const string& str);
}

#endif // UTILS_HH

