/*===============================================================================

Main Menu State

===============================================================================*/

#pragma once
#include <IState.hpp>
#include <uiElements.hpp>

UIfont font;
button primaryButton(font);
button secondaryButton(font);


class mainMenu : public IState {

public:
	mainMenu(sf::RenderWindow& windowHandle) : IState(windowHandle) {};
	// Member functions
	void init() override {
		
		primaryButton.setText("Start game", 24u, UIColors::TextPrimary);
		primaryButton.setFillColor(UIColors::ButtonNormal);
		primaryButton.setRightOrigin();
		primaryButton.setPosition(sf::Vector2f(
			static_cast<float>(m_windowHandle.getSize().x) * 0.5f - ((m_windowHandle.getSize().x) * 0.03f),
			static_cast<float>(m_windowHandle.getSize().y) * 0.9f));

		secondaryButton.setText("Exit game", 24u, UIColors::TextPrimary);
		secondaryButton.setFillColor(UIColors::ButtonDisabled);
		secondaryButton.setPosition(sf::Vector2f(
			static_cast<float>(m_windowHandle.getSize().x) * 0.5f + ((m_windowHandle.getSize().x) * 0.03f),
			static_cast<float>(m_windowHandle.getSize().y) * 0.9f));
	};
	
	void handleEvent(const sf::Event& event) override {

		if (secondaryButton.isClicked(event, m_windowHandle)) {
			requestExitDesktop();
		}

		if (primaryButton.isClicked(event, m_windowHandle)) {
			requestReplace(stateType::StartGame);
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
	
	void onEnter() override {}
	
	void onExit() override {}
	
	bool updateBelow() override { return 0; };
	
	bool renderBelow() override { return 0; };
	
	stateType getStateType() const override
	{
		return stateType::MainMenu;
	}
};