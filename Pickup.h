#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Pickup 
{
private:
	// Start value for the health pickup
	const int HEALTH_START_VALUE = 50;
	const int AMMO_START_VALUE = 12;
	const int START_WAIT_TIME = 10;
	const int START_SECONDS_TO_LIVE = 5;

	// The sprite that represents this pickup
	Sprite m_Sprite;

	// THe arena that it exists in
	IntRect m_Arena;

	// How much Is this pickup worth?
	int m_Value;

	// What type of pickup is it
	// 1 = Health, 2 = Ammo
	int m_Type;

	// Handling spawning and disappearing
	bool m_Spawned;
	float m_SecondsSinceSpawn;
	float m_SecondsSinceDeSpawn;
	float m_SecondsToLive;
	float m_SecondsToWait;

public:

	//Pickup::Pickup(int type);
	Pickup(int type);

	// Prepare a new pickup
	void setArena(IntRect arena);

	void spawn();

	// Check the position of the pickup
	FloatRect getPosition();

	// Get the sprite for drawing
	Sprite getSprite();

	// Let the pickup update itself each frame
	void update(float elapsedTime);

	// Is theis pickup currently spawned
	bool isSpawned();

	// Get the perk from the pickup
	int gotIt();

	// Upgrade the value of each pickup
	void upgrade();
	
};