#include "battle.h"
#include "robot.h"
#include "enemy"

#include <memory>
#include <utility>

namespace abyss {

//这个经常用哈
static void Create( ArmyManger& army , std::shared_ptr<Unit> unit)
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


// 在这里实现三关的主循环

}  // namespace abyss
