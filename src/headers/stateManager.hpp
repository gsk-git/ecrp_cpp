/*
===============================================================================

State Manager

===============================================================================*/

#pragma once
#include <memory>
#include <vector>
#include <States.hpp>

class stateManager {
protected:
	std::vector<std::unique_ptr<IState>> m_states;	
	sf::RenderWindow& initWindowHandle;

public:
	stateManager(sf::RenderWindow& window) : initWindowHandle(window) {
		LOG("State Manager created");
		pushState(createState(stateType::Splash));
	};

	std::unique_ptr<IState> createState(stateType type) {
		switch (type) {
			case stateType::Splash:
				return std::make_unique<splash>(initWindowHandle);
				break;
			case stateType::MainMenu:
				return std::make_unique<mainMenu>(initWindowHandle);
				break;
			case stateType::PauseMenu:
				return std::make_unique<pauseState>(initWindowHandle);
				break;
			case stateType::StartGame:
				return std::make_unique<GAME>(initWindowHandle);
				break;
		}
	}

	void pushState(std::unique_ptr<IState> state) {
		m_states.push_back(std::move(state));
		m_states.back()->init();
		m_states.back()->onEnter();
	};
	
	void popState() {
		if (m_states.empty()) return
		m_states.back()->onExit();
		m_states.pop_back();
		if (!m_states.empty()) m_states.back()->onEnter();
	};

	void replaceState(std::unique_ptr<IState> state)
	{
		if (!m_states.empty())
		{
			m_states.back()->onExit();
			m_states.pop_back();
		}

		m_states.push_back(std::move(state));

		m_states.back()->init();
		m_states.back()->onEnter();
	}

	bool CloseApp() {
		return true;
	}
	
	void handleEvent(const sf::Event& event) {
		if (!m_states.empty()) m_states.back()->handleEvent(event);
	};
	
	void update(float& dt) {
		if (!m_states.empty()) m_states.back()->update(dt);
	};
	
	void render(sf::RenderWindow& window) {
		if (!m_states.empty()) m_states.back()->render(window);
	};
	
	IState* getCurrentState() {
		return m_states.empty() ? nullptr : m_states.back().get();
	};
	
	bool processPendingRequest() {

		if (m_states.empty()) return false;

		IState* current = m_states.back().get();
		stateType targetStateType = current->getTargetState();
		stateCommands targetStateCommand = current->getStateCommand();

		if (targetStateCommand == stateCommands::None) return false;

		current->resetCommand();

		switch (targetStateCommand) {
		case stateCommands::pop:
			popState();
			break;
		case stateCommands::push:
			pushState(createState(targetStateType));
			break;
		case stateCommands::replace:
			replaceState(createState(targetStateType));
			break;
		case stateCommands::exitToGameMenu:
			replaceState(createState(targetStateType));
			break;
		case stateCommands::exitToDesktop:
			return CloseApp();
		}

		return false;
	}
};
