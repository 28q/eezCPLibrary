#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportPreorder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html
#include "TransportTree.hpp"
#include <utility>
namespace eez::daily::transport_detail {
struct Preorder{
    std::vector<int> first,past,at;
    explicit Preorder(const Tree& t):first(t.n),past(t.n){
        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();
            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);
            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}
    }
    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}
};
}
