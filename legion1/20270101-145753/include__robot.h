// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

class Hero : public Unit {
    
    protected: int amor_;

    public:

    Hero(std::string id , std::string name, int hp, int attack,
         int amor_);

        bool IsHero() const override;
        
         int Hero::Power() const override;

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

    void OnTurn(BattleContext& ctx) override;
};

}  // namespace abyss

#endif  // ROBOT_H_
