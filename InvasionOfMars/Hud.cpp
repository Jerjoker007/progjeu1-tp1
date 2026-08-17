#include "Hud.h"
#include "ContentPipeline.h"
#include "Constants.h"

const std::string Hud::SCORE_LABEL = "Score: ";
const std::string Hud::LIVES_LABEL = "Lives: ";
const std::string Hud::PAUSE_LABEL = "PAUSE";
const std::string Hud::GAME_OVER_LABEL = "GAME OVER";

Hud::Hud()
{
}

Hud::~Hud()
{
	if (scoreText != nullptr) delete scoreText;
	if (livesText != nullptr) delete livesText;
	if (pauseText != nullptr) delete pauseText;
	if (endGameText != nullptr) delete endGameText;
}

void Hud::hudInit()
{
	livesText = new Text(ContentPipeline::getInstance().getFont(), LIVES_LABEL + std::to_string(PLAYER_INITIAL_LIVES), 30U);
	livesText->setFillColor(Color::White);
	livesText->setPosition({ 20.f , 20.f });

	scoreText = new Text(ContentPipeline::getInstance().getFont(), SCORE_LABEL + "0", 30U);
	scoreText->setFillColor(Color::White);
	scoreText->setPosition({ 20.f, 50.f });

	pauseText = new Text(ContentPipeline::getInstance().getFont(), PAUSE_LABEL, 50U);
	pauseText->setOrigin({ pauseText->getGlobalBounds().size.x / 2.f, pauseText->getGlobalBounds().size.y / 2.f });
	pauseText->setFillColor(Color::White);
	pauseText->setPosition({ SCREEN_WIDTH / 2.f , SCREEN_HEIGHT / 2.f });

	endGameText = new Text(ContentPipeline::getInstance().getFont(), GAME_OVER_LABEL, 50U);
	endGameText->setOrigin({ endGameText->getGlobalBounds().size.x / 2.f, endGameText->getGlobalBounds().size.y / 2.f });
	endGameText->setFillColor(Color::Red);
	endGameText->setPosition({ SCREEN_WIDTH / 2.f , SCREEN_HEIGHT / 2.f });
}

void Hud::setLivesText(const int newLives)
{
	livesText->setString(LIVES_LABEL + std::to_string(newLives));
}

void Hud::setScoreText(const int newScore)
{
	scoreText->setString(SCORE_LABEL + std::to_string(newScore));
}

void Hud::setPause(const bool state)
{
	paused = state;
}

void Hud::setGameOver()
{
	gameOver = true;
}


void Hud::draw(RenderWindow& renderWindow)
{
	if (gameOver)
	{
		renderWindow.draw(*endGameText);
	}
	if (paused)
	{
		renderWindow.draw(*pauseText);
	}

	renderWindow.draw(*scoreText);
	renderWindow.draw(*livesText);
}