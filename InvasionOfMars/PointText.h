#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class PointText
{
public:
	PointText();
	~PointText();
	void init();
	void update(const float deltaTime);
	void draw(RenderWindow& window);
	void showPoints(const int points);
	void setPosition(const Vector2f& position);
	void activate();
	void deactivate();
	bool isActive() const;
private:
	static const float POINT_LABEL_LIFE_TIME;

	Text* pointText = nullptr;
	float lifeTime = 0.f;
	bool active = false;
};

