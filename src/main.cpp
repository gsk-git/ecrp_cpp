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

// Creating an array of commad line args which would be passed to application object
static std::vector<std::string> createArray(int args, char* argV[]) {
	std::vector<std::string> arr;
	if (args > 1) {
		for (int i = 0; i < args; i++) {
			arr.push_back(argV[i]);
		}
	} return arr;
}

// OpenGL IMPL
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

	LOG("Last Compiled on: " __DATE__ " " __TIME__);

	// Handling unhandled exceptions or crashes and generates .dmp and .log files for debugging purposes
	SetUnhandledExceptionFilter(CustomCrashHandler);
	
	// Initializing Application with cmd arguments
	application app(createArray(argCount, argVector));
	
	//run application
	app.run();
	//openGLWin();
	// 
	// Exits game
	return EXIT_SUCCESS;
}