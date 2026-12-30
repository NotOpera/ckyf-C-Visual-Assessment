#include "robot.h"

namespace abyss {


class Hero : public Unit {
    
    protected: int amor_;

    public:

    Hero(std::string id , std::string name, int hp, int attack,
         int amor_):
         Unit(id, name, hp, attack), amor_(amor_) {}

        bool isHero() const override;

        int TakeDamage(int damage) override;


};


//Warrior

class Warrior : public Hero
{
    public: Warrior();
};

//Shield

class Shield : public Hero
{
    public: Shield();
};

//Cleric

class Cleric : public Hero
{
    public: 
    Cleric();

    void Onturn(BattleContext& ctx) override;
};


}  // namespace abyss
