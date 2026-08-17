#include "Game.h"
#include "ContentPipeline.h"

Game::Game()
{
	renderWindow.create(VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }, 32), "Invasion of Mars");// , Style::None, State::Fullscreen);
	
	
	mainView = View(FloatRect({ 0.0f, 0.0f }, { SCREEN_WIDTH, SCREEN_HEIGHT }));
	mainView.setCenter({ WORLD_WIDTH / 2.0f , WORLD_HEIGHT / 2.0f });

	hudView = View(FloatRect({ 0.0f, 0.0f }, { SCREEN_WIDTH, SCREEN_HEIGHT }));

	//Synchonisation coordonnée à l'écran!  Normalement 60 frames par secondes. À faire absolument
	//renderWindow.setVerticalSyncEnabled(true);  //De plus en plus d'écrans sont rafraichis à plus de 60 frames par seconde, alors attention.
	//renderWindow.setFramerateLimit(60);  //Équivalent... normalement, mais pas toujours. À utiliser si la synchonisation de l'écran fonctionne mal.
	//https://www.sfml-dev.org/tutorials/3.0/window/window/#controlling-the-framerate

	renderWindow.setKeyRepeatEnabled(false);
	srand((int)time(0));  //Pour générer le seed random
}

int Game::run()
{
	if (!init())return EXIT_FAILURE;

	while (renderWindow.isOpen())
	{
		calculateDeltaTime();
		getInputs();
		update();
		draw();
	}

	if (!unload())return EXIT_FAILURE;

	return EXIT_SUCCESS;
}

bool Game::init()
{
	if (!ContentPipeline::getInstance().loadContent()) return false;
	if (!music.openFromFile(ContentPipeline::getInstance().getMusicFile(rand() % ContentPipeline::MUSIC_NUMBER))) return false;

	field = new Sprite(ContentPipeline::getInstance().getBackgroundTexture());
	field->setPosition({ 0.0f, 0.0f });
	field->setColor(Color(193, 68, 14, 255)); //Couleur "Rouge sol de Mars"

	player.init();
	player.setPosition(WORLD_CENTER_X, WORLD_CENTER_Y);

	leftBound = player.getTexture().getSize().x / 2.f;
	rightBound = WORLD_WIDTH - player.getTexture().getSize().x / 2.f;
	upBound = player.getTexture().getSize().y / 2.f;
	downBound = WORLD_HEIGHT - player.getTexture().getSize().y / 2.f;

	for (int i = 0; i < NB_ALIEN; i++)
	{
		aliens[i].init(rand() % ContentPipeline::ALIEN_TEXTURE_NUMBER);
	}

	for (int i = 0; i < NB_BASE_BULLET; i++)
	{
		bullets[0][i].init(1);
		bullets[0][i].setBulletSpeed(BASE_BULLET_SPEED);
	}

	for (int i = 0; i < NB_BASE_BULLET; i++)
	{
		bullets[1][i].init(0);
		bullets[1][i].setSoundBuffer(ContentPipeline::getInstance().getBoostedShotBuffer());
		bullets[1][i].setBulletSpeed(BLAST_BULLET_SPEED);
	}

	for (int i = 0; i < NB_POWERUPS; i++)
	{
		powerUps[0][i].init(0);
		powerUps[1][i].init(1);
		powerUps[1][i].setSoundBuffer(ContentPipeline::getInstance().getExplosionSoundBuffer());
	}

	for (int i = 0; i < NB_ALIEN; i++)
	{
		pointTexts[i].init();
	}

	hud.hudInit();	

	player.activate();
	music.setLooping(true);
	music.play();
	return true;
}

