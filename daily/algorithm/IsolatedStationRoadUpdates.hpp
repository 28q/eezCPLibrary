#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedStationRoadUpdates.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedStationRoadUpdates.hpp.html
#include "detail/TransportTree.hpp"
#include <set>

namespace eez::daily {
class IsolatedStationRoadUpdates{
    std::vector<std::set<int>> adj_;int count_;
    void check_station(int v)const{transport_detail::check(v>=0 && std::size_t(v)<adj_.size());}
public:
    explicit IsolatedStationRoadUpdates(int n):count_(n){transport_detail::check(n>=0);adj_.resize(n);}
    int isolated()const{return count_;}
    int add(int a,int b){check_station(a);check_station(b);transport_detail::check(a!=b);if(adj_[a].contains(b))return count_;
        count_-=int(adj_[a].empty())+int(adj_[b].empty());adj_[a].insert(b);adj_[b].insert(a);return count_;}
    int isolate(int a){check_station(a);if(!adj_[a].empty())++count_;
        for(int v:adj_[a]){adj_[v].erase(a);if(adj_[v].empty())++count_;}adj_[a].clear();return count_;}
};
} // namespace eez::daily
