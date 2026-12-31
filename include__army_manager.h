// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类

class ArmyManager
{
    private:

    std::vector< std::shared_ptr<Unit>> members;


    public:

    void Add(std::shared_ptr<Unit> member);
    Unit* Find(const std::string& name) const;
    std::vector<Unit*> AliveOf(bool ishero) const;
    void RemoveDead();
    bool HasAlive(bool ishero) const;
    void Clear();

};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
