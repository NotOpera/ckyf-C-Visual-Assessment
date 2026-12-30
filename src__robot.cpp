#include "robot.h"

namespace abyss {


class Hero : public Unit {
    
    protected: int amor_;

    public:

    Hero(std::string id , std::string name, int hp, int attack,
         int amor_):
         Unit(id, name, hp, attack), amor_(amor_) {}

        bool IsHero() const override
        {
            return true;
        }

        int TakeDamage(int damage) override
        {

            return Unit::TakeDamage(std::max(0, damage - amor_));

        }


};


//Warrior

class Warrior : public Hero
{
    public: Warrior() : Hero("warrior", "卡尔文", 150, 24, 2) {}
};

//Shield

class Shield : public Hero
{
    public: Shield() : Hero("shield", "布莱恩", 180, 11, 4) {}
};

//Cleric

class Cleric : public Hero
{
    public: 
    Cleric() : Hero("cleric", "艾琳", 130, 4, 0) {}

    void OnTurn(BattleContext& ctx) override;
};


}  // namespace abyss
