//PROJECT BY: Jason North and Kevin Chow

// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <random>

#include "ComplexPlane.h"

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

void printClick(Event e);

int main()
{
	// create desktop resolution - Kevin
	int desktopWidth = VideoMode::getDesktopMode().width / 2;
	int desktopHeight = VideoMode::getDesktopMode().height / 2;
	VideoMode vm(desktopWidth, desktopHeight);
	RenderWindow window(vm, "Mandelbrot", Style::Default);

	// construct complex plane - Kevin
	ComplexPlane complexPlane(desktopWidth, desktopHeight);

	// font setup - Jason
	Font font;
	if (!font.loadFromFile("fonts/ARIAL.TTF"))
	{
		throw runtime_error("font didn't load :/");
	}

	// text setup - Jason
	Text prompt;
	prompt.setFont(font);
	prompt.setString("Test text");
	prompt.setCharacterSize(24);
	prompt.setFillColor(Color::White);

	while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				window.close();
			}
			// handles input - Kevin
			if (event.type == sf::Event::MouseButtonPressed)
			{
				Vector2i clickPos(event.mouseButton.x, event.mouseButton.y);
				// Set center on click position and zoom in on left click
				if (event.mouseButton.button == Mouse::Left)
				{
					printClick(event);
					complexPlane.setCenter(clickPos);
					complexPlane.zoomIn();
				}
				// Set center on click position and zoom out on right click
				else if (event.mouseButton.button == Mouse::Right)
				{
					printClick(event);
					complexPlane.setCenter(clickPos);
					complexPlane.zoomOut();
				}
			}
			// set mouse location to position to display mouse position as it moves 
			if (event.type == Event::MouseMoved)
			{
				Vector2i movePos(event.mouseMove.x, event.mouseMove.y);
				complexPlane.setMouseLocation(movePos);
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		// Update scene object - Kevin
		complexPlane.updateRender();
		complexPlane.loadText(prompt);

		// Draw scene object - Kevin
		window.clear();
		window.draw(complexPlane);
		window.draw(prompt);
		window.display();
	}
	return 0;
}

void printClick(Event e)
{
	if (e.mouseButton.button == Mouse::Left)
	{
		cout << "the left button was pressed" << endl;
	}
	else if (e.mouseButton.button == Mouse::Right)
	{
		cout << "the right button was pressed" << endl;
	}
	cout << "mouse x: " << e.mouseButton.x << endl;
	cout << "mouse y: " << e.mouseButton.y << endl;
}
