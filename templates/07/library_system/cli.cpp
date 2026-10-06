#include "cli.hh"
#include "utils.hh"
#include <fstream>
#include <sstream>

// Error strings.
const string UNINITIALIZED = "Error: Object uninitialized. Stopping."s;
const string WRONG_PARAMETERS = "Error: Wrong amount of parameters."s;
const string NOT_NUMERIC = "Error: Wrong type of parameters."s;
const string UNKNOWN_CMD = "Error: Unknown commands given."s;


Cli::Cli(shared_ptr<Library> library) :
    can_start_(library != nullptr), library_(library)
{
}

bool Cli::exec()
{
    if ( not can_start_ )
    {
        cout << UNINITIALIZED << endl;
        return false;
    }
    vector<string> input;
    string cmd;
    cout << PROMPT;
    getline(cin, cmd);
    input = Utils::split(cmd, ' ');
    if ( input.empty() )
    {
        return true;
    }
    cmd = input.front();
    Utils::pop_front(input);
    Cmd* func = find_command(cmd);
    if ( func == nullptr )
    {
        cout << UNKNOWN_CMD << endl;
        return true;
    }

    // The number of parameters of commands Quit does not matter
    if ( func->cmd_type == "Q" )
    {
        return false;
    }

    // Check the amount of parameters
    if ( func->params.size() != input.size() )
    {
        cout << WRONG_PARAMETERS << endl;
        return true;
    }

    // Check numeric parameters
    if( func->cmd_type == "N" and not Utils::is_number(input))
    {
        cout << NOT_NUMERIC << endl;
        return true;
    }

    // Call to member func ptr: (OBJ ->* FUNC_PTR)(PARAMS)
    (library_.get()->*(func->func_ptr))(input, cout);
    return true;
}

Cmd *Cli::find_command(const string& cmd)
{
    string upper_cmd = cmd;
    for ( unsigned int i = 0; i < cmd.size(); ++i ){
        upper_cmd.at(i) = toupper(cmd.at(i));
    }
    for ( auto command = cmds_.begin(); command != cmds_.end(); ++command ){
        for ( auto& alias : command->aliases ){
            if ( alias == upper_cmd ){
                return &(*command);
            }
        }
    }
    return nullptr;
}

