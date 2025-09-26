#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <curses.h>
#include "game.h"

using namespace std;

int main()
{
    Game game;
    game.setmap();
    game.play();
    return 0;
}