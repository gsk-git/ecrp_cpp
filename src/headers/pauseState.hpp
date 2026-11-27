/*
===============================================================================

Pause State

===============================================================================*/

#pragma once
#include <IState.hpp>

class pauseState : public IState {
protected:
	// Member variables
	sf::RectangleShape rectBox;

public:
	pauseState(sf::RenderWindow& windowHandle) : IState(windowHandle) {};

	// Member functions
	void init() override {
		rectBox.setSize({ 800.f,80.f });
		rectBox.setFillColor(sf::Color::Cyan);
		rectBox.setPosition(sf::Vector2f({ 80.f,80.f }));
	};
	
	void handleEvent(const sf::Event& event) override {
		if (const auto* key = event.getIf<sf::Event::KeyReleased>()) { 
			if (key->code == sf::Keyboard::Key::Escape) requestPop();
		}
	};
	
	void update(float dt) override {};
	
	void render(sf::RenderWindow& window) override {
		window.draw(rectBox);
	};
	
	void onEnter() override {}
	
	void onExit() override {}
	
	bool updateBelow() override { return 0; };
	
	bool renderBelow() override { return 0; };
	
	stateType getStateType() const override
	{
		return stateType::PauseMenu;
	}
};