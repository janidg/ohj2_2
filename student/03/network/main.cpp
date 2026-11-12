#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

const string HELP_TEXT = "S = store id1 i2\nP = print id\n"
                              "C = count id\nD = depth id\n";


vector<string> split(const string& s,
                               const char delimiter,
                               bool ignore_empty = false)
{
    vector<string> result;
    string tmp = s;

    while(tmp.find(delimiter) != string::npos)
    {
        string new_part = tmp.substr(0, tmp.find(delimiter));
        tmp = tmp.substr(tmp.find(delimiter) + 1, tmp.size());
        if(not (ignore_empty and new_part.empty()))
        {
            result.push_back(new_part);
        }
    }
    if(not (ignore_empty and tmp.empty()))
    {
        result.push_back(tmp);
    }
    return result;
}

// recruiter -> recruits in the order they were recruited
using Network = std::map<std::string, std::vector<std::string>>;

// Prints the subnetwork of the given id. Each level adds two dots.
void print_network(const Network& network, const std::string& id,
                   const std::string& indent = "")
{
    std::cout << indent << id << std::endl;
    if ( network.find(id) == network.end() ) {
        return;
    }
    for ( const std::string& recruit : network.at(id) ) {
        print_network(network, recruit, indent + "..");
    }
}

// Returns the number of people below the given id in the network.
int count_network(const Network& network, const std::string& id)
{
    if ( network.find(id) == network.end() ) {
        return 0;
    }
    int count = 0;
    for ( const std::string& recruit : network.at(id) ) {
        count += 1 + count_network(network, recruit);
    }
    return count;
}

// Returns the length of the longest recruitment chain starting from id,
// including id itself.
int depth_network(const Network& network, const std::string& id)
{
    if ( network.find(id) == network.end() ) {
        return 1;
    }
    int deepest = 0;
    for ( const std::string& recruit : network.at(id) ) {
        deepest = std::max(deepest, depth_network(network, recruit));
    }
    return 1 + deepest;
}

int main()
{
     set<string> valid_commands = {"S", "s", "P", "p", "C", "c",
                                             "D", "d", "Q", "q"};

    // TODO: Implement the datastructure here
    Network network;

    while(true)
    {
        string line;
        cout << "> ";
        getline(cin, line);
        vector<string> parts = split(line, ' ', true);

        // Allowing empty inputs
        if(parts.size() == 0)
        {
            continue;
        }

        string command = parts.at(0);

        if(command == "Q" or command == "q")
        {
           return EXIT_SUCCESS;
        }
        else if(command == "S" or command == "s")
        {
            if(parts.size() != 3)
            {
                cout << "Erroneous parameters!" << endl << HELP_TEXT;
                continue;
            }
            string id1 = parts.at(1);
            string id2 = parts.at(2);

            // TODO: Implement the command here!
            network[id1].push_back(id2);

        }
        // Other valid commands are not reasonable for an empty datastructure
    // TODO: complete the condition below
        else if(valid_commands.find(command) != valid_commands.end()
                and network.empty())
        {
            continue;
        }
        else if(command == "P" or command == "p")
        {
            if(parts.size() != 2)
            {
                cout << "Erroneous parameters!" << endl << HELP_TEXT;
                continue;
            }
            string id = parts.at(1);

            // TODO: Call the command function here!
            print_network(network, id);

        }
        else if(command == "C" or command == "c")
        {
            if(parts.size() != 2)
            {
                cout << "Erroneous parameters!" << endl << HELP_TEXT;
                continue;
            }
            string id = parts.at(1);

            // TODO: Call the command function here!
            cout << count_network(network, id) << endl;

        }
        else if(command == "D" or command == "d")
        {
            if(parts.size() != 2)
            {
                cout << "Erroneous parameters!" << endl << HELP_TEXT;
                continue;
            }
            string id = parts.at(1);

            // TODO: Call the command function here!
            cout << depth_network(network, id) << endl;

        }
        else
        {
            cout << "Erroneous command!" << endl << HELP_TEXT;
        }
    }
}
