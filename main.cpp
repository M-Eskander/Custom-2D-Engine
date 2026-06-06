#include <iostream>

#include <SFML/Network.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include <SFML/Window.hpp>

#include "GameEngine.h"
#include "Player.h"

using namespace sf;
using namespace Style;
using namespace std;

int main()
{
    Player player;
    for (auto* e : GameEngine::all) e->Awake();
    
    RenderWindow window(VideoMode({640u, 480u}), "My First Game", Titlebar | Close | Resize );
    View camera(FloatRect({0.f, 0.f}, {640.f, 480.f}));
    window.setView(camera);
    
    for (auto* e : GameEngine::all) e->Start();

    Clock clock;
    while (window.isOpen()) 
    {
        float deltaTime = clock.restart().asSeconds();
        while (const optional<Event> event = window.pollEvent()) 
        {
            if (event->is<Event::Closed>())
                window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key -> code == Keyboard::Key::Escape)
                    window.close();
            }
            if (const auto* resized = event->getIf<Event::Resized>())
            {
                camera.setSize({(float)resized-> size.x, (float)resized-> size.y});
                camera.setViewport(sf::FloatRect({0.f, 0.f}, {1.f, 1.f}));
                window.setView(camera);
            }
        }
        for (auto* e : GameEngine::all) e->update(deltaTime);
        window.clear(Color::Black);
        for (auto* e : GameEngine::all) e->render(window);
        window.display();
    }
    
    return 0;
}