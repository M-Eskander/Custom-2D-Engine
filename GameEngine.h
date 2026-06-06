#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;
using namespace Style;
using namespace std;
using namespace sf::Keyboard;
class GameEngine
{
    public:
        inline static std::vector<GameEngine*> all;
        GameEngine() {all.push_back(this);}
        virtual ~GameEngine() {all.erase(std::remove(all.begin(), all.end(), this), all.end());}
        virtual void Awake() = 0;
        virtual void Start() = 0; 
        virtual void update(float deltaTime) = 0;
        virtual void render(RenderWindow& window) = 0; 
        bool getKey(Key key)
        {
            return isKeyPressed(key);
        }

};