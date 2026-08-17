#include "PointText.h"
#include "ContentPipeline.h"

const float PointText::POINT_LABEL_LIFE_TIME = 1.5f;

PointText::PointText()
{
}

PointText::~PointText()
{
	if (pointText != nullptr) delete pointText;
}

void PointText::init()
{
	pointText = new Text(ContentPipeline::getInstance().getFont(), "", 15U);
}

void PointText::update(const float deltaTime)
{
	if (!active) return;
	lifeTime -= deltaTime;
	if (lifeTime <= 0.f) {
		deactivate();
		return;
	}
}

void PointText::draw(RenderWindow& window)
{
	if (!active) return;
	window.draw(*pointText);
}

void PointText::showPoints(const int points)
{
	this->pointText->setString(std::to_string(points));
	lifeTime = POINT_LABEL_LIFE_TIME;
	activate();
}

void PointText::setPosition(const Vector2f& position)
{
	pointText->setPosition(position);
}

void PointText::activate()
{
	active = true;
}

void PointText::deactivate()
{
	active = false;
}

bool PointText::isActive() const
{
	return active;
}