void Game::getInputs()
{
	inputs.reset();

	//On passe l'événement en référence et celui-ci est chargé du dernier événement reçu!
	while (const optional event = renderWindow.pollEvent())
	{
		//x sur la fenêtre
		if (event->is<Event::Closed>())	renderWindow.close();
		if (Joystick::isConnected(0)) {
			if (Joystick::isButtonPressed(0, 7)) inputs.pause = true;
		}
		else
		{
			if (Keyboard::isKeyPressed(Keyboard::Scan::Escape)) inputs.pause = true;
		}
	}

	if (Joystick::isConnected(0))
	{
		//le / 100 à la fin: on ramène le tout à une échelle de 0 à 1: plus simple
		inputs.moveHorizontal = inputs.manageGamepadAxis(Joystick::getAxisPosition(0, Joystick::Axis::X));
		inputs.moveVertical = inputs.manageGamepadAxis(Joystick::getAxisPosition(0, Joystick::Axis::Y));
		inputs.angle = radians(atan2f(inputs.manageGamepadAxis(Joystick::getAxisPosition(0, Joystick::Axis::V)), inputs.manageGamepadAxis(Joystick::getAxisPosition(0, Joystick::Axis::U))));
		if (Joystick::isButtonPressed(0, 5)) inputs.fire = true;
		
	}
	else
	{
		//Notez que les diagonales ne sont pas gérées actuellement et que le déplacement
		//est plus rapide en diagonale.  À vous de trouver une solution pour corriger ça.
		//Vous avez le droit d'ajouter une méthode dans la struct inputs qui ferait cette 
		//correction, un peu comme manageGamepadAxis.
		//Notez que si moveHorizontal et moveVectical sont toutes deux pas à 0, alors on est
		//en diagonal

		if (Keyboard::isKeyPressed(Keyboard::Scan::A)) inputs.moveHorizontal -= 1.0f;
		if (Keyboard::isKeyPressed(Keyboard::Scan::D)) inputs.moveHorizontal += 1.0f;
		if (Keyboard::isKeyPressed(Keyboard::Scan::W)) inputs.moveVertical -= 1.0f;
		if (Keyboard::isKeyPressed(Keyboard::Scan::S)) inputs.moveVertical += 1.0f;
		if (Mouse::isButtonPressed(Mouse::Button::Left)) inputs.fire = true;
		inputs.normalizeKeyboardMove();
		inputs.getAngleFromMouse(renderWindow.mapPixelToCoords(Mouse::getPosition(renderWindow)), player.getPosition());
	}
}

//Vous devrez centrer la vue sur le player: https://www.sfml-dev.org/tutorials/2.6/graphics-view-fr.php
void Game::update()
{
	if (gameOver) return;
	managePlayerAction();
	if (gamePaused) return;
	managePlayerMouvement();
	manageBullets();
	managePowerUp();
	manageScoreTimer();
	manageAlien();
}

void Game::draw()
{
	//Toujours important d'effacer l'écran précédent
	renderWindow.clear();
	renderWindow.setView(mainView);
	renderWindow.draw(*field);

	for (int i = 0; i < NB_ALIEN; i++)
		aliens[i].draw(renderWindow);

	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < NB_BLAST_BULLET; j++)
		{
			bullets[i][j].draw(renderWindow);
		}
	}

	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < NB_POWERUPS; j++)
		{
			powerUps[i][j].draw(renderWindow);
		}
	}

	for (int i = 0; i < NB_ALIEN; i++)
		pointTexts[i].draw(renderWindow);

	player.draw(renderWindow);
	
	renderWindow.setView(hudView);
	hud.draw(renderWindow);
	renderWindow.setView(mainView);

	renderWindow.display();
}

bool Game::unload()
{
	if (field != nullptr) delete field;
	return true;
}

void Game::calculateDeltaTime()
{
	deltaTime = clock.restart().asSeconds();
}

