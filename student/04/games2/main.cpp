/* Game statistics
 *
 * Program description:
 * The program reads data from an input file that lists games and their
 * players: game's name, player's name, score. After that the user can
 * search and update the data with commands.
 *
 * Author information:
 * Name: Jan-Mikael Stjernberg
 * Student number: 153115787
 * Username: vqk253
 * Email: jan-mikael.stjernberg@tuni.fi
 *
 * Justification of implementation choices:
 * The data is stored in map<string, map<string, int>>, where the key of
 * the outer map is a game and the inner map tells the score of each
 * player of the game. Maps keep their keys in ASCII order, so games and
 * players are always in alphabetical order without separate sorting.
 * Each piece of data is stored only once, and updating a score needs
 * only one assignment. When the players of a game are needed in the
 * order of scores, a temporary map<int, vector<string>> is built.
 *
 * Additional notes:
 * AI tools used: Claude Opus 5.5. Used for designing the data
 * structure and help with writing the code
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>

using namespace std;

// player -> score
using Players = map<string, int>;
// game -> players of the game
using GameData = map<string, Players>;

const vector<string>::size_type FIELDS_IN_LINE = 3;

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

// Returns true, if the given text is a non-negative integer, i.e. it is
// not empty and consists only of digits.
bool is_number(const string& text)
{
    if ( text.empty() )
    {
        return false;
    }
    for ( char current_char : text )
    {
        if ( not isdigit(current_char) )
        {
            return false;
        }
    }
    return true;
}

// Adds the given player with the given score to the given game.
// If the game does not exist, it is created. If the player already
// plays the game, the score is updated.
void add_player(GameData& games, const string& game,
                const string& player, int score)
{
    games[game][player] = score;
}

// Asks the name of the input file and reads its lines into the given
// data structure. Prints an error message and returns false, if the file
// cannot be opened or its format is invalid. Otherwise returns true.
bool read_input_file(GameData& games)
{
    string file_name = "";
    cout << "Give a name for input file: ";
    getline(cin, file_name);

    ifstream input_file(file_name);
    if ( not input_file )
    {
        cout << "Error: File could not be read." << endl;
        return false;
    }

    string line = "";
    while ( getline(input_file, line) )
    {
        // Fields: game, player, score
        vector<string> fields = split(line);
        if ( fields.size() != FIELDS_IN_LINE or not is_number(fields.at(2)) )
        {
            cout << "Error: Invalid format in file." << endl;
            input_file.close();
            return false;
        }
        add_player(games, fields.at(0), fields.at(1), stoi(fields.at(2)));
    }
    input_file.close();
    return true;
}

int main()
{
    GameData games;
    if ( not read_input_file(games) )
    {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
