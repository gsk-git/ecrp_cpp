/*===============================================================================

Game State

===============================================================================*/

#pragma once
#include <IState.hpp>
#include <uiElements.hpp>
#include <chunkManager.hpp>
#include <worldManager.hpp>
#include <playerManager.hpp>
#include <config.hpp>
#include <random>
#include <loggerHandle.hpp>
#include <string>

// Defining magic number for save file validation
const uint32_t magicNumber = 0x4F524553;
nlohmann::json gamefile;
sf::Font mainfont;
float SCRWDT = 1920.f;
float SCRHGT = 1080.f;
unsigned int FPS = 60u;
bool ChunkBorder = false;
bool DebugMode = false;
bool SPLASH_FLAG = false;
std::string tile;
float tileSpeed;

// Loading game data from file
static inline void loadgame(nlohmann::json& lfile) {

	std::ifstream loadfile(playerFileURI + saveFile, std::ios::binary);
	if (loadfile) {
		uint32_t uNum = 0;
		loadfile.read(reinterpret_cast<char*>(&uNum), sizeof(uNum));
		loadfile.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		loadfile >> lfile;
		if (uNum == magicNumber) {
			PLAYER_POSITION.first = lfile.at("X");
			PLAYER_POSITION.second = lfile.at("Y");
		}
		else {
			std::cout << "Corrupted save file, couldn't use this file \n" << playerFileURI + saveFile;
		}
	}
	else return;
}

// Saving game data
static inline void savegame(nlohmann::json& savefile) {

	// User file directory
	std::filesystem::create_directories(playerFileURI);
	// Creat full path for data.json
	std::string fullPATH = playerFileURI + saveFile;
	// Creating save info as json
	PlayerData data{
		PLAYER_POSITION.first,
		PLAYER_POSITION.second,
	};
	// Adding player position to json object
	savefile["X"] = data.m_playerposX;
	savefile["Y"] = data.m_playerposY;
	// Opening data.json
	std::ofstream file(fullPATH, std::ios::binary);
	if (file) {
		file.write(reinterpret_cast<const char*>(&magicNumber), sizeof(magicNumber));
		file.put('\n');
		// Writing player data onto file
		file << savefile.dump(4);
		file.close();
	}
	else {
		std::cout << "Save File corrupted, check if the below path exists \n" << fullPATH;
	}
}

// Seeting terrain based speed
static inline float tileCast(const std::string& tile) {
	if (tile == "plains")      return 1.0f;
	else if (tile == "beach")  return 0.85f;
	else if (tile == "dirt")   return 0.95f;
	else if (tile == "ocean")  return 0.0f;
	else if (tile == "forest") return 0.85f;
	else if (tile == "mountain") return 0.0f;
	else if (tile == "swamp") return 0.45f;
	else if (tile == "jungle") return 0.75f;
	else if (tile == "frozenplain") return 0.70f;
	else if (tile == "snow")  return 0.60f;

	return 1.0f;
}

// Handling player input
static inline void InputHandler(WorldManager& world, Player& player, float dt) {
	tile = world.getTileType(PLAYER_POSITION);
	tileSpeed = tileCast(tile);

	// Resetting movement direction and boost
	movedirx = 0.f;
	movediry = 0.f;
	boost = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ? 2.0f : 0.6f;
	// Setting running state
	player.m_IsRunning = boost == 2.0f ? true : false;
	totalspeed = speed * boost * tileSpeed + jumpboost;

	// Handling directional input
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
		movediry = -totalspeed;
		player.m_DirectionEnum = Directions::up;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
		movediry = totalspeed;
		player.m_DirectionEnum = Directions::down;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
		movedirx = -totalspeed;
		player.m_DirectionEnum = Directions::left;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
		movedirx = totalspeed;
		player.m_DirectionEnum = Directions::right;
	}

	// Creating directional vector
	sf::Vector2f direction({ movedirx, movediry });

	// Check if directions are not 0
	if (direction.x != 0.f || direction.y != 0.f) {
		// Getting hypotenuse length
		float length = std::sqrt((direction.x * direction.x) + (direction.y * direction.y));
		// Normalizing vector movement
		direction /= length;
	}

	// Updating player movement
	player.m_playerXY.x = PLAYER_POSITION.first += direction.x * totalspeed * dt;
	player.m_playerXY.y = PLAYER_POSITION.second += direction.y * totalspeed * dt;
	player.move(direction * totalspeed * dt);
}

// Processing window events
static inline void ProcessWindowEvents(Player& player, const sf::Event& event) {
	// Process window events
	if (const auto* keyReleased = event.getIf<sf::Event::KeyReleased>()) {
		if (keyReleased->scancode == sf::Keyboard::Scan::LControl) {
			if (!player.m_IsSitting)
				player.m_IsSitting = true;
			else
				player.m_IsSitting = false;
		}
		if (keyReleased->scancode == sf::Keyboard::Scan::Space) {
			player.m_IsJumping = true;
		}
		if (keyReleased->scancode == sf::Keyboard::Scan::B) {
			if (!ChunkBorder)
				ChunkBorder = true;
			else
				ChunkBorder = false;
		}
		if (keyReleased->scancode == sf::Keyboard::Scan::V) {
			if (!DebugMode)
				DebugMode = true;
			else
				DebugMode = false;
		}
		if (keyReleased->scancode == sf::Keyboard::Scan::M) {
			if (!Save)
				Save = true;
		}
	}
}

