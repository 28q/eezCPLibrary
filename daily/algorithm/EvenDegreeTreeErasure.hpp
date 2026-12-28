#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenDegreeTreeErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenDegreeTreeErasure.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct EvenDegreeTreeErasure {
    static std::optional<std::vector<int>> order(const std::vector<int>&p){
        transport_detail::Tree t(p);if(t.n%2==0)return std::nullopt;
        std::vector<bool>gone(t.n);std::vector<int>out,stack;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
            int deg=(p[v]>=0);for(int w:t.child[v])deg+=!gone[w];
            if(deg%2==0){stack.push_back(v);while(!stack.empty()){int u=stack.back();stack.pop_back();gone[u]=true;out.push_back(u);
                for(int w:t.child[u])if(!gone[w])stack.push_back(w);}}
        }
        return out;
    }
};
} // namespace eez::daily
