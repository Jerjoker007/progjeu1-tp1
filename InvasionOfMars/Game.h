#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Constants.h"
#include "Inputs.h"
#include "Player.h"
#include "Alien.h"
#include "Bullet.h"
#include "PowerUp.h"
#include "PointText.h"
#include "Hud.h"

using namespace sf;
using std::optional;

class Game
{
public:
	Game();
	int run();

private:
	const int WORLD_CENTER_X = WORLD_WIDTH / 2;
	const int WORLD_CENTER_Y = WORLD_HEIGHT / 2;

	//Puisque la utilise des positions centrales, les limites d'affichage
	//sont les positions centrales des cadres limites.
	const float WORLD_LIMIT_MIN_X = SCREEN_WIDTH / 2.0f;
	const float WORLD_LIMIT_MIN_Y = SCREEN_HEIGHT / 2.0f;
	const float WORLD_LIMIT_MAX_X = WORLD_WIDTH - WORLD_LIMIT_MIN_X;
	const float WORLD_LIMIT_MAX_Y = WORLD_HEIGHT - WORLD_LIMIT_MIN_Y;

	bool init();
	void getInputs();
	void update();
	void draw();
	bool unload();

	void calculateDeltaTime();

	void ajustCrossingWorldLimits();

	void managePlayerMouvement();
	void managePlayerAction();
	void fire(Bullet (& projectiles)[NB_BASE_BULLET]);
	void keepCharacterInbound();

	void managePowerUp();
	void pickUpNuke();

	void manageBullets();
	void manageScoreTimer();
	void awardPoints(const Vector2f alienPosition);

	void manageAlien();
	void killAlien(Alien& alien);
	void spawnAlien();

	void handleBulletCollision(Alien& alien);
	void handlePlayerCollision(Alien& alien);
	void handleAlienCollision(Alien& alien);

	RenderWindow renderWindow;
	View mainView;
	View hudView;

	float leftBound;
	float rightBound;
	float upBound;
	float downBound;

    Clock clock;
	float deltaTime;
	bool gamePaused = false;
	bool gameOver = false;

	Inputs inputs;

	Hud hud;
	Music music;

	Sprite* field = nullptr;

	int totalScore = 0;
	int nextLifeScoreThreshold = EXTRA_LIFE_THRESHOLD;
	float bonusScoreLifeTime = 0.f;
	int scoreValue = BASE_SCORE;

	Player player;
	int playerLives = PLAYER_INITIAL_LIVES;

	float recoil = 0.f;
	Bullet bullets[2][NB_BASE_BULLET];

	float delayBetweenAlienSpawn = 0.f;
	Alien aliens[NB_ALIEN];
	PointText pointTexts[NB_ALIEN];

	PowerUp powerUps[2][NB_POWERUPS];
};