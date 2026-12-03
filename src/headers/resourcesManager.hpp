#pragma once
#include <SFML/Graphics.hpp>
#include <stdexcept>

class UIfont {
	// Various other types of fonts can be defined here
public:
	sf::Font m_RobotoRegular;

	UIfont() {
		loadFontFile();
	}
private:
	void loadFontFile() {
		if (!m_RobotoRegular.openFromFile("res/fonts/Roboto.ttf")) {
			throw std::runtime_error("Roboto font file is missing in source dir 'res/fonts/Roboto.ttf'");
		}
		// Various other font file can be loaded in future
	}
};