void Game::ajustCrossingWorldLimits()
{
	if (mainView.getCenter().x < WORLD_LIMIT_MIN_X)
		mainView.setCenter({ WORLD_LIMIT_MIN_X, mainView.getCenter().y });
	else if (mainView.getCenter().x > WORLD_LIMIT_MAX_X)
		mainView.setCenter({ WORLD_LIMIT_MAX_X, mainView.getCenter().y });

	if (mainView.getCenter().y < WORLD_LIMIT_MIN_Y)
		mainView.setCenter({ mainView.getCenter().x, WORLD_LIMIT_MIN_Y });
	else if (mainView.getCenter().y > WORLD_LIMIT_MAX_Y)
		mainView.setCenter({ mainView.getCenter().x, WORLD_LIMIT_MAX_Y });
}

void Game::managePlayerMouvement()
{
	player.update(inputs, deltaTime);
	mainView.setCenter(player.getPosition());
	
	keepCharacterInbound();
	ajustCrossingWorldLimits();
}

void Game::managePlayerAction()
{
	if (inputs.pause)
	{
		gamePaused = !gamePaused;
		(gamePaused)? music.pause() : music.play();
		hud.setPause(gamePaused);
	}
	if (gamePaused) return;

	recoil -= deltaTime;
	if (inputs.fire) fire((player.hasBoost())? bullets[1] : bullets[0]);
}

void Game::fire(Bullet(&projectiles)[NB_BASE_BULLET])
{
	if (recoil > 0.f || !player.isActive()) return;
	for (int i = 0; i < NB_BLAST_BULLET; i++)
	{
		if (!projectiles[i].isActive())
		{
			projectiles[i].fire();
			recoil = ((player.hasBoost()))? BLAST_BULLET_RECOIL : BASE_BULLET_RECOIL;
			break;
		}
	}
}

void Game::keepCharacterInbound()
{
	Vector2f currentPosition = player.getPosition();
	Vector2f newPosition = currentPosition;
	if (currentPosition.x < leftBound) 
	{
		newPosition.x = leftBound;
	}
	else if (currentPosition.x > rightBound) 
	{
		newPosition.x = rightBound;
	}

	if (currentPosition.y < upBound) 
	{
		newPosition.y = upBound;
	}
	else if (currentPosition.y > downBound) 
	{
		newPosition.y = downBound;
	}
	if (currentPosition != newPosition) player.setPosition(newPosition);
}

void Game::managePowerUp()
{
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < NB_POWERUPS; j++)
		{
			powerUps[i][j].update(deltaTime);
			if (powerUps[i][j].isCircleColliding(player))
			{
				powerUps[i][j].pickup();
				(i == 0)? player.pickupBoost() : pickUpNuke();
			}
		}
	}
}

void Game::pickUpNuke()
{
	FloatRect currentViewRectangle(mainView.getCenter() - mainView.getSize() / 2.f, mainView.getSize());
	for (int i = 0; i < NB_ALIEN; i++)
	{
		if (!aliens[i].isActive() || aliens[i].isSpawning()) continue;
		
		if (currentViewRectangle.findIntersection(aliens[i].getGlobalBounds()).has_value())
		{
			killAlien(aliens[i]);
		}
	}
}

void Game::manageBullets()
{
	FloatRect currentViewRectangle(mainView.getCenter() - mainView.getSize() / 2.f, mainView.getSize());
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < NB_BASE_BULLET; j++)
		{
			if (!bullets[i][j].isActive()) continue;
			bullets[i][j].update(deltaTime);
			if (!currentViewRectangle.findIntersection(bullets[i][j].getGlobalBounds()).has_value())
			{
				bullets[i][j].deactivate();
			}	
		}
	}
}

void Game::manageScoreTimer()
{
	bonusScoreLifeTime -= deltaTime;
	if (bonusScoreLifeTime <= 0.f) 
		scoreValue = BASE_SCORE;

	for (int i = 0; i < NB_ALIEN; i++)
		pointTexts[i].update(deltaTime);
}

