#include "Bullet.h"
#include "ContentPipeline.h"

Bullet::Bullet() : GameObject(),
	bulletSpeed(0)
{
}

Bullet::~Bullet()
{
	if (bulletSound != nullptr) delete bulletSound;
}

void Bullet::init(const int textureIndex)
{
	setTexture(ContentPipeline::getInstance().getProjectileTexture(textureIndex));
	setSoundBuffer(ContentPipeline::getInstance().getShotBuffer());
	deactivate();
}

void Bullet::setBulletSpeed(const float bulletSpeed)
{
	this->bulletSpeed = bulletSpeed;
}

void Bullet::setSoundBuffer(const SoundBuffer& sound)
{
	if (bulletSound == nullptr) bulletSound = new Sound(sound);
	else bulletSound->setBuffer(sound);
}

void Bullet::fire()
{
	bulletMove = { bulletSpeed * cos(player->getRotation().asRadians()), bulletSpeed * sin(player->getRotation().asRadians()) };
	setPosition(player->getPosition());
	activate();
	bulletSound->play();
}

void Bullet::update(const float deltaTime)
{
	if (!isActive()) return;
	
	move(bulletMove * deltaTime);
}
