#include "enemy.h"
#include <cmath>

namespace abyss {



    Enemy::Enemy(std::string id , std::string name, int hp, int attack,
         double resist_): Unit(id, name, hp, attack), 
         resist_(resist_) {}

        bool Enemy::IsHero() const
        {
            return false;
        }

        int Enemy::TakeDamage(int damage)
        {
            int hurt = static_cast<int> ( std::round ( damage * (1.0-resist_) ) );

            return Unit::TakeDamage(hurt);
        }



}  // namespace abyss
