#pragma region Include files

#include <sstream>
#include <fstream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Player.h"
#include "ZombieArena.h"
#include "TextureHolder.h"
#include "Bullet.h"
#include "Pickup.h"

using namespace sf;
#pragma endregion

int main() 
{

#pragma region GameSetup

	// Here is the instance of TextureHolder
	TextureHolder holder;

	// The game will always be in one of four states
	enum class State{ PAUSED, LEVELING_UP, GAME_OVER, PLAYING };

	// Start with the GAME OVER state
	State state = State::GAME_OVER;

	// Get the screen resolution and create an SFML window
	Vector2f resolution;
	resolution.x = VideoMode::getDesktopMode().width;
	resolution.y = VideoMode::getDesktopMode().height;

	RenderWindow window(VideoMode(resolution.x, resolution.y), "Zombie Arena", Style::Fullscreen);

	// Create an SFML View for the main action
	View mainView(sf::FloatRect(0, 0, resolution.x, resolution.y));

	// Here is a clock to track everything
	Clock clock;

	// How long has the PLAYING state been active
	Time gameTimeTotal;

	// Where is the mouse in relation to world coordinates
	Vector2f mouseWorldPosition;

	// Where is the mouse in relation to screen coordinates
	Vector2i mouseScreenPosition;

	// Create an instance of the player class
	Player player;

	// The boundaries of the arena
	IntRect arena;

	// Create the background 
	VertexArray background;

	// Load the texture for the background vertex array
	Texture textureBackground = TextureHolder::GetTexture("graphics/background_sheet.png");

	// Prepare for a horde of Zombies
	int numZombies;
	int numZombiesAlive;
	Zombie* zombies = nullptr;

	// 100 Bullets for the ammo
	Bullet bullets[100];
	int currentBullet = 0;
	int bulletsSpare = 24;
	int bulletsInClip = 6;
	int clipSize = 6;
	float fireRate = 2;
	// When was the fire button last pressed?
	Time lastPressed;

	// Hide the mouse pointer and replace it with a crosshair
	window.setMouseCursorVisible(true);
	Sprite spriteCrosshair;
	Texture textureCrosshair = TextureHolder::GetTexture("graphics/crosshair.png");

	spriteCrosshair.setTexture(textureCrosshair);
	spriteCrosshair.setOrigin(25, 25);

	// Create a couple of pickups
	Pickup healthPickup(1);
	Pickup ammoPickup(2);

	// Game Stats
	int score = 0;
	int hiScore = 0;

	// For the home/game over screen
	Sprite spriteGameOver;
	Texture textureGameOver = TextureHolder::GetTexture("graphics/za_background.png");
	spriteGameOver.setTexture(textureGameOver);
	spriteGameOver.setPosition(0, 0);

#pragma region HUD TEXT
	// Creat a view for a HUD
	View hudView(sf::FloatRect(0, 0, resolution.x, resolution.y));

	// Create a sprite for the ammo icon
	Sprite spriteAmmoIcon;
	Texture textureAmmoIcon = TextureHolder::GetTexture("graphics/ammo_icon.png");
	spriteAmmoIcon.setTexture(textureAmmoIcon);
	spriteAmmoIcon.setPosition(20, 980);

	// Load the font
	Font font;
	font.loadFromFile("font/zombiecontrol.ttf");

	// Paused Screen
	Text pausedText;
	pausedText.setFont(font);
	pausedText.setCharacterSize(155);
	pausedText.setFillColor(Color::White);
	pausedText.setPosition(400, 400);
	pausedText.setString("Press Enter \nTo Continue");

	// Game Over Screen
	Text gameOverText;
	gameOverText.setFont(font);
	gameOverText.setCharacterSize(125);
	gameOverText.setFillColor(Color::White);
	gameOverText.setPosition(250, 850);
	gameOverText.setString("Press Enter To Play");

	// Levelling up Screen
	Text levelUpText;
	levelUpText.setFont(font);
	levelUpText.setCharacterSize(80);
	levelUpText.setFillColor(Color::White);
	levelUpText.setPosition(150, 250);
	std::stringstream leavelUpStream;
	leavelUpStream <<
		"1 - Increased Rate of Fire" <<
		"\n2 - Increased Clip Size" <<
		"\n3 - Increase Max Health" <<
		"\n4 - Increase Run Speed" <<
		"\n5 - More and Better Health Pickups" <<
		"\n6 - More and better Ammo Pickups";
	levelUpText.setString(leavelUpStream.str());

	// Ammo
	Text ammoText;
	ammoText.setFont(font);
	ammoText.setCharacterSize(55);
	ammoText.setFillColor(Color::White);
	ammoText.setPosition(200, 980);

	// Score
	Text scoreText;
	scoreText.setFont(font);
	scoreText.setCharacterSize(55);
	scoreText.setFillColor(Color::White);
	scoreText.setPosition(20, 0);

	// Load the high score from a text file
	std::ifstream inputFile("gamedata/scores.txt");
	if (inputFile.is_open()) 
	{
		// >>Reads the data
		inputFile >> hiScore;
		inputFile.close();
	}

	// High Score
	Text hiScoreText;
	hiScoreText.setFont(font);
	hiScoreText.setCharacterSize(55);
	hiScoreText.setFillColor(Color::White);
	hiScoreText.setPosition(1400, 0);
	std::stringstream s;
	s << "High Score: " << hiScore;
	hiScoreText.setString(s.str());

	// Zombies Remaining
	Text zombiesRemainingText;
	zombiesRemainingText.setFont(font);
	zombiesRemainingText.setCharacterSize(55);
	zombiesRemainingText.setFillColor(Color::White);
	zombiesRemainingText.setPosition(1500, 980);
	zombiesRemainingText.setString("Zombies: 100");

	// Wave Number 
	int wave = 0;
	Text waveNumberText;
	waveNumberText.setFont(font);
	waveNumberText.setCharacterSize(55);
	waveNumberText.setFillColor(Color::White);
	waveNumberText.setPosition(1250, 980);
	waveNumberText.setString("Wave: 0");

	// Health Bar
	RectangleShape healthBar;
	healthBar.setFillColor(Color::Red);
	healthBar.setPosition(450, 980);

	// Debug HUD
	Text debugText;
	debugText.setFont(font);
	debugText.setCharacterSize(25);
	debugText.setFillColor(Color::White);
	debugText.setPosition(20, 220);
	std::ostringstream ss;

	// When did the HUD last get updated
	int framesSinceLastHUDUpdate = 0;

	// How often (in frames) should we update the HUD
	int fpsMeasurmentFrameInterval = 1000;

#pragma endregion

#pragma region SoundBuffers

	// Prepare the hit sound
	SoundBuffer hitBuffer;
	hitBuffer.loadFromFile("sounds/hit.wav");
	Sound hit;
	hit.setBuffer(hitBuffer);

	// prepare the splat sound
	SoundBuffer splatBuffer;
	splatBuffer.loadFromFile("sounds/splat.wav");
	Sound splat;
	splat.setBuffer(splatBuffer);

	// Prepare the shoot sound
	SoundBuffer shootBuffer;
	shootBuffer.loadFromFile("sounds/shoot.wav");
	Sound shoot;
	shoot.setBuffer(shootBuffer);

	// Prepare the reload sound
	SoundBuffer reloadBuffer;
	reloadBuffer.loadFromFile("sounds/reload.wav");
	Sound reload;
	reload.setBuffer(reloadBuffer);

	// Prepare the failed sound
	SoundBuffer reloadFailedBuffer;
	reloadFailedBuffer.loadFromFile("sounds/reload_fail.wav");
	Sound reloadFailed;
	reloadFailed.setBuffer(reloadFailedBuffer);

	// Prepare the power-up sound
	SoundBuffer powerupBuffer;
	powerupBuffer.loadFromFile("sounds/powerup.wav");
	Sound powerup;
	powerup.setBuffer(powerupBuffer);

	// Prepare the Pick-up sound
	SoundBuffer pickupBuffer;
	pickupBuffer.loadFromFile("sounds/pickup.wav");
	Sound pickup;
	pickup.setBuffer(pickupBuffer);

#pragma endregion


#pragma endregion

#pragma region Window.isOpen

	//									 *********   The Main Game Loop   ************

	while (window.isOpen()) 
	{
#pragma region Player Input

#pragma region Events Polling
		// Handle events by polling
		Event event;
		while (window.pollEvent(event)) 
		{
			if (event.type == Event::KeyPressed) 
			{

				// Pause a game while playing
				if (event.key.code == Keyboard::Return && state == State::PLAYING) 
				{
					state = State::PAUSED;
				}

				// Restart while paused
				else if (event.key.code == Keyboard::Return && state == State::PAUSED) 
				{
					state = State::PLAYING;
					// Reset the clock so there isnt a frame jump
					clock.restart();
				}

				// Start a new game while in GAME_OVER state
				else if (event.key.code == Keyboard::Return && state == State::GAME_OVER) 
				{
					state = State::LEVELING_UP;
					wave = 0;
					score = 0;

					// Prepare the gun and ammo for the next game
					currentBullet = 0;
					bulletsSpare = 24;
					bulletsInClip = 6;
					clipSize = 6;
					fireRate = 1;

					// Reset the players Stats
					player.resetPlayerStats();
				}

				if (state == State::PLAYING) 
				{
					// Reloading
					if (event.key.code == Keyboard::R) 
					{
						if (bulletsSpare >= clipSize) 
						{
							// Plenty of bullets. Reload
							bulletsInClip = clipSize;
							bulletsSpare -= clipSize;
							reload.play();
						}
						else if(bulletsSpare > 0)
						{
							// Only a few bullets left
							bulletsInClip = bulletsSpare;
							bulletsSpare = 0;
							reload.play();
						}
						else 
						{
							reloadFailed.play();
						}
					}

				}
			}
		} // End Event Polling
#pragma endregion

#pragma region Player Quiting
		// Handle the player quitting
		if (Keyboard::isKeyPressed(Keyboard::Escape)) 
		{
			window.close();
		}
#pragma endregion

#pragma region WASD While Playing
		// Handle WASD while playing
		if (state == State::PLAYING) 
		{
			// Handle the pressing and releasing of the WASD keys
			if (Keyboard::isKeyPressed(Keyboard::W)) 
			{
				player.moveUp();
			}
			else 
			{
				player.stopUp();
			}

			if (Keyboard::isKeyPressed(Keyboard::S)) 
			{
				player.moveDown();
			}
			else 
			{
				player.stopDown();
			}

			if (Keyboard::isKeyPressed(Keyboard::A)) 
			{
				player.moveLeft();
			}
			else 
			{
				player.stopLeft();
			}

			if (Keyboard::isKeyPressed(Keyboard::D)) 
			{
				player.moveRight();
			}
			else 
			{
				player.stopRight();
			}

			// Fire a Bullet
			if (Mouse::isButtonPressed(sf::Mouse::Left)) 
			{
				if (gameTimeTotal.asMilliseconds() - lastPressed.asMilliseconds() > 1000 / fireRate && bulletsInClip > 0) 
				{
					// Pass the centre of the player and the centre of the cross-hair to the shoot function
					bullets[currentBullet].shoot(player.getCenter().x, player.getCenter().y, mouseWorldPosition.x, mouseWorldPosition.y);

					currentBullet++;

					if (currentBullet > 99) 
					{
						currentBullet = 0;
					}
					lastPressed = gameTimeTotal;

					shoot.play();

					bulletsInClip--;
				}
			}// End Fire Bullet
		}// END WASD while playing
#pragma endregion

#pragma region LEVELING_UP state
		// Handle the LEVELING_UP state
		if (state == State::LEVELING_UP) 
		{

			// Handle the player LEVELING UP
			if (event.key.code == Keyboard::Num1) 
			{
				// Increase Fire Rate
				fireRate++;
				state = State::PLAYING;
			}

			if (event.key.code == Keyboard::Num2) 
			{
				// Increase Clip Size
				clipSize += clipSize;
				state = State::PLAYING;
			}

			if (event.key.code == Keyboard::Num3) 
			{
				// Increase Health
				player.upgradeHealth();
				state = State::PLAYING;
			}

			if (event.key.code == Keyboard::Num4) 
			{
				// Increase Speed
				player.upgradeSpeed();
				state = State::PLAYING;
			}

			if (event.key.code == Keyboard::Num5) 
			{
				// Upgrade Pickup
				healthPickup.upgrade();
				state = State::PLAYING;
			}

			if (event.key.code == Keyboard::Num6) 
			{
				// Upgrade pickup
				ammoPickup.upgrade();
				state = State::PLAYING;
			}

			if (state == State::PLAYING) 
			{

				// Increase the Wave Number
				wave++;

				// Prepare the level 
				arena.width = 800 + (wave * 20);
				arena.height = 800 + (wave * 20);
				arena.left = 0;
				arena.top = 0;

				// Pass the vertex array by reference (Using &) to the createBackground function
				int tileSize = createBackground(background, arena);

				// Spawn the player in the middle of the arena
				player.spawn(arena, resolution, tileSize);

				// Configure the pick-ups
				healthPickup.setArena(arena);
				ammoPickup.setArena(arena);

				// Create a horde of zombies
				numZombies = 5 * wave;

				// Delete the previously allocated memory(if it exists)
				delete[] zombies;
				zombies = createHorde(numZombies, arena);
				numZombiesAlive = numZombies;

				// Play the powerup sound
				powerup.play();

				// Reset the clock so there isnt a frame jump
				clock.restart();
			}
		} // End LEVELING UP
#pragma endregion

#pragma endregion

#pragma region Update The Frame

		if (state == State::PLAYING) 
		{

			// Update the delta time
			Time dt = clock.restart();

			// Update the total game time
			gameTimeTotal += dt;

			// Make a decimal fraction of 1 from the delta time
			float dtAsSeconds = dt.asSeconds();

			// Where is the mouse pointer
			mouseScreenPosition = Mouse::getPosition();

			// Convert mouse position to world coordinates of mainView
			mouseWorldPosition = window.mapPixelToCoords(Mouse::getPosition(), mainView);

			// Set the crosshair to the mouse world location
			spriteCrosshair.setPosition(mouseWorldPosition);

			// Update the player 
			player.update(dtAsSeconds, Mouse::getPosition());

			// Make a note of the players new position
			Vector2f playerPosition(player.getCenter());

			// Make a view centre around the player
			mainView.setCenter(player.getCenter());

			// Loop through each zombie and update them
			for (int i = 0; i < numZombies; i++) 
			{
				if (zombies[i].isAlive()) 
				{
					zombies[i].update(dt.asSeconds(), playerPosition);
				}
			}

			// Update any bullets that are in flight
			for (int i = 0; i < 100; i++) 
			{
				if (bullets[i].isInFlight()) 
				{
					bullets[i].update(dtAsSeconds);
				}
			}

			// Update the pickups
			healthPickup.update(dtAsSeconds);
			ammoPickup.update(dtAsSeconds);

			// Collision Detection
			// Have any zombies beens shot
			for (int i = 0; i < 100; i++) 
			{
				for (int j = 0; j < numZombies; j++) 
				{
					if (bullets[i].isInFlight() && zombies[j].isAlive()) 
					{
						if (bullets[i].getPosition().intersects(zombies[j].getPosition())) 
						{
							// Stop the bullet
							bullets[i].stop();

							// Register the hit and see if it was a kill
							if (zombies[j].hit()) 
							{
								// Not just a hit but a kill too
								score += 10;
								if (score >= hiScore) 
								{
									hiScore = score;
								}

								numZombiesAlive--;

								// When all the zombies are dead
								if (numZombiesAlive == 0) 
								{
									state = State::LEVELING_UP;
								}
							}
							splat.play();
						}
					}
				}
			}// End Zombie being shot

			// Have the zombies touched the player
			for (int i = 0; i < numZombies; i++) 
			{
				if (player.getPosition().intersects(zombies[i].getPosition()) && zombies[i].isAlive()) 
				{
					if (player.hit(gameTimeTotal)) 
					{
						hit.play();
					}
					if (player.getHealth() <= 0) 
					{
						state = State::GAME_OVER;

						std::ofstream outputFile("gamedata/scores.txt");
						// <<Writes the data
						outputFile << hiScore;
						outputFile.close();
					}
				}
			}// End Player being touched

			// Has the player touched an health pickup
			if (player.getPosition().intersects(healthPickup.getPosition()) && healthPickup.isSpawned()) 
			{
				player.increaseHealthLevel(healthPickup.gotIt());
				pickup.play();
			}

			// Has the player touched an ammo pickup
			if (player.getPosition().intersects(ammoPickup.getPosition()) && ammoPickup.isSpawned()) 
			{
				bulletsSpare += ammoPickup.gotIt();
				reload.play();
			}

			// Size up the health bar
			healthBar.setSize(Vector2f(player.getHealth() * 3, 50));

			// Increment the number of frames since the previous update
			framesSinceLastHUDUpdate++;

			// Re-calculate every fpsMeasurementFrameInterval frames
			if (framesSinceLastHUDUpdate > fpsMeasurmentFrameInterval) 
			{
				// Update game HUD text
				std::stringstream ssAmmo;
				std::stringstream ssScore;
				std::stringstream ssHiScore;
				std::stringstream ssWave;
				std::stringstream ssZombiesAlive;

				// Update the ammo text
				ssAmmo << bulletsInClip << "/" << bulletsSpare;
				ammoText.setString(ssAmmo.str());

				// Update the score text
				ssScore << "Score: " << score;
				scoreText.setString(ssScore.str());

				// Update the High Score text
				ssHiScore << "High Score: " << hiScore;
				hiScoreText.setString(ssHiScore.str());

				// Update the wave
				ssWave << "Wave: " << wave;
				waveNumberText.setString(ssWave.str());

				// Update the number of zombies left alive
				ssZombiesAlive << "Zombies: " << numZombiesAlive;
				zombiesRemainingText.setString(ssZombiesAlive.str());

				framesSinceLastHUDUpdate = 0;
			}// End of updating HUD
		}

#pragma endregion

#pragma region Draw the Scene

		if (state == State::PLAYING) {

			window.clear(); 

			// Set the mainView to be displayed in the window
			// And draw everything related to it
			window.setView(mainView);

			// Draw the background 
			window.draw(background, &textureBackground);

			// Draw the zombies
			for (int i = 0; i < numZombies; i++) {
				window.draw(zombies[i].getSprite());
			}

			for (int i = 0; i < 100; i++) {
				if (bullets[i].isInFlight()) {
					window.draw(bullets[i].getShape());
				}
			}

			// Draw the player
			window.draw(player.getSprite());

			// Draw the pickups, if any are spawned
			if (ammoPickup.isSpawned()) {
				window.draw(ammoPickup.getSprite());
			}

			if (healthPickup.isSpawned()) {
				window.draw(healthPickup.getSprite());
			}

			// Draw the crosshair
			window.draw(spriteCrosshair);

			// Switch to the HUD View
			window.setView(hudView);

			// Draw all the HUD elements
			window.draw(spriteAmmoIcon);
			window.draw(ammoText);
			window.draw(scoreText);
			window.draw(hiScoreText);
			window.draw(healthBar);
			window.draw(waveNumberText);
			window.draw(zombiesRemainingText);
		}

		if (state == State::LEVELING_UP) {

			window.draw(spriteGameOver);
			window.draw(levelUpText);

		}

		if (state == State::PAUSED) {

			window.draw(pausedText);

		}

		if (state == State::GAME_OVER) {

			window.draw(spriteGameOver);
			window.draw(gameOverText);
			window.draw(scoreText);
			window.draw(hiScoreText);

		}

		window.display();
#pragma endregion

	} // End Game Loop

	// Delete the previously allocated memory (if it exists)
	delete[] zombies;

#pragma endregion

	return 0;
}