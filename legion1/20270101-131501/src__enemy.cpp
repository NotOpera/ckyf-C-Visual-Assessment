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

    int Enemy::Power() const override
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

}  // namespace abyss
