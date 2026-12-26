#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestartDieRoad.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RestartDieRoad.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <cmath>
#include <array>

namespace eez::daily {
inline std::optional<long double> restart_die_road(std::span<const int> trap,int faces){
    using namespace transport_detail;int n=size(trap.size());check(faces>0);bits(trap);
    if(!n)return 0.L;
    check(trap[0]==0);int run=0;for(int x:trap){run=x?run+1:0;if(run>=faces)return {};}
    using P=std::array<long double,2>;struct Node{P x,sum;};std::vector<Node> in,out;
    auto total=[](const auto& stack){return stack.empty()?P{}:stack.back().sum;};
    auto push=[&](auto& stack,P x){P y=total(stack);stack.push_back({x,{x[0]+y[0],x[1]+y[1]}});};
    auto pop=[&](){if(out.empty())while(!in.empty()){P x=in.back().x;in.pop_back();push(out,x);}out.pop_back();};
    P cur{};for(int i=n-1;i>=0;--i){int avail=std::min(faces,n-1-i);P a=total(in),b=total(out);
        cur=trap[i]?P{}:P{1+(a[0]+b[0])/faces,(a[1]+b[1]+(faces-avail))/faces};
        if(avail==faces)pop();
        push(in,cur);}
    long double answer=cur[0]/cur[1];if(!std::isfinite(answer))throw std::overflow_error("finite expected length outside numeric range");
    return answer;
}
} // namespace eez::daily
