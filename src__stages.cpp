// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "robot.h"
#include "enemy.h"
#include "stages.h"

#include <memory>
#include <utility>



namespace abyss {

    //这个经常用哈
static void Create( ArmyManager& army , std::shared_ptr<Unit> unit)
{
    unit -> Announce();
    army.Add( std::move(unit) );
} 


void CreateHeroes(ArmyManager& army)
{
    Create ( army , std::make_shared<Warrior>() );
    Create ( army , std::make_shared<Shield>()  );
    Create ( army , std::make_shared<Cleric>()  );
}

void CreateStage1(ArmyManager& army)
{
    Create ( army, std::make_shared<Goblin>("gob1") );
    Create ( army, std::make_shared<Goblin>("gob2") );

    Create ( army, std::make_shared<Archer>("a1")   );
    Create ( army, std::make_shared<Archer>("a2")   );
    Create ( army, std::make_shared<Archer>("a3")   );
}

void CreateStage2(ArmyManager& army)
{
    Create ( army, std::make_shared<Mage>("mage")     );

    Create ( army, std::make_shared<BoneGuard>("sg1") );

    Create ( army, std::make_shared<BoneGuard>("sg2") );
}

void CreateStage3(ArmyManager& army)
{
    Create ( army, std::make_shared<Cleric>()         );
    Create ( army, std::make_shared<Warrior>()        );
    Create ( army, std::make_shared<Shield>()         );
    Create ( army, std::make_shared<Dragen>("dragen") );
}


// 在这里定义三关的配置



}  // namespace abyss
