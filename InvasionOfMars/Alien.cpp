#include "Alien.h"
#include "ContentPipeline.h"
#include "Constants.h"

const float Alien::MOVE_SPEED = 200.f;

Alien::Alien()
{
}

Alien::~Alien()
{
	if (deathSound != nullptr) delete deathSound;
}

void Alien::init(const int alienTextureNumber)
{
	setTexture(ContentPipeline::getInstance().getAlienTexture(alienTextureNumber));
	deathSound = new Sound(ContentPipeline::getInstance().getAlienDeathBuffer());
}

void Alien::update(const float deltaTime)
{
	if (!isActive()) return;
	Vector2f playerPos = player->getPosition();

	float moveAngle = (player->isActive())? atan2f(playerPos.y - getPosition().y, playerPos.x - getPosition().x) : atan2f(getPosition().y - playerPos.y, getPosition().x - playerPos.x);
	setRotation(radians(moveAngle));
	if (spawning)
	{
		spawningTimer -= deltaTime;
		if (spawningTimer > 0.f)
		{
			rotate(degrees(360 * (spawningTimer / SPAWN_DURATION)));
			float scale = 1.f - (spawningTimer / SPAWN_DURATION);
			setScale({ scale, scale });
		}
		return;
	}
	move({ cos(moveAngle) * MOVE_SPEED * deltaTime, sin(moveAngle) * MOVE_SPEED * deltaTime });
}

void Alien::spawn(const Vector2f& spawnPosition)
{
	setPosition(spawnPosition);
	spawning = true;
	spawningTimer = SPAWN_DURATION;
	activate();
}

void Alien::finishSpawning()
{
	if (spawningTimer > 0.f) return;
	spawning = false;
}

void Alien::kill()
{
	deactivate();
	deathSound->play();
}

bool Alien::isSpawning() const
{
	return spawning;
}

