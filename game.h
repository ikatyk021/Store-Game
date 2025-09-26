#include <iostream>
#include <vector>
#include <curses.h>
#include <utility>

using namespace std;

class Game
{
private:
    int player_x, player_y;
    int n, m;
public:
    vector<vector<char> > map;
    pair <int, int> two [10];
    int t;
    int success;
    void setmap();
    void play();
    void printmap();
};