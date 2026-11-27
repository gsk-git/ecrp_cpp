/*
===============================================================================

Main Menu State

===============================================================================*/

#pragma once
#include <IState.hpp>

class mainMenu : public IState {
protected:
	// Member variables
	sf::RectangleShape rectBox;

public:
	mainMenu(sf::RenderWindow& windowHandle) : IState(windowHandle) {};
	// Member functions
	void init() override {
		std::cout << "Hello from splash state \n";
		rectBox.setSize({ 100.f,600.f });
		rectBox.setFillColor(sf::Color::Magenta);
		rectBox.setPosition(sf::Vector2f(static_cast<float>(m_windowHandle.getSize().x) * 0.5f, static_cast<float>(m_windowHandle.getSize().y) * 0.5f));
	};
	
	void handleEvent(const sf::Event& event) override {
		if (const auto* key = event.getIf<sf::Event::KeyReleased>()) {
			if (key->code == sf::Keyboard::Key::Q) requestExitDesktop();
			if (key->code == sf::Keyboard::Key::Escape) requestPush(stateType::PauseMenu);
		}
	};
	
	void update(float dt) override {};
	
	void render(sf::RenderWindow& window) override {
		window.draw(rectBox);
	};
	
	void onEnter() override {	}
	
	void onExit() override {}
	
	bool updateBelow() override { return 0; };
	
	bool renderBelow() override { return 0; };
	
	stateType getStateType() const override
	{
		return stateType::MainMenu;
	}
};