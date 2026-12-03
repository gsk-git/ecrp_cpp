#pragma once
#include <loggerHandle.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <resourcesManager.hpp>

class button {
protected:
	UIfont fonts;	
	sf::Text text;
	sf::RectangleShape shape;
	unsigned int lableSize = 18;
	sf::Color defaultColor = sf::Color::White;	

public:
	button() : text(fonts.m_RobotoRegular, "", 18) {
		shape.setPosition(sf::Vector2f({ 0.0f, 0.0f }));
		shape.setFillColor(defaultColor);
		shape.setSize(sf::Vector2f{ 300.0f, 60.0f });
		text.setPosition({ shape.getGlobalBounds().size.x / 2, shape.getGlobalBounds().size.y / 2 });
		text.setFillColor(sf::Color::Black);
		text.setStyle(sf::Text::Regular);
	}

	void centerText() {
		sf::FloatRect textRect = text.getLocalBounds();

		// Center Bounds Origin
		text.setOrigin({
			textRect.position.x + textRect.size.x / 2,
			textRect.position.y + textRect.size.y / 2,
			});

		// Center Text
		text.setPosition({
			shape.getPosition().x + shape.getSize().x / 2,
			shape.getPosition().y + shape.getSize().y / 2 });
	}

	bool isHover (sf::RenderWindow& window) {
		sf::Vector2i pixPOS = sf::Mouse::getPosition(window);
		sf::Vector2f mousePOS = window.mapPixelToCoords(pixPOS);
		bool hovered = shape.getGlobalBounds().contains(mousePOS);

		return hovered;
	}

	void update(sf::RenderWindow& window) {
		if (isHover(window)) {
			shape.setFillColor(sf::Color::White);
		}
		else {
			shape.setFillColor(defaultColor);
		}
	}

	void draw(sf::RenderWindow& window) {
		window.draw(shape);
		window.draw(text);
	}

	void setPosition(sf::Vector2f POS) {
		shape.setPosition(POS);
		centerText();
	}

	void setFillColor(const sf::Color& color) {
		defaultColor = color;
		shape.setFillColor(color);
	}

	void setText(const std::string& label) {
		text.setString(label);
		centerText();
	}

	void setCharacterSize(unsigned int size) {
		text.setCharacterSize(size);
		centerText();
	}

	sf::FloatRect getGlobalBounds() {
		return shape.getGlobalBounds();
	}
};