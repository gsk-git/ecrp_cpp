#pragma once
#include <iostream>
#include <filesystem>
#include <SFML/Graphics.hpp>
#include <stdexcept>

enum class Font : std::uint8_t {
	Roboto = 0,
	PhilosoperBold,
	PhilosoperBoldtalic,
	PhilosoperItalic,
	PhilosoperRegular,
	PTSansBold,
	PTSansBoldItalic,
	PTSansItalic,
	PTSansRegular,
	PixelGame,
	Count
};


namespace UIColors
{
	// Background
	inline const sf::Color PrimaryBG{ 13, 20, 38 };

	// Buttons
	inline const sf::Color ButtonNormal{ 36, 54, 83 };
	inline const sf::Color ButtonHover{ 52, 82, 123 };
	inline const sf::Color ButtonPressed{ 23, 38, 61 };
	inline const sf::Color ButtonDisabled{ 24, 32, 51 };

	// Accents
	inline const sf::Color Cyan{ 85, 194, 217 };
	inline const sf::Color Gold{ 217, 182, 111 };
	inline const sf::Color Sage{ 121, 185, 154 };

	// Labels
	inline const sf::Color TextPrimary{ 232, 237, 245 };
	inline const sf::Color TextSecondary{ 165, 177, 197 };
	inline const sf::Color TextMuted{ 113, 128, 150 };
}

class UIfont {

protected:
	static constexpr std::size_t fontCount = static_cast<std::size_t>(Font::Count);
	std::array<std::string_view, fontCount> fontPath = {
	"res/fonts/Roboto.ttf",
	"res/fonts/Philosopher-Bold.ttf",
	"res/fonts/Philosopher-BoldItalic.ttf",
	"res/fonts/Philosopher-Italic.ttf",
	"res/fonts/Philosopher-Regular.ttf",
	"res/fonts/PTSans-Bold.ttf",
	"res/fonts/PTSans-BoldItalic.ttf",
	"res/fonts/PTSans-Italic.ttf",
	"res/fonts/PTSans-Regular.ttf",
	"res/fonts/PixelGame.otf"
	};
	std::string fontDir = "res/fonts";

public:
	std::array<sf::Font, fontCount> m_fontFamily;
	static constexpr std::size_t to_index(Font ft) { return static_cast<std::size_t>(ft); }
	UIfont() {
		loadFontFamily();
	}

private:
	void loadFontFamily() {

		// Checking if res/fonts dir does exists
		if (!std::filesystem::exists(fontDir) && std::filesystem::is_directory(fontDir)) {
			throw std::runtime_error("Font Dir Not Found or has been Deleted from 'res/fonts'. ");
			return;
		}

		// Loading all fonts
		for (int i = 0; i < fontCount; i++) {
			std::string path{ fontPath[i] };
			if (!m_fontFamily[i].openFromFile(path)) {
				throw std::runtime_error("No such font family exists");
			}
		}
	}
};