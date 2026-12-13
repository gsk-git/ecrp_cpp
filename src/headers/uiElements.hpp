#pragma once
#include <loggerHandle.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <resourcesManager.hpp>

class button {
protected:
	std::uint32_t lableSize{ 18u };
	const UIfont& m_font;	
	sf::Text text;
	sf::RectangleShape shape;
	sf::Color defaultColor = sf::Color::White;
	sf::Color hoverColor{ 220, 220, 220 };

public:
	button(const UIfont& sfonts) : m_font(sfonts), text( m_font.m_fontFamily[UIfont::to_index(Font::Roboto)], "", lableSize) {
		shape.setPosition(sf::Vector2f({ 0.0f, 0.0f }));
		shape.setFillColor(defaultColor);
		shape.setSize(sf::Vector2f{ 300.0f, 60.0f });
		text.setPosition({ shape.getGlobalBounds().size.x / 2, shape.getGlobalBounds().size.y / 2 });
		text.setFillColor(sf::Color::Black);
		text.setStyle(sf::Text::Regular);
		centerText();
	}

	void centerText() {
		sf::FloatRect textRect = text.getLocalBounds();

		// Center Bounds Origin
		text.setOrigin({
			textRect.position.x + textRect.size.x / 2,
			textRect.position.y + textRect.size.y / 2,
			});

		// Center Text
		sf::FloatRect bounds = shape.getGlobalBounds();
		text.setPosition({
			bounds.position.x + bounds.size.x / 2,
			bounds.position.y + bounds.size.y / 2 });
	}

	bool isHover (sf::RenderWindow& window) {
		sf::Vector2i pixPOS = sf::Mouse::getPosition(window);
		sf::Vector2f mousePOS = window.mapPixelToCoords(pixPOS);
		bool hovered = shape.getGlobalBounds().contains(mousePOS);

		return hovered;
	}

	void update(sf::RenderWindow& window) {
		shape.setFillColor((isHover(window) ? UIColors::ButtonHover : defaultColor));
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
	
	void setRightOrigin() {
		sf::FloatRect bounds = shape.getLocalBounds();
		shape.setOrigin(sf::Vector2f({
			bounds.size.x + bounds.position.x, bounds.position.y
			}));

		centerText();
	}

	void setText(const std::string& label, std::uint32_t size, sf::Color color = sf::Color::Black) {
		text.setString(label);
		text.setCharacterSize(size);
		text.setFillColor(color);
		centerText();
	}

	void setFont(sf::Font fontFamily) {
		text.setFont(fontFamily);
	}

	void setCharacterSize(unsigned int size) {
		text.setCharacterSize(size);
		centerText();
	}

	sf::FloatRect getGlobalBounds() {
		return shape.getGlobalBounds();
	}

	bool isClicked(const sf::Event& event, sf::RenderWindow& window) const {
		if (auto* mouseBTN = event.getIf<sf::Event::MouseButtonReleased>()) {
			if (mouseBTN->button == sf::Mouse::Button::Left) {
				sf::Vector2i pixPOS = sf::Mouse::getPosition(window);
				sf::Vector2f mosPOS = window.mapPixelToCoords(pixPOS);

				return shape.getGlobalBounds().contains(mosPOS);
			}
		}

		return false;
	}
};