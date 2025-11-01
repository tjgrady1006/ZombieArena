#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Bullet 
{
private:
	// Where is the bullet
	Vector2f m_Position;

	// What does the bullet look like
	RectangleShape m_BulletShape;

	// Is the bullet currently going through the air
	bool m_InFlight = false;

	// How fast does the bullet travel
	float m_BulletSpeed = 1000;

	// What fraction of 1 pixel does the bullet travel, both horizontally and vertically each frame
	// These will be derived from m_BulletSpeed
	float m_BulletDistanceX;
	float m_BulletDistanceY;

	// Some boundries so the bullet doesnt fly forever
	float m_MaxX;
	float m_MinX;
	float m_MaxY;
	float m_MinY;

public:
	// Constructor
	Bullet();

	// Stop the bullet
	void stop();

	// Returns the value of m_InFlight
	bool isInFlight();

	// Launch a new bullet
	void shoot(float startX, float startY, float xTarget, float yTarget);

	// Tell the calling code where the bullet is in the world
	FloatRect getPosition();

	// Return the actual shape (for Drawing)
	RectangleShape getShape();

	// Update the bullet each frame
	void update(float elapsedTime);
};
