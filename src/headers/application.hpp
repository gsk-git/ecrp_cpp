/*===============================================================================

Application Manager 

Handles all dependency managers like state, resourcs, music etc.
This manager acts as supervisor for other sub-processing managers.

===============================================================================*/

#pragma once
#include <SFML/Graphics.hpp>
#include <stateManager.hpp>
#include <loggerHandle.hpp>

// Creating application manager class
class application {

protected:

    // Initializing window object
    sf::RenderWindow m_window;
    
    // Initializing clock object
    sf::Clock m_clock;
    
    // Initializing stateManager
    stateManager m_statemanager;
    
    // Initializing command args array
    std::vector<std::string> m_args;
    
    // Initializing music object
    sf::Music music;
    
    // Handling IO events
    void processEvents() {
        while (const std::optional<sf::Event> event = m_window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                m_window.close();
                return;
            }

            m_statemanager.handleEvent(*event);
        }
    };

public:
    
    // Class initialization
    application(std::vector<std::string> argList) :
        m_window(sf::VideoMode({1980, 1080}), "ESRO™ v0.1.0", sf::Style::Default),
        m_statemanager(m_window),
        m_args(argList)
    {
        LOG("Application Manager created");
    };
    
    // Member function run() declaration
    void run() {
        
        // Checking .mp3 file will be loaded if present
        if (!music.openFromFile("res/tracks/track1.mp3")) std::cerr << "Failed to load music!\n";
        
        // Setting music volume
        music.setVolume(40.f);
        
        // Setting music loop
        music.setLooping(true);
        
        // Playing music
        music.play();
        
        // Starting game loop
        while (m_window.isOpen())
        {
            // Processing input events
            processEvents();

            // Checking if window object has not been closed from any input events
            if (!m_window.isOpen()) break;

            // Starting dt clock
            float dt = m_clock.restart().asSeconds();

            // Updating state manager
            m_statemanager.update(dt);

            // Checking state manager's processing queue
            if (m_statemanager.processPendingRequest()) { 
                m_window.close();
                // Window close breaking game loop
                break;
            }

            // Rendering windows if window object is open
            if (m_window.isOpen()) {
                m_window.clear(sf::Color(13, 20, 38, 255));
                m_statemanager.render(m_window);
                m_window.display();
            }
        }
        // Exited game loop and closing window
        music.stop();
        m_window.close();
    };
};