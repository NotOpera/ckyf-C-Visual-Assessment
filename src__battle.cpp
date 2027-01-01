#include "battle.h"
#include "stages.h"
#include "enemy.h"
#include "report.h"
#include <unordered_map>
#include <algorithm>

namespace abyss {

void Cleanse(const std::string& id)
{
    petrify_man.erase(id);
}

static void AttackPerformer
(const Unit& good_hunter , Unit& beast)
{
    if ( !good_hunter.Alive() || !beast.Alive() ) return ;

    int damage = good_hunter.Power();
    int true_damage = beast.TakeDamage(damage);

    Attack ( good_hunter.Id() , beast.Id() , true_damage );

    if( !beast.Alive() ) Die( beast.Id() );

} 

class BattleField : public BattleContext
{
    private:
    bool blessing = false;
    ArmyManager& army_;
    std::unordered_map< std::string , int > petrify_man;


    public:

    void Bless()
    {
        blessing = true;
    }

    bool IsBlessed() const
    {
        return blessing;
    }

    void BlessHeal()
    {
        if ( !blessing ) return ;

        auto heroes = army_.AliveOf(true);

        for(auto& member : heroes)
        {
            member->Heal(12);
        }
    }

    explicit BattleField(ArmyManager& army) : army_(army){} 

    std::vector<Unit*> AliveOf(bool hero_side) override
    {
        return army_.AliveOf(hero_side);
    }

    void SpawnEnemyUnit( std::shared_ptr<Unit> unit) override
    {
        if(!unit) return ;

        unit->Announce();

        army_.Add(std::move(unit));
    }

    void SpawnEnemy(const std::string& id , const std::string& name ,int hp,int atk) override
    {
        auto enemy = std::make_shared<Enemy>( id , name , hp , atk , 0.0 );
        SpawnEnemyUnit(std::move(enemy));
    }
    
    void Petrify(const std::string& Unit_id , int turns) override
    {
        petrify_man[Unit_id]= turns ;
    }

    bool IsPetrified(const std::string& id) const
    {
        auto target = petrify_man.find( id );

        return (target != petrify_man.end() ) && target->second > 0;
    }
    
    void Petrify_Timer()
    {
        for ( auto &[ id , turns ] : petrify_man)
        {
            if(turns > 0) turns--;
        }
    }
};

//Hero出击
void HeroTurn( ArmyManager& ashens , BattleField& shrine , bool bless_quality)
{
        auto ash_alive = ashens.AliveOf(true);
        

        for(Unit* hero : ash_alive )
        {
            if( !hero->Alive() || shrine.IsPetrified( hero->Id() ) ) continue;

            
            if (hero -> Id() == "cleric" )
            {
                //解除石化逻辑
                auto target = std::find_if
                (
                    ash_alive.begin() , ash_alive.end() , 
                    [&shrine] (const Unit* unit)
                    {
                        retrun shrine.IsPetrifield(unit->Id());
                    }
                );
                if( target != ash_alive.end() )
                {
                    shrine.Cleanse( (*target)->Id() );
                    continue;
                }

                

                //治疗逻辑
                hero->OnTurn(shrine);
                continue;
                
            }
            auto hollow_alive = ashens.AliveOf(false);

            if(hollow_alive.empty()) break;

            AttackPerformer(*hero , *hollow_alive.front() );

            Unit* target = hollow_alive.front();

            if(auto dragon = dynamic_cast<Dragen*>(target))
            {
                dragen->SummonSoul(shrine);

                if(bless_quality && dragen->HasSummoned() && !shrine.IsBlessed()) shrine.Bless();
            }
        }
}


//Enemy出击
void EnemyTurn( ArmyManager& beast ,BattleField& yharanm)
{
     auto beast_alive = beast.AliveOf(false);

     for(auto enemy : beast_alive)
     {
        if( !enemy->Alive() ) continue;

        if(auto dragen = dynamic_cast<Dragen* >(enemy))
        {
            if(dragen->HasSummoned()) continue;
        }

        auto target = beast.Find("shield");

        if(target && target->Alive())
        {
            AttackPerformer( *enemy , *target);
            continue;
        }
        auto hunter = beast.AliveOf(true);

        if(hunter.empty()) break;

        AttackPerformer (*enemy , *hunter.front() );
     }
}


//负责循环(true为Hero,false为Enemy)
static bool RunBattle(ArmyManager& army , bool bless_quality = false )
{
    BattleField shrine(army);

    while(army.HasAlive(true) && army.HasAlive(false))
    {
        shrine.BlessHeal();                                                         //祝福回血

        for(Unit* enemy : army.AliveOf(false))
        {
            if(auto dragen = dynamic_cast<Dragen*>(enemy)) dragen->StartRound(shrine);
        }                                                                           //判断是否可以变

        HeroTurn( army , shrine ,bless_quality );                                                  //英雄行动亘古不变

        if(army.HasAlive(false)) EnemyTurn( army , shrine );                        //敌人回合亘古不变

        if (army.HasAlive(true))
        {
            for(Unit* enemy : army.AliveOf(false))
            {
                if(dynamic_cast<DarkSoul*>(enemy)  && shrine.IsBlessed()) continue; //用于跳过腐蚀
                enemy->OnTurn(shrine);                                              //腐蚀在这里
            }

        }

        shrine.Petrify_Timer();                                                     //石化倒计时

        army.RemoveDead();                                                          //抛尸

    }


    return army.HasAlive(true);
}

// 在这里实现三关的主循环
void RunAllStages()
{
    ArmyManager army;

    

    //stage1
    StageMark(1 ,"腐化前哨");
    
    CreateHeroes(army);
    
    CreateStage1(army); 

    if(!RunBattle(army,false))
    {
        std::cout<<"LOSE\n";
        return;
    }

    army.Clear();

    //stage2
    StageMark(2 , "深渊召唤" );

    CreateHeroes(army);

    CreateStage2(army);

    if(!RunBattle(army,false))
    {
        std::cout<<"LOSE\n";
        return;
    }

    army.Clear();

    CreateHeroes(army);

    if(!RunBattle(army,false))
    {
        std::cout<<"LOSE\n";
        return;
    }

    //stage3
    StageMark(3,"深渊巨龙");

    CreateStage3(army);

    if(!RunBattle(army,true))
    {
        std::cout<<"LOSE\n";
        return;
    }

    std::cout<<"WIN\n";
    return;
}

}  // namespace abyss
