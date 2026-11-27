/*
===============================================================================

Splash State

===============================================================================*/

#pragma once
#include <IState.hpp>

class splash : public IState {

protected:
	// Member variables
	sf::RectangleShape rectBox;
	sf::Texture m_texture;
	std::optional<sf::Sprite> logosprite;
	std::chrono::time_point<std::chrono::steady_clock> start = std::chrono::steady_clock::now();

public:	
	// Member functions
	splash(sf::RenderWindow& windowHandle) : IState(windowHandle), m_texture(), logosprite(m_texture) {};
	
	void init() override {
		// Texture for the logo
		if (!m_texture.loadFromFile("res/img/splash.png"))
		{
			std::cerr << "Failed to load splash.png\n";
			return;
		}

		// Construct sprite AFTER texture loading
		logosprite.emplace(m_texture);

		// Now configure the sprite
		logosprite->setScale({
			800.f / static_cast<float>(m_texture.getSize().x),
			400.f / static_cast<float>(m_texture.getSize().y)
			});

		auto bounds = logosprite->getLocalBounds();

		logosprite->setOrigin({
			bounds.size.x * 0.5f,
			bounds.size.y * 0.5f
			});

		auto size = m_windowHandle.getSize();

		logosprite->setPosition({
			static_cast<float>(size.x) * 0.5f,
			static_cast<float>(size.y) * 0.5f
			});
		start;
	};
	
	void handleEvent(const sf::Event& event) override {
	};
	
	void update(float dt) override {
		std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
		if (std::chrono::duration_cast<std::chrono::seconds>(now - start).count() >= 5) requestReplace(stateType::MainMenu);
	};
	
	void render(sf::RenderWindow& window) override {
		window.draw(*logosprite);
	};
	
	void onEnter() override {}
	
	void onExit() override {}
	
	bool updateBelow() override { return 0; };
	
	bool renderBelow() override { return 0; };
	
	stateType getStateType() const override { return stateType::Splash; }
};