#include "army_manager.h"
#include <algorithm>

namespace abyss {

void ArmyManager::Add(std::shared_ptr<Unit> member) {members.push_back(std::move(member));}

Unit* ArmyManager::Find(const std::string& name) const
{
    auto target = std::find_if
    (
        members.begin() , members.end() ,
        [ &name ] ( const std::shared_ptr<Unit> &member )
        {
            return member && ( member->Id() == name ) ;
        }
    );

    if( target != members.end() ) return target->get();

    return nullptr;
}

    std::vector<Unit*> ArmyManager::AliveOf(bool ishero) const
    {
        
        std::vector<Unit*> livers;

        for(const auto& member : members) 
        {
            if( member && member->Alive() && member->IsHero() == ishero ) livers.push_back( member.get() );
        }

        return livers;

    }

    void ArmyManager::RemoveDead()
    {
        auto kill_list = std::remove_if
        (
            members.begin() , members.end() ,
            [](const std::shared_ptr<Unit> &ashen_one)
            {
                return  !ashen_one|| !( ashen_one-> Alive() ) ;
            }
        );

        members.erase( kill_list , members.end() );
    }

    bool ArmyManager::HasAlive(bool ishero) const
    {
        for ( const auto& isalive : members )
        if( isalive && isalive->Alive() && ishero == isalive->IsHero() ) return true;
        return false;
    };

    void ArmyManager::Clear()
    {
        members.clear();
    }


}  // namespace abyss
