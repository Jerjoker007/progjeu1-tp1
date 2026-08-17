#pragma once
#include "GameObject.h"

class Alien : public GameObject
{
public:
	Alien();
	~Alien();
	void init(const int alienTextureNumber);
	void update(const float deltaTime);
	void spawn(const Vector2f& spawnPosition);
	void finishSpawning();
	void kill();
	bool isSpawning() const;

private:
	static const float MOVE_SPEED;
	
	float spawningTimer = 0.f;
	bool spawning = false;
	Sound* deathSound;
};

