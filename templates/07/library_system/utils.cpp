#include "utils.hh"

vector<string> Utils::split(const string& str, char delim)
{
    vector<string> result = {""};
    bool inside_quotation = false;
    for ( char current_char : str ){
        if ( current_char == '"' ){
            inside_quotation = not inside_quotation;
        } else if ( current_char == delim and not inside_quotation){
            result.push_back("");
        } else {
            result.back().push_back(current_char);
        }
    }
    return result;
}

void Utils::pop_front(vector<string> &vec)
{
    vec.erase(vec.begin(), ++vec.begin());
}

bool Utils::is_number(const vector<string> num_strs)
{
    for ( const string& str : num_strs ){
        for ( char ch : str ){
            if ( not isdigit(ch) ){
                return false;
            }
        }
    }
    return true;
}

bool Utils::is_empty(const string &str)
{
    for ( char ch : str ){
        if ( ch != ' ' ){
            return false;
        }
    }
    return true;
}
