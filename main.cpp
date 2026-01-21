#include "Biblioteki.h"
#include "Game.h"


float ScreenWidth = 1880;
float ScreenHeight = 980;
float GameWidth = ScreenHeight;
float GameHeight = ScreenHeight;
int HiKills = 0;

Game game;

int main()
{
	game.run();
	return 0;
}