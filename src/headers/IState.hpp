/*
===============================================================================

IState Class

===============================================================================*/

#pragma once
#include <iostream>
#include <optional>
#include <playerManager.hpp>
#include <chunkManager.hpp>
#include <worldManager.hpp>
#include <loggerHandle.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/WindowBase.hpp>
#include <SFML/Window/WindowEnums.hpp>

enum class stateType {
	Splash,
	MainMenu,
	SettingMenu,
	PauseMenu,
	StartGame
};

enum class stateCommands {
	None,
	push,
	pop,
	replace,
	exitToGameMenu,
	exitToDesktop
};

class IState {
protected:
	stateType m_StateType = stateType::Splash;

	stateCommands m_StateCommands = stateCommands::None;

	sf::RenderWindow& m_windowHandle;
	
	void requestPop() { 
		m_StateCommands = stateCommands::pop; 	
	};
	
	void requestPush(stateType targetType) {
		m_StateCommands = stateCommands::push;
		m_StateType = targetType;
	};
	
	void requestReplace(stateType targetType) {
		m_StateCommands = stateCommands::replace;
		m_StateType = targetType;
	};
	
	void requestExitGameMenu(stateType targetType) {
		m_StateCommands = stateCommands::exitToGameMenu;
		m_StateType = targetType;
	};
	
	void requestExitDesktop() {
		m_StateCommands = stateCommands::exitToDesktop;
	};

public:
	IState(sf::RenderWindow& window) : m_windowHandle(window) {};
	
	virtual ~IState() {};
	
	virtual void init() = 0;
	
	virtual void handleEvent(const sf::Event& event) = 0;
	
	virtual void update(float dt) = 0;
	
	virtual void render(sf::RenderWindow& window) = 0;
	
	virtual void onEnter() = 0;
	
	virtual void onExit() = 0;
	
	virtual bool updateBelow() = 0;
	
	virtual bool renderBelow() = 0;
	
	virtual stateType getStateType() const  = 0;
	
	stateCommands getStateCommand() const { return m_StateCommands;  };
	
	stateType getTargetState() const { return m_StateType; };
	
	void resetCommand() { m_StateCommands = stateCommands::None; };
};