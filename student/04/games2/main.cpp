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
#include <set>
#include <cctype>

using namespace std;

// player -> score
using Players = map<string, int>;
// game -> players of the game
using GameData = map<string, Players>;
// score -> players having the score (in alphabetical order)
using ScoreGroups = map<int, vector<string>>;

const string PROMPT = "games> ";
const string INVALID_INPUT = "Error: Invalid input.";
const string GAME_NOT_FOUND = "Error: Game could not be found.";
const string PLAYER_NOT_FOUND = "Error: Player could not be found.";
const vector<string>::size_type FIELDS_IN_LINE = 3;

// Commands and the minimum number of parameters they require
const map<string, vector<string>::size_type> REQUIRED_PARAMETERS = {
    {"QUIT", 0}, {"ALL_GAMES", 0}, {"GAME", 1}, {"ALL_PLAYERS", 0},
    {"PLAYER", 1}, {"CHAMPION", 1}, {"ADD", 3}
};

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

// Returns the given text in upper-case letters.
string to_upper(string text)
{
    for ( char& current_char : text )
    {
        current_char = static_cast<char>(toupper(current_char));
    }
    return text;
}

// Prints the given names in the same line separated by a comma.
void print_names(const vector<string>& names)
{
    for ( vector<string>::size_type i = 0; i < names.size(); ++i )
    {
        if ( i > 0 )
        {
            cout << ", ";
        }
        cout << names.at(i);
    }
    cout << endl;
}

// Groups the given players by their scores. In the returned map, scores
// are in ascending order and the players of each score are in
// alphabetical order.
ScoreGroups group_by_score(const Players& players)
{
    ScoreGroups groups;
    for ( const auto& player_and_score : players )
    {
        groups[player_and_score.second].push_back(player_and_score.first);
    }
    return groups;
}

// Prints all games in alphabetical order.
void print_all_games(const GameData& games)
{
    cout << "All games in alphabetical order:" << endl;
    for ( const auto& game : games )
    {
        cout << game.first << endl;
    }
}

// Prints the scores and players of the given game in ascending order
// of scores. Prints an error message, if the game cannot be found.
void print_game(const GameData& games, const string& game)
{
    if ( games.find(game) == games.end() )
    {
        cout << GAME_NOT_FOUND << endl;
        return;
    }
    cout << "Game " << game << " has these scores and players, "
         << "listed in ascending order:" << endl;
    for ( const auto& score_and_names : group_by_score(games.at(game)) )
    {
        cout << score_and_names.first << " : ";
        print_names(score_and_names.second);
    }
}

// Prints all players of all games in alphabetical order.
void print_all_players(const GameData& games)
{
    // A set removes duplicates of players playing several games
    set<string> all_players;
    for ( const auto& game : games )
    {
        for ( const auto& player_and_score : game.second )
        {
            all_players.insert(player_and_score.first);
        }
    }
    cout << "All players in alphabetical order:" << endl;
    for ( const string& player : all_players )
    {
        cout << player << endl;
    }
}

// Prints the games of the given player in alphabetical order.
// Prints an error message, if the player cannot be found.
void print_player(const GameData& games, const string& player)
{
    vector<string> players_games;
    for ( const auto& game : games )
    {
        if ( game.second.find(player) != game.second.end() )
        {
            players_games.push_back(game.first);
        }
    }
    if ( players_games.empty() )
    {
        cout << PLAYER_NOT_FOUND << endl;
        return;
    }
    cout << "Player " << player << " playes the following games:" << endl;
    for ( const string& game : players_games )
    {
        cout << game << endl;
    }
}

// Prints the best player(s) of the given game in alphabetical order.
// Prints an error message, if the game cannot be found.
void print_champion(const GameData& games, const string& game)
{
    if ( games.find(game) == games.end() or games.at(game).empty() )
    {
        cout << GAME_NOT_FOUND << endl;
        return;
    }
    // The last element of the groups has the highest score
    ScoreGroups groups = group_by_score(games.at(game));
    cout << "Best " << game << " player(s): ";
    print_names(groups.rbegin()->second);
}

// Adds a player with a score to a game based on the given parameters
// (game, player, score). Prints an error message, if the score is not
// a number.
void add_command(GameData& games, const vector<string>& parameters)
{
    const string& game = parameters.at(0);
    const string& player = parameters.at(1);
    if ( not is_number(parameters.at(2)) )
    {
        cout << INVALID_INPUT << endl;
        return;
    }
    if ( games.find(game) == games.end() )
    {
        cout << "Game was added." << endl;
    }
    add_player(games, game, player, stoi(parameters.at(2)));
    cout << "Player was added." << endl;
}

// Executes the given command with the given parameters.
// The command must be valid and have enough parameters.
void execute_command(GameData& games, const string& command,
                     const vector<string>& parameters)
{
    if ( command == "ALL_GAMES" )
    {
        print_all_games(games);
    }
    else if ( command == "GAME" )
    {
        print_game(games, parameters.at(0));
    }
    else if ( command == "ALL_PLAYERS" )
    {
        print_all_players(games);
    }
    else if ( command == "PLAYER" )
    {
        print_player(games, parameters.at(0));
    }
    else if ( command == "CHAMPION" )
    {
        print_champion(games, parameters.at(0));
    }
    else if ( command == "ADD" )
    {
        add_command(games, parameters);
    }
}

// Reads commands from the user and executes them until the user gives
// the command QUIT or the input ends.
void run_user_interface(GameData& games)
{
    string line = "";
    cout << PROMPT;
    while ( getline(cin, line) )
    {
        vector<string> parts = split(line, ' ');
        string command = "";
        if ( not parts.empty() )
        {
            command = to_upper(parts.at(0));
            parts.erase(parts.begin());
        }

        if ( command == "QUIT" )
        {
            return;
        }
        if ( REQUIRED_PARAMETERS.find(command) == REQUIRED_PARAMETERS.end()
             or parts.size() < REQUIRED_PARAMETERS.at(command) )
        {
            cout << INVALID_INPUT << endl;
        }
        else
        {
            execute_command(games, command, parts);
        }
        cout << PROMPT;
    }
}

int main()
{
    GameData games;
    if ( not read_input_file(games) )
    {
        return EXIT_FAILURE;
    }
    run_user_interface(games);
    return EXIT_SUCCESS;
}

