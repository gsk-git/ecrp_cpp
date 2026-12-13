/*===============================================================================

ESRO | A 2D Role-Playing Adventure Game

Explore procedurally generated worlds, discover diverse biomes,
traverse mysterious lands, and embark on an endless journey
of exploration and adventure.
===============================================================================*/

// C++ Standard Libraries
#include <cmath>
#include <tuple>
#include <vector>
#include <chrono>
#include <string>
#include <random> 
#include <fstream>
#include <cstdlib>
#include <utility>
#include <cstdint>
#include <optional>
#include <filesystem>

// Thrid Party Libraries
#include <glad/gl.h>
#include <Json/json.hpp>
#include <SFML/Audio.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window/Context.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Graphics/Rect.hpp>	
#include <SFML/Window/Window.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowBase.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Transformable.hpp>

// Project Headers
#include <Version.h>
#include <config.hpp>
#include <application.hpp>
#include <chunkManager.hpp>
#include <worldManager.hpp>
#include <playerManager.hpp>

// Windows SDK
#include <dwmapi.h>
#include <dbghelp.h>
#include <Windows.h>
#include <shellapi.h>

// dgbhelp.h for stack trace generation in case of crashes
#pragma comment(lib, "dbghelp.lib")

// Defining magic number for save file validation
/*const uint32_t magicNumber = 0x4F524553;
uint32_t gameseed;
nlohmann::json gamefile;
sf::Font mainfont;
float SCRWDT = 1920.f;
float SCRHGT = 1080.f;
unsigned int FPS = 60u;
bool ChunkBorder = false;
bool DebugMode = false;
bool SPLASH_FLAG = false;*/

// Function to handle crashes and generate minidumps
static void WriteCrashLog() {
	std::filesystem::create_directories("res/logs");
	std::ofstream log("res/logs/crash_info.txt");
	if (!log.is_open()) return;

	log << "=== GAME CRASH REPORT ===" << std::endl;
	//log << "App Version: " << APP_VERSION << std::endl;

	// Get basic OS information
	OSVERSIONINFOEX osvi;
	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	log << "Platform: Windows" << std::endl;

	// You can write additional custom info here (e.g., current game state, active map)
	log << "=========================" << std::endl;
	log.close();
}

// Crash handler function
static LONG WINAPI CustomCrashHandler(EXCEPTION_POINTERS* exceptionInfo) {
	// 1. Save dump (.dmp)
	HANDLE hFile = CreateFileA("res/logs/crash_report.dmp", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile != INVALID_HANDLE_VALUE) {
		MINIDUMP_EXCEPTION_INFORMATION miniDumpInfo;
		miniDumpInfo.ThreadId = GetCurrentThreadId();
		miniDumpInfo.ExceptionPointers = exceptionInfo;
		miniDumpInfo.ClientPointers = TRUE;

		// 1. Combine flags for a highly detailed, but reasonably sized dump
		MINIDUMP_TYPE dumpType = static_cast<MINIDUMP_TYPE>(
			MiniDumpWithIndirectlyReferencedMemory | // Gets memory near pointers on the stack
			MiniDumpWithDataSegs |                   // Gets global/static variables
			MiniDumpWithHandleData |                 // Gets OS handle information
			MiniDumpWithUnloadedModules |
			MiniDumpWithThreadInfo
			);

		// 2. Pass the custom type into the function
		MiniDumpWriteDump(
			GetCurrentProcess(),
			GetCurrentProcessId(),
			hFile,
			dumpType,
			&miniDumpInfo,
			NULL,
			NULL
		);
		CloseHandle(hFile);
	}

	// 2. Generate custom metadata log (App Version, system details, etc.)
	WriteCrashLog();

	// 3. Prompt user
	int msgboxID = MessageBoxA(NULL,
		"The game encountered a fatal error.\n\n"
		"Click OK to open the folder containing your crash reports, "
		"then please send them to the developer.",
		"Game Crashed",
		MB_OKCANCEL | MB_ICONERROR | MB_TOPMOST | MB_SETFOREGROUND
	);

	// 4. Open file explorer to the crash report directory if user clicks OK
	if (msgboxID == IDOK) {
		ShellExecuteA(NULL, "open", "res\\logs", NULL, NULL, SW_SHOWNORMAL);
	}

	return EXCEPTION_EXECUTE_HANDLER;
}
/*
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

// Handling player input
static inline void InputHandler(Player& player, float dt) {
	
	// Resetting movement direction and boost
	movedirx = 0.f;
	movediry = 0.f;
	boost = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ? 2.0f : 0.6f;
	
	// Setting running state
	player.m_IsRunning = boost == 2.0f ? true : false;
	totalspeed = speed * boost + jumpboost;
	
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
	player.move(direction * totalspeed * dt);
	player.m_playerXY.x = PLAYER_POSITION.first += direction.x * totalspeed * dt;
	player.m_playerXY.y = PLAYER_POSITION.second += direction.y * totalspeed * dt;
}

// Processing window events
static inline void ProcessWindowEvents(Player& player, sf::RenderWindow& gamewin) {
	// Process window events
	while (const std::optional event = gamewin.pollEvent()) {
		if (event->is <sf::Event::Closed>())
			gamewin.close();
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
			gamewin.close();
		}
		if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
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
}

// Generates the splash screen
static void RunSplash() {

	// Create a borderless window
	sf::RenderWindow splash(sf::VideoMode({ 800, 447 }), "ESRO_TM", sf::Style::None);
	HWND hwnd = splash.getNativeHandle();
	// Set window styles for transparency and click-through
	SetWindowLong(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED | WS_EX_TRANSPARENT);
	// Make background fully transparent using DWM
	MARGINS margins = { -1 };
	DwmExtendFrameIntoClientArea(hwnd, &margins);
	// Set window as 'Always on Top'
	SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	// Texture for the logo
	sf::Texture logoTexture;
	if (!logoTexture.loadFromFile("res/img/splash.png"))
		LOG("Splash Logo not found or path is incorrect");
	// Creating sprite for the logo
	sf::Sprite logoSprite(logoTexture);
	logoSprite.setScale(sf::Vector2f(800 / static_cast<float>(logoTexture.getSize().x), 447 / static_cast<float>(logoTexture.getSize().y)));
	// Set the origin to the center of the logo
	auto bounds = logoSprite.getLocalBounds();
	logoSprite.setOrigin(sf::Vector2f(bounds.size.x * 0.5f, bounds.size.y * 0.5f));
	logoSprite.setPosition(sf::Vector2f(static_cast<float>(splash.getSize().x) * 0.5f, static_cast<float>(splash.getSize().y) * 0.5f));
	// Chrono library to manage time
	auto start = std::chrono::steady_clock::now();
	// Set the splash window to be transparent
	while (splash.isOpen()) {
		// Check if 10 seconds passed
		auto now = std::chrono::steady_clock::now();
		if (std::chrono::duration_cast<std::chrono::seconds>(now - start).count() >= 5) {
			splash.close();
		}
		splash.clear(sf::Color(0,0,0,0));
		splash.draw(logoSprite);
		splash.display();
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
	
	uint64_t t = static_cast<uint64_t>(
	std::chrono::high_resolution_clock::now().time_since_epoch().count());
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
} */

