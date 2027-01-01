#include "battle.h"
#include "stages.h"
#include "report.h"

namespace abyss {

static void AttakPerformer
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
    ArmyManager& army_;

    public:
    explicit BattleField(ArmyManaher& army) : army_(army){} 
    std::vector<Unit*> AliveOf(bool hero_side) override
    {
        return army_.AliveOf(hero_side);
    }
}

// 在这里实现三关的主循环
void RunAllStages()
{
    ArmyManager army;
    
    StageMark(1 ,"腐化前哨");
    
    CreateHeroes(army);
    
    CreateStage1(army); 

    Unit* warrior = army.Find("warrior");
    Unit* goblin = army.Find("gob1");

    if(goblin && warrior)  
    {
    AttakPerformer( *warrior , *goblin );
    AttakPerformer( *warrior , *goblin );
    AttakPerformer( *warrior , *goblin );
    }
    
}

}  // namespace abyss