void Game::awardPoints(const Vector2f alienPosition)
{
	totalScore += scoreValue;
	hud.setScoreText(totalScore);
	for (int i = 0; i < NB_ALIEN; i++)
	{
		if (!pointTexts[i].isActive())
		{
			pointTexts[i].setPosition(alienPosition);
			pointTexts[i].showPoints(scoreValue);
			break;
		}
	}

	nextLifeScoreThreshold -= scoreValue;
	if (nextLifeScoreThreshold <= 0) {
		playerLives++;
		hud.setLivesText(playerLives);
		nextLifeScoreThreshold += EXTRA_LIFE_THRESHOLD;
	}
	bonusScoreLifeTime = BONUS_SCORE_LIFE_TIME;
	scoreValue = std::min(scoreValue + SCORE_INCREMENT, MAX_SCORE);
}

void Game::manageAlien()
{
	spawnAlien();
	for (int i = 0; i < NB_ALIEN; i++)
	{
		if (!aliens[i].isActive()) continue;
		aliens[i].update(deltaTime);
		
		handleAlienCollision(aliens[i]);

		if (aliens[i].isSpawning()) continue;
		
		handleBulletCollision(aliens[i]);
		handlePlayerCollision(aliens[i]);
	}
}

void Game::killAlien(Alien& alien)
{
	Vector2f alienPosition = alien.getPosition();
	if ((rand() % 25) == 0)
	{
		for (int i = 0; i < NB_POWERUPS; i++)
		{
			int powerUpType = rand() % 2;
			if (!powerUps[powerUpType][i].isActive())
			{
				powerUps[powerUpType][i].spawn(alienPosition);
				break;
			}
		}
	}
	awardPoints(alienPosition);
	alien.kill();
}

void Game::spawnAlien()
{
	delayBetweenAlienSpawn -= deltaTime;
	if (delayBetweenAlienSpawn > 0.f) return;

	Vector2f spawnPosition;
	Vector2f distanceFromPlayer;
	Vector2f offset = { 64.f, 64.f };
	do
	{
		spawnPosition.x = (rand() % (int)(WORLD_WIDTH - offset.x)) + offset.x / 2.f;
		spawnPosition.y = (rand() % (int)(WORLD_HEIGHT - offset.y)) + offset.y / 2.f;
		distanceFromPlayer.x = spawnPosition.x - player.getPosition().x;
		distanceFromPlayer.y = spawnPosition.y - player.getPosition().y;
	} while ((distanceFromPlayer.x * distanceFromPlayer.x) + (distanceFromPlayer.y + distanceFromPlayer.y) < SPAWN_DISTANCE * SPAWN_DISTANCE);

	for (int i = 0; i < NB_ALIEN; i++)
	{
		if (!aliens[i].isActive()) {
			aliens[i].spawn(spawnPosition);
			delayBetweenAlienSpawn = DELAY_BETWEEN_ALIEN_SPAWN;
			break;
		}
	}
}

void Game::handleBulletCollision(Alien& alien)
{
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < NB_BLAST_BULLET; j++)
		{
			if (alien.isCircleColliding(bullets[i][j]))
			{
				if (i == 0) bullets[i][j].deactivate();
				killAlien(alien);
				return;
			}
		}
	}
}

void Game::handlePlayerCollision(Alien& alien)
{
	if (player.isInvulnerable()) return;
	if (alien.isCircleColliding(player))
	{
		if (player.hasBoost())
		{
			killAlien(alien);
			player.resetBoost();
			return;
		}

		playerLives--;
		player.kill();
		hud.setLivesText(playerLives);

		if (playerLives <= 0)
		{
			gameOver = true;
			music.pause();
			hud.setGameOver();
		}
	}
}

void Game::handleAlienCollision(Alien& alien)
{
	for (int i = 0; i < NB_ALIEN; i++)
	{
		if (&alien == &aliens[i] || aliens[i].isSpawning()) continue;
		if (alien.isCircleColliding(aliens[i]))
		{
			if (!alien.isSpawning()) alien.moveBack();
			return;
		}
	}
	if (alien.isSpawning()) alien.finishSpawning();
}
