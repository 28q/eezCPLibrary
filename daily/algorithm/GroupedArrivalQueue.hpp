#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedArrivalQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedArrivalQueue.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>

namespace eez::daily {
class GroupedArrivalQueue {
    std::vector<std::deque<int>> members;
    std::deque<int> teams;
public:
    explicit GroupedArrivalQueue(int n){transport_detail::check(n>=0);members.resize(n);}
    void enter(int team,int person){
        transport_detail::check(team>=0&&static_cast<std::size_t>(team)<members.size());
        if(members[team].empty())teams.push_back(team);
        members[team].push_back(person);
    }
    std::optional<int> leave(){
        if(teams.empty())return {};
        int t=teams.front(),p=members[t].front();members[t].pop_front();
        if(members[t].empty())teams.pop_front();
        return p;
    }
};
} // namespace eez::daily
