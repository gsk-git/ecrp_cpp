/*
===============================================================================

Main Menu State

===============================================================================*/

#pragma once
#include <IState.hpp>
#include <uiElements.hpp>

class mainMenu : public IState {
protected:
	// Member variables
	button primaryButton, secondaryButton;

public:
	mainMenu(sf::RenderWindow& windowHandle) : IState(windowHandle) {};
	// Member functions
	void init() override {
		
		primaryButton.setText("Start Game");
		primaryButton.setFillColor(sf::Color::Blue);
		primaryButton.setPosition(sf::Vector2f(
			static_cast<float>(m_windowHandle.getSize().x) * 0.03f,
			static_cast<float>(m_windowHandle.getSize().y) * 0.9f));

		secondaryButton.setText("Exit Game");
		secondaryButton.setFillColor(sf::Color::Yellow);
		secondaryButton.setPosition(sf::Vector2f(
			static_cast<float>(primaryButton.getGlobalBounds().size.x) + ((m_windowHandle.getSize().x) * 0.03f) * 2,
			static_cast<float>(m_windowHandle.getSize().y) * 0.9f));
	};
	
	void handleEvent(const sf::Event& event) override {
		if (const auto* key = event.getIf<sf::Event::KeyReleased>()) {
			if (key->code == sf::Keyboard::Key::Q) requestExitDesktop();
			if (key->code == sf::Keyboard::Key::Escape) requestPush(stateType::PauseMenu);
		}

	};
	
	void update(float dt) override {
		primaryButton.update(m_windowHandle);
		secondaryButton.update(m_windowHandle);
	};
	
	void render(sf::RenderWindow& window) override {
		primaryButton.draw(window);
		secondaryButton.draw(window);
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