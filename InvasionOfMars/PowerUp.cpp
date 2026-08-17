#include "PowerUp.h"
#include "ContentPipeline.h"

const float PowerUp::POWERUP_LIFE_TIME = 15.f;

PowerUp::PowerUp() : GameObject()
{
}

PowerUp::~PowerUp()
{
	if (pickupSound != nullptr) delete pickupSound;
}

void PowerUp::init(const int logoNumber)
{
	setTexture(ContentPipeline::getInstance().getLogoTexture(logoNumber));
	setSoundBuffer(ContentPipeline::getInstance().getTokenSoundBuffer());
}

void PowerUp::update(const float deltaTime)
{
	lifeTime -= deltaTime;
	if (lifeTime <= 0.f) deactivate();
}

void PowerUp::setSoundBuffer(const SoundBuffer& sound)
{
	if (pickupSound == nullptr) pickupSound = new Sound(sound);
	else pickupSound->setBuffer(sound);
}

void PowerUp::spawn(const Vector2f& position)
{
	setPosition(position);
	lifeTime = POWERUP_LIFE_TIME;
	activate();
}

void PowerUp::pickup()
{
	deactivate();
	pickupSound->play();
}