// Starts the game
/*static void StartGame() {
	
	// Initializing game variables
	int fps = 0;
	int frames = 0;
	int seconds = 0;
	int minutes = 0;
	int day = 0;
	float dt = 0.0f;
	float playerX;
	float playerY;
	gameseed = GenerateWorldSeed();
	std::string tileType;
	std::mt19937 rng(gameseed);
	std::uniform_int_distribution dist(0, 5);
	std::tuple<int, int> playerXY = { 0, 0 };
	std::tuple<int, int> currentChunk = { 0, 0 };
	std::tuple<int, int> previousChunk = { 0, 0 };
	std::tuple<int, int> swapChunk = { 0, 0 };
	sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
	sf::RenderWindow gamewin(desktop, "ESRO™ v0.1.0", sf::Style::None);
	LOG("Initializing Game vars and seed");
	
	// Loading Assets, fonts and gameData
	LoadSpriteSheetsnew();
	LoadFonts();
	loadgame(gamefile);
	LOG("Initializing Sprite, fonts and gamefile");
	
	// Initializing game objects
	sf::View view;
	sf::Clock clock;
	sf::Clock fpsclock;
	sf::Clock debugUIclock;
	sf::Clock gameclock;
	float worlUpdateClock = 0.0f;
	sf::Time elapsed = sf::Time::Zero;
	Player player;
	WorldManager world(PLAYER_POSITION, gameseed);
	HudBox hudbox({ 350, 300 }, { 10.f, 10.f }, sf::Color(0, 0, 0, 200), sf::Color::White, 2.f);
	HudText playertext(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 1 }, sf::Color::White, sf::Text::Regular, 18);
	HudText playerpos(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 2 }, sf::Color::White, sf::Text::Regular, 18);
	HudText playerxy(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 3 }, sf::Color::White, sf::Text::Regular, 18);
	HudText cchunkxy(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 4 }, sf::Color::White, sf::Text::Regular, 18);
	HudText pchunkxy(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 5 }, sf::Color::White, sf::Text::Regular, 18);
	HudText activechunks(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 6 }, sf::Color::White, sf::Text::Regular, 18);
	HudText fpsrate(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 7 }, sf::Color::White, sf::Text::Regular, 18);
	HudText gametime(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 8 }, sf::Color::White, sf::Text::Regular, 18);
	HudText tiletype(mainfont, { hudbox.getPosition().x + 10.f, 22.5f * 9 }, sf::Color::White, sf::Text::Regular, 18);
	LOG("Initializing Game world, player and HUD");

	// Setting world seed and player position
	world.m_world_seed = dist(rng);
	player.setPosition({ PLAYER_POSITION.first, PLAYER_POSITION.second });
	
	// Setting camera center 
	sf::Vector2f cameraCenter = player.getPosition();	
	
	//Init View
	sf::Vector2f viewArea = {SCRWDT, SCRHGT};
	view.setSize(viewArea);
	view.setCenter(cameraCenter);
	LOG("Initializing Game camera");
	
	// Setting VSync and mouse cursor
	gamewin.setVerticalSyncEnabled(false);
	gamewin.setMouseCursorVisible(false);
	
	LOG("Initializing Game loop");
	//Main game loop
	while (gamewin.isOpen()) {
		
		// Delta time management
		dt = clock.restart().asSeconds();
		GameClock(gameclock, elapsed, seconds, minutes, day);
		worlUpdateClock += dt;		
		
		// Increment Frames
		frames++;
		
		//Handling windows events
		ProcessWindowEvents(player, gamewin);
		
		// Handling player inputs (keyboard)
		InputHandler(player, dt);
		
		// Setting strings to HUD elements
		if (fpsclock.getElapsedTime().asSeconds() >= 1.0f) {
			fps = frames / static_cast<int>(fpsclock.getElapsedTime().asSeconds());
			frames = 0;
			fpsclock.restart();
		}
		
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
		
		// Initializating and generating world chunks, player, view and UI elements.
		gamewin.clear();
		gamewin.setView(view);
		world.f_drawChunks(gamewin);
		if (ChunkBorder) world.ChunkBorders(gamewin);
		gamewin.draw(player);
		gamewin.setView(gamewin.getDefaultView());
		if (DebugMode) {
			// Updating debug UI elements every 0.25 seconds
			if(debugUIclock.getElapsedTime().asSeconds() >= 0.25f)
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
			gamewin.draw(hudbox);
			gamewin.draw(playertext);
			gamewin.draw(playerpos);
			gamewin.draw(playerxy);
			gamewin.draw(cchunkxy);
			gamewin.draw(pchunkxy);
			gamewin.draw(tiletype);
			gamewin.draw(activechunks);
			gamewin.draw(fpsrate);
			gamewin.draw(gametime);
		}
		gamewin.display();
	}
	LOG("Game Closed");
}*/

