#pragma once
#include <SFML/Graphics.hpp>

struct Inputs
{
	const float DEAD_ZONE = 20.0f;
	const float DIAGONAL_MOVE = 0.7071068f;

	Inputs()
	{
		reset();
	}

	void reset()
	{
		moveVertical = 0.0f;
		moveHorizontal = 0.0f;
		fire = false;
		pause = false;
		angle = sf::degrees(0.f);
	}	

	//Portée analogue -100 à 100
	float manageGamepadAxis(const float axisValue)
	{
		if (abs(axisValue) < DEAD_ZONE) return 0.0f;
		return axisValue / 100.0f;
	}

	void normalizeKeyboardMove() {
		if (abs(moveHorizontal) == 1.f && abs(moveVertical) == 1.f) {
			moveHorizontal *= DIAGONAL_MOVE;
			moveVertical *= DIAGONAL_MOVE;
		}
	}

	void getAngleFromMouse(sf::Vector2f mousePosition, sf::Vector2f playerPosition) {
		angle = sf::radians(atan2f(mousePosition.y - playerPosition.y, mousePosition.x - playerPosition.x));
	}

	float moveVertical;
	float moveHorizontal;
	bool fire;
	bool pause;
	sf::Angle angle;
};

