#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritanceAndMemberRelations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InheritanceAndMemberRelations.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
class InheritanceAndMemberRelations {
    std::vector<std::vector<unsigned char>> mask;
    bool query(int a,int b,int bit)const {return (mask.at(a).at(b)&bit)!=0;}
public:
    struct Edge{int from,to;bool member;};
    InheritanceAndMemberRelations(int n,const std::vector<Edge>& e){
        using transport_detail::check;check(n>=0);mask.assign(n,std::vector<unsigned char>(n));std::vector<std::vector<std::pair<int,int>>> g(n);
        for(auto[u,v,h]:e){check(u>=0&&v>=0&&u<n&&v<n);g[u].emplace_back(v,h);}
        for(int s=0;s<n;++s){std::vector<std::pair<int,int>> q{{s,0}};mask[s][s]=1;
            for(std::size_t i=0;i<q.size();++i){auto[u,k]=q[i];for(auto[v,h]:g[u]){int j=k|h,bit=1<<j;
                if(!(mask[s][v]&bit)){mask[s][v]|=static_cast<unsigned char>(bit);q.emplace_back(v,j);}}}}
    }
    bool is_a(int a,int b)const{return query(a,b,1);}
    bool has_a(int a,int b)const{return query(a,b,2);}
};
} // namespace eez::daily
