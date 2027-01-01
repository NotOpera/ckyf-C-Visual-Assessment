#include "enemy.h"
#include <cmath>
#include <utility>
namespace abyss {



    Enemy::Enemy(std::string id , std::string name, int hp, int attack,
         double resist_): Unit(id, name, hp, attack), 
         resist_(resist_) {}

        bool Enemy::IsHero() const
        {
            return false;
        }

    int Enemy::Power() const 
    {
        return Unit::Power();
    }

    int Enemy::TakeDamage(int damage)
        {
            int hurt = static_cast<int> ( std::floor ( damage * (1.0-resist_) ) );

            return Unit::TakeDamage(hurt);
        }
    
    Goblin::Goblin(std::string id) : Enemy(std::move(id) ,"哥布林" , 55 , 16 , 0.0 ){}

    Archer::Archer(std::string id) : Enemy(std::move(id) ,"骷髅弓箭手" , 40 , 12 , 0.0 ){}

    BoneGuard::BoneGuard(std::string id) : Enemy(std::move(id) ,"骸骨卫士" , 75 , 18 , 0.3 ){}

    Skeleton::Skeleton(std::string id) : Enemy(std::move(id) ,"召唤骷髅" , 35 , 11 , 0.0 ){}

    Mage::Mage(std::string id) : Enemy(std::move(id) ,"深渊法师" , 130 , 15 , 0.0 ){}

        void Mage::OnTurn(BattleContext& ctx) 
    {
        auto alives = ctx.AliveOf(true);

        auto it = std::min_element
        (
            alives.begin() , alives.end() ,
            [](const Unit* const a,const Unit* const b)
            {
                return 
                  (  a->Hp() )
                               <
                  (  b->Hp() );
            }

        );

        if (it != alives.end())
        {
            Unit *healen_one = *it;
            if(healen_one->Hp() < healen_one->MaxHp())
            {
                healen_one->Heal(14);
            }
        }
    }

}  // namespace abyss