// Creating an array of commad line args which would be passed to application object
static std::vector<std::string> createArray(int args, char* argV[]) {
	std::vector<std::string> arr;
	if (args > 1) {
		for (int i = 0; i < args; i++) {
			arr.push_back(argV[i]);
		}
	} return arr;
}

static int openGLWin() {
	// 1. Configure OpenGL context
	sf::ContextSettings settings;

	settings.majorVersion = 3;
	settings.minorVersion = 3;

	settings.attributeFlags = sf::ContextSettings::Core;

	settings.depthBits = 24;
	settings.stencilBits = 8;

	// 2. Create SFML window
	sf::Window window(
		sf::VideoMode({ 1280, 720 }),
		"ESRO - OpenGL 3.3",
		sf::Style::Default,
		sf::State::Windowed,
		settings
	);

	window.setVerticalSyncEnabled(true);

	// 3. Activate OpenGL context
	if (!window.setActive(true))
	{
		throw std::runtime_error(
			"Failed to activate OpenGL context"
		);
	}

	// 4. Initialize GLAD 2 using SFML
	const auto loadFunction = [](const char* name) -> GLADapiproc
		{
			return reinterpret_cast<GLADapiproc>(sf::Context::getFunction(name));
		};

	if (!gladLoadGL(loadFunction))
	{
		throw std::runtime_error(
			"Failed to initialize GLAD"
		);
	}

	// 5. Verify OpenGL version
	std::cout << "OpenGL Version: "
		<< glGetString(GL_VERSION)
		<< '\n';

	std::cout << "GPU Renderer: "
		<< glGetString(GL_RENDERER)
		<< '\n';

	// 6. Configure viewport
	glViewport(0, 0, 1280, 720);

	// 7. Main loop
	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			if (const auto* resized =
				event->getIf<sf::Event::Resized>())
			{
				glViewport(
					0,
					0,
					static_cast<GLsizei>(resized->size.x),
					static_cast<GLsizei>(resized->size.y)
				);
			}
		}

		// 8. OpenGL rendering
		glClearColor(0.05f, 0.08f, 0.15f, 1.0f);

		glClear(
			GL_COLOR_BUFFER_BIT |
			GL_DEPTH_BUFFER_BIT
		);

		// 9. Present rendered frame
		window.display();
	}

	return 0;
}

//  Game main function
int main(int argCount, char* argVector[]) {

	std::cout << "Last Compiled on: " << __DATE__ << " " __TIME__ << "\n";

	// Handling unhandled exceptions or crashes and generates .dmp and .log files for debugging purposes
	SetUnhandledExceptionFilter(CustomCrashHandler);
	
	// Initializing Application with cmd arguments
	application app(createArray(argCount, argVector));
	
	//run application
	app.run();
	//openGLWin();
	// Exits game
	return EXIT_SUCCESS;
}