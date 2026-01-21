#pragma once
#include "Biblioteki.h"
#include "Player.h"
#include "Enemy.h"
#include "Radar.h"
#include "Match.h"
#include "CMS.h"
#include "Missile.h"

//#### PLAYER STATS ####
//			Loadable, plik
extern int HiKills;


class Game
{
private:
	sf::Font LightFont;
	sf::Font HeavyFont;

	GUI UI;
	Player gracz;
	Enemy foe;
	Radar crosshair;
	PlayerMissile PMSL;
	EnemyMissile EMSL;
	sf::RenderWindow window;
	bool spaceWasPressed;

	sf::Text SPACEGLADIATOR;
	sf::Texture MainMenuBackdrop;
	sf::RectangleShape MainMenuBackground;
	sf::Texture MenuButtonTexture;
	sf::Sprite Play;
	sf::Text PLAY;
	sf::Sprite Controls;
	sf::Text CONTROLS;
	sf::Sprite Exit;
	sf::Text EXIT;
	sf::RectangleShape Selector;
	sf::RectangleShape ControlsScheme;
	sf::Texture ControlsTexture;
	int MM_SelectorPick;
	bool SelectorUp;
	bool SelectorDown;
	bool MM_PlayMatch;
	bool MM_Home;
	bool MM_Controls;

	time_t TimeOfPressingEnter;

public:
	Game() : window(sf::VideoMode(ScreenWidth, ScreenHeight), "Space Gladiator")
	{
		LoadSave();
		LightFont.loadFromFile("./RES/AquireLight.otf");
		HeavyFont.loadFromFile("./RES/AquireBold.otf");
		spaceWasPressed = false;
		window.setFramerateLimit(60);
		MM_Home = true;
		MM_PlayMatch = false;
		MM_Controls = false;
		MM_SelectorPick = 0;
		//###
		SetupMainMenu();
		SetupSplash();
		SetupControls();
		
	}
	void LoadSave();
	void SetupControls();
	void run();
	void ControlsPage();
	void SetupSplash();
	void RenderSplash();
	void MainMenu();
	void SetupMainMenu();
	void ProcessMatchInputs();
	void PlayMatch();
};