// Manages in-game clock
static inline void GameClock(sf::Clock& gameclock, sf::Time& elapsed, int& seconds, int& minutes, int& day) {
	elapsed += gameclock.restart();

	if (elapsed >= sf::seconds(1.0f)) {
		elapsed -= sf::seconds(1.0f);
		seconds++;
	}
	if (seconds >= 60) {
		seconds = 0;
		minutes++;
	}
	if (minutes >= 60) {
		minutes = 0;
		day++;
	}
}

// Generates a random world seed
static inline uint32_t GenerateWorldSeed() noexcept {

	uint64_t t = static_cast<uint64_t>( std::chrono::high_resolution_clock::now().time_since_epoch().count());
	// xorshift mix to spread bits
	t ^= t >> 33;
	t *= 0xff51afd7ed558ccdULL;
	t ^= t >> 33;
	t *= 0xc4ceb9fe1a85ec53ULL;
	t ^= t >> 33;
	return static_cast<uint32_t>(t & 0xFFFFFFFFu);
}

// Loads all player sprite sheets 
static bool LoadSpriteSheetsnew() {
	// Loading all player textures
	for (std::size_t i = 0; i < StateCount; ++i) {
		// Convert string_view ? std::string for SFML
		std::string path{ kTexturePaths[i] };
		if (!kTextures[i].loadFromFile(path)) {
			std::cout << ("Failed to load texture: " + path);
			return false;
		}
		// set smoothing (or disable) on success if desired
		kTextures[i].setSmooth(false);
	}
	return true;
}

// Loads the main font for the game
static bool LoadFonts() {
	if (!mainfont.openFromFile("res/fonts/Roboto.ttf")) {
		LOG("Font not found or path is incorrect");
		return false;
	}
	return true;
}

class GAME : public IState {

protected:
	const UIfont m_font;
	// Initializing game variables
	int fps = 0;
	int frames = 0;
	int seconds = 0;
	int minutes = 0;
	int day = 0;
	float dt = 0.0f;
	float playerX;
	float playerY;
	uint32_t gameseed = 23091995;
	std::string tileType;
	std::mt19937 rng{gameseed};
	std::uniform_int_distribution<int> dist{ 0, 5 };
	std::tuple<int, int> playerXY = { 0, 0 };
	std::tuple<int, int> currentChunk = { 0, 0 };
	std::tuple<int, int> previousChunk = { 0, 0 };
	std::tuple<int, int> swapChunk = { 0, 0 };
	sf::View view;
	sf::Clock clock;
	sf::Clock fpsclock;
	sf::Clock debugUIclock;
	sf::Clock gameclock;
	float worlUpdateClock = 0.0f;
	sf::Time elapsed = sf::Time::Zero;
	Player player;
	WorldManager world{ PLAYER_POSITION, gameseed };
	HudBox hudbox;
	HudText playertext;
	HudText playerpos;
	HudText playerxy;
	HudText cchunkxy;
	HudText pchunkxy;
	HudText activechunks;
	HudText fpsrate;
	HudText gametime;
	HudText tiletype;
	// Setting camera center 
	sf::Vector2f cameraCenter = player.getPosition();
	//Init View
	sf::Vector2f viewArea = { SCRWDT, SCRHGT };
	sf::Vector2f m_moveTarget{};
	bool m_hasMoveTarget = false;

public:

