#ifndef PLAYER_HH
#define PLAYER_HH
#include <string>

class Player
{
public:
    Player(const std::string& name);

    std::string get_name() const;
    unsigned int get_points() const;
    bool has_won() const;
    void add_points(const unsigned int& points);

private:
    std::string name_;
    unsigned int points_;


};

#endif // PLAYER_HH
