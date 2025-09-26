#include <iostream>
#include <fstream>
#include <curses.h>
#include "game.h"

using namespace std;

void Game::setmap()
{
    fstream f;
    t = 0;
    success = 0;

    f.open("mission1.txt", ios::in);
    f >> n >> m;

    map.resize(n);
    for(int i = 0; i < n; i++)
    {
        map[i].resize(m);
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            f >> map[i][j];
            if(map[i][j] == '2'){
                two[t].first = i;
                two[t].second = j;
                t++;
            }
            if(map[i][j] == '0'){
                player_x = i;
                player_y = j;
            }
        }
    }
    f.close();   
    printmap();
}

void Game::play()
{
    int quit = 0;
    while(1 && !quit){
        system("stty -icanon");
        int move = getchar();
        int dx = 0, dy = 0;

        switch(move){
            case 'w':
            case 'W':
                dx -= 1;
                break;
            case 's':
            case 'S':
                dx += 1;
                break;
            case 'a':
            case 'A':
                dy -= 1;
                break;
            case 'd':
            case 'D':
                dy += 1;
                break;
            case 'r':
            case 'R':
                setmap();
                break;
            case 'q':
            case 'Q':
                quit = 1;
                break;
            default:
                break;
        }

        int x1 = player_x + dx;
        int y1 = player_y + dy;
        int x2 = x1 + dx;
        int y2 = y1 + dy;

        int judge = 0;

        if(map[x1][y1] == '-' || map[x1][y1] == '2'){
            for(int i = 0; i < t; i++){
                if(player_x == two[i].first && player_y == two[i].second){
                    map[player_x][player_y] = '2';
                    judge ++;
                    break;
                }
            }
            if(!judge){
                map[player_x][player_y] = '-';
            }
            map[x1][y1] = '0';
            player_x = x1;
            player_y = y1;
        }
        if(map[x1][y1] == '1' && (map[x2][y2] == '-' || map[x2][y2] == '2')){
            for(int i = 0; i < t; i++){
                if(player_x == two[i].first && player_y == two[i].second){
                    map[player_x][player_y] = '2';
                    judge ++;
                    break;
                }
            }
            if(!judge){
                map[player_x][player_y] = '-';
            }
            for(int i = 0; i < t; i++){
                if(x1 == two[i].first && y1 == two[i].second){
                    success --;
                    break;
                }
                else if(x2 == two[i].first && y2 == two[i].second){
                    success ++;
                    break;
                }
            }
            map[x1][y1] = '0';
            map[x2][y2] = '1';
            player_x = x1;
            player_y = y1;
        }
        printmap();
        if(success == t){
            cout << "Yeah!!" << endl;
            break;
        }
    }
    
}

void Game::printmap()
{
    cout << "\033[2J\033[1;1H";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << map[i][j];
        }
        cout << endl;
    }
    cout << "R : Reset   Q : Quit " << endl;
}
        
