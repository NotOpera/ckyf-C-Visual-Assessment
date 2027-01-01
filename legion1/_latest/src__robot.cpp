#include "robot.h"

namespace abyss {


//Hero
    Hero::Hero(std::string id , std::string name, int hp, int attack,
         int amor_):
         Unit(id, name, hp, attack), amor_(amor_) {}

       bool Hero::IsHero() const 
        {
            return true;
        }

        int Hero::Power() const
        {
            return Unit::Power();
        }

       int Hero::TakeDamage(int damage) 
        {

            return Unit::TakeDamage(std::max(0, damage - amor_));

        }





//Warrior


    Warrior::Warrior() : Hero("warrior", "卡尔文", 150, 24, 2) {}


//Shield


    Shield::Shield() : Hero("shield", "布莱恩", 180, 11, 4) {}


//Cleric

    Cleric::Cleric() : Hero("cleric", "艾琳", 130, 4, 0) {}

    void Cleric::OnTurn(BattleContext& ctx) 
    {
        auto alives = ctx.AliveOf(true);

        auto it = std::max_element
        (
            alives.begin() , alives.end() ,
            [](const Unit* const a,const Unit* const b)
            {
                return 
                  ( a->MaxHp() - a->Hp() )
                               <
                  ( b->MaxHp() - b->Hp() );
            }

        );

        if (it != alives.end())
        {
            Unit *healen_one = *it;
            if(healen_one->Hp() < healen_one->MaxHp())
            {
                healen_one->Heal(15);
            }
        }
    }




}  // namespace abyss
