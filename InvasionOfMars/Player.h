#pragma once
#include "GameObject.h"
#include "Inputs.h"

class Player : public GameObject
{
public:
	Player();
	~Player();
	void init();
	void update(const Inputs& inputs, const float deltaTime);
	void kill();
	bool isInvulnerable() const;
	void pickupBoost();
	bool hasBoost() const;
	void resetBoost();

private:
	static const float PLAYER_MOVE_SPEED;
	static const float COLISION_CIRCLE_RADIUS;
	static const float RESPAWN_DELAY;
	static const float INVULNERABILITY_TIME;
	static const float BOOST_LIFE_TIME;
	
	void respawn();

	Sound* hordeSound = nullptr;
	Sound* deathSound = nullptr;

	float respawnDelay = 0.f;
	float invulnerabilityLifeTime = 0.f;
	bool invulnerable = false;
	float boostLifeTime = 0.f;
	bool boosted = false;
};

