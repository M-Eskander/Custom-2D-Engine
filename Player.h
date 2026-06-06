#pragma once
#include <iostream>
#include "GameEngine.h"
#include <map>

using namespace sf;
class Player : public GameEngine
{
    
    std::map<std::string, Texture> textures;
    Sprite* player = nullptr;;
    float animTimer = 0.0f;
    int frame = 0;
    bool jumped = false;
    float speed = 100.f;
    float gravity = 9.8f;
    float timer =0.f;
    void Awake() override
    {
        textures["attack1"] = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Attack_1.png");
        textures["attack2"] = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Attack_2.png");
        textures["attack3"] = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Attack_3.png");
        textures["dead"]   = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Dead.png");
        textures["idle"]    = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Idle.png");
        textures["run"]     = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Run.png");
        textures["hurt"]    = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Hurt.png");
        textures["jump"]    = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Jump.png");
        textures["shield"]  = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Shield.png");
        textures["walk"]    = Texture("/mnt/Storage/Trying-to-make-smth/Assets/Fighter/Walk.png");
    }
    void Start() override
    {
        player = new Sprite(textures["idle"]);
        player-> setPosition({100.f, 200.f});
        player-> setTextureRect(IntRect({0, 0}, {128, 128}));
        player-> setOrigin({64.f, 64.f});
    }
    void update(float deltaTime) override
    {
        float dir = getKey(Key::Left)? -1 : 1;
        if (getKey(Key::Space) && !jumped && timer > 0.5f)
        {
            if (player->getPosition().y < 130.f)
                jumped = true;
            player-> move(Vector2f(dir * 2 * deltaTime, -0.15F));
            gravity = 9.8;
        }
        if (jumped)
        {
            gravity ++;
            player-> move(Vector2f(dir * 2 * deltaTime, gravity * deltaTime * 0.25F));
            timer = 0.f;
        }
        if (player->getPosition().y >= 200.f)
        {
            jumped = false;
            timer += deltaTime;
        }
        if (player->getPosition().y < 200.f && !getKey(Key::Space))
            jumped = true;
        bool isGrounded = player->getPosition().y >= 200.f;
        
        if (!getKey(Key::Left) && !getKey(Key::Right))
        {
            if (isGrounded)
                playSprite(deltaTime, textures["idle"], 6, 0.1f);
            else
                playSprite(deltaTime, textures["jump"], 10, 0.1f);
            speed = 0;
        }
        else
        {
            player->setScale({dir * 1.f, 1.f});
            speed = getKey(Key::LShift) ? 200.f : 100.f;
            if (isGrounded)
                playSprite(deltaTime, textures[getKey(Key::LShift) ? "run" : "walk"], 8, 0.1f);
            else
                playSprite(deltaTime, textures["jump"], 10, 0.1f);
            player-> move(Vector2f(dir * deltaTime * speed, 0));
        }
        
    }
    void render(RenderWindow& window) override
    {
        if (player) window.draw(*player);
    }
    void playSprite(float deltaTime, Texture& texture, int posesNum, float animSpeed)
    {
        if (!player) return;
        animTimer += deltaTime;
        if (animTimer >= animSpeed)
        {
            player-> setTexture(texture);
            animTimer -= animSpeed;
            frame = (frame + 1) % posesNum;
            player-> setTextureRect(IntRect({128 * frame, 0}, {128, 128}));
        }
    }
};


