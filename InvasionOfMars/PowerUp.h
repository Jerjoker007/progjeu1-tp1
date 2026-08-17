#pragma once
#include "GameObject.h"

class PowerUp : public GameObject
{
public:
	PowerUp();
	~PowerUp();
	void init(const int logoNumber);
	void update(const float deltaTime);
	void setSoundBuffer(const SoundBuffer& sound);
	void spawn(const Vector2f& position);
	void pickup();
private:
	static const float POWERUP_LIFE_TIME;

	float lifeTime = 0.f;

	Sound* pickupSound = nullptr;
};

