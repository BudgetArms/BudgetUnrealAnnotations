#include "Player.hpp"

#include <format>


Game::Actor::Actor(const std::string& name) :
    Name{ name }
{
}

void Game::Actor::KillPlayer()
{
    if(!bIsDead)
    {
        bIsDead = true;
    }
}

bool Game::Actor::IsDead() const
{
    return bIsDead;
}

Game::Player::Player() :
    Actor("PlayerActor")
{
}
