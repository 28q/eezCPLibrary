#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallestJoinedRoadNumber.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallestJoinedRoadNumber.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <queue>
#include <string>
#include <utility>

namespace eez::daily {
struct SmallestJoinedRoadNumber {
    struct Value{int digits=-1;std::uint32_t residue=0;};
    static std::vector<Value> solve(int n,std::span<const std::pair<int,int>> roads,int s,std::uint32_t mod){
        using namespace transport_detail;check(0<=s&&s<n&&mod);int m=size(roads.size());
        std::vector<std::vector<std::pair<int,int>>>g(n);
        for(int i=0;i<m;++i){auto [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);
            auto digits=std::to_string(i+1);auto link=[&](int u,int v){
                for(std::size_t j=0;j<digits.size();++j){int x=v;if(j+1<digits.size()){
                        check(g.size()<static_cast<std::size_t>(std::numeric_limits<int>::max()));x=size(g.size());g.emplace_back();}
                    g[u].emplace_back(x,digits[j]-'0');u=x;}
            };link(a,b);link(b,a);
        }
        std::vector<Value> val(g.size());val[s]={0,0};std::queue<std::vector<int>> q;q.push({s});
        while(!q.empty()){
            auto group=std::move(q.front());q.pop();Value old=val[group.front()];std::array<std::vector<int>,10> bucket;
            for(int u:group)for(auto [v,d]:g[u])if(val[v].digits<0)bucket[d].push_back(v);
            for(int d=0;d<10;++d){std::vector<int> fresh;
                for(int v:bucket[d])if(val[v].digits<0){
                    val[v]={old.digits+1,static_cast<std::uint32_t>((U(old.residue)*10+d)%mod)};fresh.push_back(v);}
                if(!fresh.empty())q.push(std::move(fresh));
            }
        }
        val.resize(n);return val;
    }
};
} // namespace eez::daily
