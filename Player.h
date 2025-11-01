#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Player 
{
private:
	const float START_SPEED = 200;
	const float START_HEALTH = 100;

	// Where is the player
	Vector2f m_Position;

	// Add a sprite
	Sprite m_Sprite;

	// Add a texture
	Texture m_Texture;

	// Screen Resolution
	Vector2f m_Resolution;

	// What size is the current area
	IntRect m_Arena;

	// How big is each tile of the arena
	int m_TileSize;

	// Which direction is the player currently moving in
	bool m_UpPressed;
	bool m_DownPressed;
	bool m_LeftPressed;
	bool m_RightPressed;

	// How much health has the player got
	int m_Health;

	// What is the maximum health a player can have
	int m_MaxHealth;

	// When was the player last hit
	Time m_LastHit;

	// Speed in Pixels per second
	float m_Speed;

public:
	Player();

	// Prepares the object ready to be used
	void spawn(IntRect arena, Vector2f resolution, int tileSize);

	// Call this at the end of every game
	void resetPlayerStats();

	// Handle the player getting hit by a zombie
	bool hit(Time timeHit);

	// How long ago was the player last hit
	Time getLastHitTime();

	// Where is the player
	FloatRect getPosition();

	// Where is the center of the player
	Vector2f getCenter();

	// What angle is the player facing
	float getRotation();

	// Send a copy of the sprite to the main function
	Sprite getSprite();

	// The next four functions move the player
	void moveRight();
	void moveLeft();
	void moveDown();
	void moveUp();

	// The next four functions stop the player moving
	void stopRight();
	void stopLeft();
	void stopDown();
	void stopUp();

	// Call this function once every frame
	void update(float elapsedTime, Vector2i mousePosition);

	// Give the player a speed boost
	void upgradeSpeed();

	// Give the player some health
	void upgradeHealth();

	// Increase the max health of the player
	void increaseHealthLevel(int amount);

	// How much health has the player currently got
	int getHealth();

};