	GAME(sf::RenderWindow& windowHandle) : IState(windowHandle),
	hudbox({ 350, 300 }, { 10.f, 10.f }, sf::Color(0, 0, 0, 200), sf::Color::White, 2.f),
	playertext(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], {hudbox.getPosition().x + 10.f, 22.5f * 1}, sf::Color::White, sf::Text::Regular, 18),
	playerpos(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 2 }, sf::Color::White, sf::Text::Regular, 18),
	playerxy(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 3 }, sf::Color::White, sf::Text::Regular, 18),
	cchunkxy(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 4 }, sf::Color::White, sf::Text::Regular, 18),
	pchunkxy(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 5 }, sf::Color::White, sf::Text::Regular, 18),
	activechunks(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 6 }, sf::Color::White, sf::Text::Regular, 18),
	fpsrate(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 7 }, sf::Color::White, sf::Text::Regular, 18),
	gametime(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 8 }, sf::Color::White, sf::Text::Regular, 18),
	tiletype(m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], { hudbox.getPosition().x + 10.f, 22.5f * 9 }, sf::Color::White, sf::Text::Regular, 18) {
	};

	void init() override {

		LOG("Initializing Game vars and seed");
		// Loading Assets, fonts and gameData
		LOG("Initializing Sprite, fonts and gamefile");
		LoadSpriteSheetsnew();
		LoadFonts();
		loadgame(gamefile);
		LOG("Initializing Game world, player and HUD");
		// Setting world seed and player position
		world.m_world_seed = dist(rng);
		player.setPosition({ PLAYER_POSITION.first, PLAYER_POSITION.second });		
		// Initializing camera
		view.setSize(viewArea);
		view.setCenter(cameraCenter);
		LOG("Initializing Game camera");
		// Setting VSync and mouse cursor
		m_windowHandle.setVerticalSyncEnabled(false);
	}

	void handleEvent(const sf::Event& event) override {
		//Handling windows events
		ProcessWindowEvents(player, event);
		
		if (const auto* key = event.getIf<sf::Event::KeyReleased>()) {
			if (key->code == sf::Keyboard::Key::Escape) requestPush(stateType::PauseMenu);
			if (key->code == sf::Keyboard::Key::Q) requestReplace(stateType::MainMenu);
		}

		if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>())
		{
			if (mouse->button == sf::Mouse::Button::Left)
			{
				m_moveTarget = m_windowHandle.mapPixelToCoords(mouse->position, view);

				m_hasMoveTarget = true;
			}
		}
	}

	void update(float dt) override {
		// Delta time management
		dt = clock.restart().asSeconds();
		GameClock(gameclock, elapsed, seconds, minutes, day);
		worlUpdateClock += dt;

		// Increment Frames
		frames++;

		// Setting strings to HUD elements
		if (fpsclock.getElapsedTime().asSeconds() >= 1.0f) {
			fps = frames / static_cast<int>(fpsclock.getElapsedTime().asSeconds());
			frames = 0;
			fpsclock.restart();
		}

		// Handling player inputs (keyboard)
		InputHandler(world, player, dt);

		// Updating player position, chunk and tile type
		playerX = PLAYER_POSITION.first;
		playerY = PLAYER_POSITION.second;

		// Getting current chunk and player XY position
		swapChunk = getChunkXY(PLAYER_POSITION);

		// Getting player XY position and tile type
		playerXY = getPlayerXY(PLAYER_POSITION);
		tileType = world.getTileType(PLAYER_POSITION);

		// Updating world player chunk position
		world.m_playerchunk_X = static_cast<float>(std::get<0>(swapChunk));
		world.m_playerchunk_Y = static_cast<float>(std::get<1>(swapChunk));

		// Updating current and previous chunk values
		if (swapChunk != currentChunk) {
			previousChunk = currentChunk;
			currentChunk = swapChunk;
			world.getRequiredChunks();
		}

		// New required chunks will be generated for every 5ms to prevent frame drops, and world will be updated with new chunks
		if (worlUpdateClock >= 0.1f) {
			world.update(dt);
			worlUpdateClock = 0.0f;
		}

		player.update(dt);

		// Smooth logical camera
		sf::Vector2f targetCenter = player.getPosition();
		cameraCenter += (targetCenter - cameraCenter) * (1.5f * dt);
		sf::Vector2f drawCenter = cameraCenter;
		drawCenter.x = std::floor(drawCenter.x);
		drawCenter.y = std::floor(drawCenter.y);
		view.setCenter(drawCenter);

		// Saving game data
		if (Save) {
			savegame(gamefile);
			Save = false;
		}
	}

	void render(sf::RenderWindow& window) {
		window.setView(view);
		world.f_drawChunks(window);
		if (ChunkBorder) world.ChunkBorders(window);
		window.draw(player);
		window.setView(window.getDefaultView());
		if (DebugMode) {
			// Updating debug UI elements every 0.25 seconds
			if (debugUIclock.getElapsedTime().asSeconds() >= 0.25f)
			{
				playertext.setString("Player State: " + std::string(kStateNames[to_index(player.m_StateEnum)]));
				playerpos.setString(std::format("Global POS: X::{:.2f}, Y::{:.2f}", playerX, playerY));
				playerxy.setString(std::format("Player POS: X::{}, Y::{}", std::get<0>(playerXY), std::get<1>(playerXY)));
				cchunkxy.setString(std::format("currentChunk: X::{}, Y::{}", (std::get<0>(currentChunk)), std::get<1>(currentChunk)));
				pchunkxy.setString(std::format("previousChunk: X::{}, Y::{}", std::get<0>(previousChunk), std::get<1>(previousChunk)));
				tiletype.setString(std::format("TileType: {}", tileType));
				activechunks.setString(std::format("activeChunk: {}", world.m_active_chunks.size()));
				fpsrate.setString(std::format("FPS: {}", fps));
				gametime.setString(std::format("Game Time : {:0>2}:{:0>2}", minutes, seconds));
				debugUIclock.restart();
			}
			// Drawing debug UI elements
			window.draw(hudbox);
			window.draw(playertext);
			window.draw(playerpos);
			window.draw(playerxy);
			window.draw(cchunkxy);
			window.draw(pchunkxy);
			window.draw(tiletype);
			window.draw(activechunks);
			window.draw(fpsrate);
			window.draw(gametime);
		}
	}

	void onEnter() override {}

	void onExit() override {}

	bool updateBelow() override { return 0; }

	bool renderBelow() override { return 0; }

	stateType getStateType() const override {
		return stateType::StartGame;
	}
};