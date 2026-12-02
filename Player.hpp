#pragma once

#include <string>


namespace Game
{
    class Actor
    {
    public:
        explicit Actor(const std::string& name);


        void KillPlayer();


        [[nodiscard]] bool IsDead() const;

    protected:
        std::string Name{ "Actor" };

        int bIsDead{};
    };


    class Player final : public Actor
    {
    public:
        explicit Player();

        void KillPlayer();

        [[nodiscard]] bool IsDied() const;

    private:
        int bCanJump{};
    };
}
