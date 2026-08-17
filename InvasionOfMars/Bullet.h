#pragma once
#include "GameObject.h"

class Bullet : public GameObject
{
public:
	Bullet();
	~Bullet();
	void init(const int textureIndex);
	void setBulletSpeed(const float bulletSpeed);
	void setSoundBuffer(const SoundBuffer& sound);
	void fire();
	void update(const float deltaTime);

private:
	float bulletSpeed;

	Sound* bulletSound = nullptr;
	Vector2f bulletMove = { 0.f, 0.f };
};