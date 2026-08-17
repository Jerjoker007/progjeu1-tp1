#include "Player.h"
#include "ContentPipeline.h"

const float Player::COLISION_CIRCLE_RADIUS = 32.f;
const float Player::RESPAWN_DELAY = 2.f;
const float Player::INVULNERABILITY_TIME = 3.f;
const float Player::BOOST_LIFE_TIME = 5.f;
const float Player::PLAYER_MOVE_SPEED = 300.f;

Player::Player()
{

}

Player::~Player()
{
	if (hordeSound != nullptr) delete hordeSound;
	if (deathSound != nullptr) delete deathSound;
}

void Player::init()
{
	GameObject::player = this;
	setTexture(ContentPipeline::getInstance().getPlayerTexture());
	hordeSound = new Sound(ContentPipeline::getInstance().getHordeBuffer());
	deathSound = new Sound(ContentPipeline::getInstance().getPlayerDeathBuffer());
	setCollisionCircleRadius(COLISION_CIRCLE_RADIUS);
	hordeSound->play();
}

void Player::update(const Inputs& inputs, const float deltaTime)
{
	float moveSpeed = (hasBoost()) ? PLAYER_MOVE_SPEED * 1.1f : PLAYER_MOVE_SPEED;
	move({ inputs.moveHorizontal * moveSpeed * deltaTime, inputs.moveVertical * moveSpeed * deltaTime });
	if (inputs.angle != degrees(0.f))
	{
		setRotation(inputs.angle);
	}
	if (!isActive())
	{
		respawnDelay -= deltaTime;
		if (respawnDelay <= 0.f) respawn();
	}
	else if (invulnerable)
	{
		invulnerabilityLifeTime -= deltaTime;
		if (invulnerabilityLifeTime <= 0.f) {
			invulnerable = false;
			setColor(Color(255, 255, 255, 255));
		}
	}
	else if (boosted)
	{
		boostLifeTime -= deltaTime;
		if (boostLifeTime <= 0.f) resetBoost();
	}
}

void Player::kill()
{
	deactivate();
	respawnDelay = RESPAWN_DELAY;
	deathSound->play();
}

bool Player::isInvulnerable() const
{
	return invulnerable;
}

void Player::pickupBoost()
{
	setColor(Color(255, 255, 0, 255));
	boosted = true;
	boostLifeTime += BOOST_LIFE_TIME;
}

bool Player::hasBoost() const
{
	return boosted;
}

void Player::resetBoost()
{
	setColor(Color(255, 255, 255, 255));
	boosted = false;
	boostLifeTime = 0.f;
}

void Player::respawn()
{
	invulnerable = true;
	invulnerabilityLifeTime = INVULNERABILITY_TIME;
	activate();
	setColor(Color(255, 255, 255, 127));
	hordeSound->play();
}
