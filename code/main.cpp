//PROJECT BY: Jason North and Kevin Chow

// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <random>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

void printClick(Event e);

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	//font setup -Jason
	Font font;
	if (!font.loadFromFile("fonts/ARIAL.TTF"))
	{
    	throw runtime_error("font didn't load :/");
	}
	
	Text prompt;
	prompt.setFont(font);
	prompt.setString("Test text");
	prompt.setCharacterSize(24);
	prompt.setFillColor(Color::White);	

	while (window.isOpen())	//running constantly; every frame.
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the application when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					printClick(event);
				}
		    }
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	

	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		window.draw(prompt);


		window.display();
	}

	return 0;
}

void printClick(Event e) {
	cout << "the left button was pressed"  << std::endl;
	cout << "mouse x: " << e.mouseButton.x << std::endl;
	cout << "mouse y: " << e.mouseButton.y << std::endl;
}