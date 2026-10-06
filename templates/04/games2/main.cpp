/*  COMP.CS.110 Project 2: GAME STATISTICS
 * ===============================
 * EXAMPLE SOLUTION
 * ===============================
 *
 *  Acts as a game statistics with n commands:
 * ALL_GAMES - Prints all known game names
 * GAME <game name> - Prints all players playing the given game
 * ALL_PLAYERS - Prints all known player names
 * PLAYER <player name> - Prints all games the given player plays
 * CHAMPION <game> - Prints the best player(s) of the given game
 * ADD <game name> <player name> <score> - Adds a new player with the
 * given score for the given game, or updates the player's score if the player
 * already playes the game, if the given game cannot be found, adds it
 *
 *  The data file's lines should be in format game_name;player_name;score,
 * where score can be missing.
 * Otherwise the program execution terminates instantly (but still gracefully).
 *
 * */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Casual split func, if delim char is between "'s, ignores it.
vector<string> split( const string& str, char delim = ';' )
{
    vector<string> result = {""};
    bool inside_quatation = false;
    for ( auto current_char : str )
    {
        if ( current_char == '"' )
        {
            inside_quatation = not inside_quatation;
        }
        else if ( current_char == delim and not inside_quatation )
        {
            // ignoring multiple delimiters
            if ( result.back() != "" )
            {
                result.push_back("");
            }
        }
        else
        {
            result.back().push_back(current_char);
        }
    }
    if ( result.back() == "" )
    {
        result.pop_back();
    }
    return result;
}

int main()
{
    return EXIT_SUCCESS;
}
