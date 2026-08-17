#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Hud
{
public:
	Hud();
	~Hud();
	void hudInit();
	void setLivesText(const int newLives);
	void setScoreText(const int newScore);
	void setPause(const bool state);
	void setGameOver();
	void draw(RenderWindow& renderWindow);

private:
	static const std::string SCORE_LABEL;
	static const std::string LIVES_LABEL;
	static const std::string PAUSE_LABEL;
	static const std::string GAME_OVER_LABEL;

	Text* pauseText = nullptr;
	Text* endGameText = nullptr;
	Text* livesText = nullptr;
	Text* scoreText = nullptr;

	bool paused = false;
	bool gameOver = false;
};

