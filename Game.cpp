#pragma once
#include "Biblioteki.h"
#include "Game.h"

//#### PLAYER STATS ####
//			Loadable, plik
extern int HiKills;


	void Game::LoadSave()
	{
		ifstream Wczyt("./SAVE/HighScores.txt");
		if (!Wczyt.is_open())
		{
			Wczyt.close();
			ofstream Zapis("./SAVE/HighScores.txt");
			Zapis << HiKills;
			Zapis.close();
		}
		Wczyt >> HiKills;
		Wczyt.close();
	}
	void Game::SetupControls()
	{
		ControlsTexture.loadFromFile("./RES/MainMenuControls.png");
		ControlsScheme.setTexture(&ControlsTexture);
		ControlsScheme.setSize(sf::Vector2f(900, 600));
		ControlsScheme.setOrigin(450, 300);
		ControlsScheme.setPosition(ScreenWidth / 2, ScreenHeight / 2);
	}
	void Game::run()
	{
		while (window.isOpen())
		{
			sf::Event event;
			while (window.pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
					window.close();
			}

			if (MM_Controls)
			{
				ControlsPage();
			}

			if (MM_Home)
			{
				MainMenu();

			}
			if (MM_PlayMatch) PlayMatch();

		}
	}
	void Game::ControlsPage()
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) and (time(nullptr) - TimeOfPressingEnter > 0.3))
		{
			TimeOfPressingEnter = time(nullptr);
			MM_Controls = false;
			MM_Home = true;
		}
		window.clear();
		window.draw(MainMenuBackground);
		window.draw(ControlsScheme);
		RenderSplash();
		window.display();

	}
	void Game::SetupSplash()
	{
		SPACEGLADIATOR.setFont(HeavyFont); SPACEGLADIATOR.setString("SPACE GLADIATOR"); SPACEGLADIATOR.setCharacterSize(100); SPACEGLADIATOR.setFillColor(sf::Color::White);
		sf::FloatRect SPACEGLADIATORbounds = SPACEGLADIATOR.getLocalBounds();
		SPACEGLADIATOR.setOrigin(
			SPACEGLADIATORbounds.left + SPACEGLADIATORbounds.width / 2.f,
			SPACEGLADIATORbounds.top + SPACEGLADIATORbounds.height / 2.f
		);
		SPACEGLADIATOR.setPosition(ScreenWidth / 2, 100);
	}
	void Game::RenderSplash()
	{
		window.draw(SPACEGLADIATOR);
	}
	void Game::MainMenu()
	{
		switch (MM_SelectorPick % 3)
		{
		case 0:
			Selector.setPosition(ScreenWidth / 2, 350); // PLAY
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) and (time(nullptr) - TimeOfPressingEnter > 0.3))
			{
				gracz.CreateNewGame();
				foe.CreateNewGame();
				EMSL.CreateNewGame();
				PMSL.CreateNewGame();
				UI.BeginNewGame();
				MM_PlayMatch = true;
				MM_Home = false;
			}
			break;
		case 1:
			Selector.setPosition(ScreenWidth / 2, 510); // CONTROLS
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) and (time(nullptr) - TimeOfPressingEnter > 0.3))
			{
				TimeOfPressingEnter = time(nullptr);
				MM_Controls = true;
				MM_Home = false;
			}
			break;
		case 2:
			Selector.setPosition(ScreenWidth / 2, 670); // EXIT
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) and (time(nullptr) - TimeOfPressingEnter > 0.3))
			{
				window.close();
			}
			break;
		default:
			Selector.setPosition(-ScreenWidth, -ScreenHeight);
			break;
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			if (!SelectorUp)
			{
				MM_SelectorPick--;
				if (MM_SelectorPick < 0) MM_SelectorPick = +2;
				SelectorUp = true;
			}
		}
		else
		{
			SelectorUp = false;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			if (!SelectorDown)
			{
				MM_SelectorPick++;
				SelectorDown = true;
			}
		}
		else
		{
			SelectorDown = false;
		}



		window.clear();
		window.draw(MainMenuBackground);
		window.draw(Play);
		window.draw(PLAY);
		window.draw(Controls);
		window.draw(CONTROLS);
		window.draw(Exit);
		window.draw(EXIT);
		window.draw(Selector);
		RenderSplash();
		window.display();
	}
	void Game::SetupMainMenu()
	{
		MenuButtonTexture.loadFromFile("./RES/MainMenuButton.png");
		MainMenuBackdrop.loadFromFile("./RES/MainMenuBackdrop.png");
		MainMenuBackground.setSize(sf::Vector2f(ScreenWidth, ScreenHeight));
		MainMenuBackground.setPosition(0, 0);
		MainMenuBackground.setTexture(&MainMenuBackdrop);

		Selector.setSize(sf::Vector2f(800, 150));
		Selector.setOrigin(400, 75);
		Selector.setFillColor(sf::Color(0, 0, 0, 100));

		Play.setTexture(MenuButtonTexture);
		Play.setOrigin(400, 75);
		Play.setPosition(ScreenWidth / 2, 350);
		PLAY.setFont(LightFont); PLAY.setString("PLAY"); PLAY.setCharacterSize(70); PLAY.setFillColor(sf::Color::Black);
		sf::FloatRect PLAYbounds = PLAY.getLocalBounds();
		PLAY.setOrigin(
			PLAYbounds.left + PLAYbounds.width / 2.f,
			PLAYbounds.top + PLAYbounds.height / 2.f
		);
		PLAY.setPosition(ScreenWidth / 2, 350);


		Controls.setTexture(MenuButtonTexture);
		Controls.setOrigin(400, 75);
		Controls.setPosition(ScreenWidth / 2, 510);
		CONTROLS.setFont(LightFont); CONTROLS.setString("CONTROLS"); CONTROLS.setCharacterSize(70); CONTROLS.setFillColor(sf::Color::Black);
		sf::FloatRect CONTROLSbounds = CONTROLS.getLocalBounds();
		CONTROLS.setOrigin(
			CONTROLSbounds.left + CONTROLSbounds.width / 2.f,
			CONTROLSbounds.top + CONTROLSbounds.height / 2.f
		);
		CONTROLS.setPosition(ScreenWidth / 2, 510);


		Exit.setTexture(MenuButtonTexture);
		Exit.setOrigin(400, 75);
		Exit.setPosition(ScreenWidth / 2, 670);
		EXIT.setFont(LightFont); EXIT.setString("EXIT"); EXIT.setCharacterSize(70); EXIT.setFillColor(sf::Color::Black);
		sf::FloatRect EXITbounds = EXIT.getLocalBounds();
		EXIT.setOrigin(
			EXITbounds.left + EXITbounds.width / 2.f,
			EXITbounds.top + EXITbounds.height / 2.f
		);
		EXIT.setPosition(ScreenWidth / 2, 670);
	}
	void Game::ProcessMatchInputs()
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
			gracz.MoveForward();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
			gracz.RotateLeft();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
			gracz.MoveBackwards();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
			gracz.RotateRight();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
			gracz.MoveLeftSide();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
			gracz.MoveRightSide();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			crosshair.MoveUp();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
			crosshair.MoveDown();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			crosshair.MoveLeft();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			crosshair.MoveRight();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
			crosshair.AttemptLock(foe, gracz);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::RShift))
			gracz.AttemptFire(PMSL, foe);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			if (!spaceWasPressed)
			{
				gracz.DeployCMS();
				spaceWasPressed = true;
			}
		}
		else
		{
			spaceWasPressed = false;
		}
	}
	void Game::PlayMatch()
	{
		ProcessMatchInputs();
		crosshair.UpdateLockTime(foe, gracz);
		foe.AIBehavior(gracz, EMSL);
		window.clear();
		gracz.render(window);
		foe.render(window);
		PMSL.render(window, foe);
		EMSL.render(window, gracz);
		crosshair.render(window, foe, gracz);
		UI.render(window, gracz, EMSL, foe);
		window.display();

		if (UI.GM_ExitMatch())
		{
			MM_PlayMatch = false;
			MM_Home = true;
			UI.GM_OverrideExitMatch(false);
			UI.GM_OverrideIntermission(false);
			TimeOfPressingEnter = time(nullptr);
		}
	}
