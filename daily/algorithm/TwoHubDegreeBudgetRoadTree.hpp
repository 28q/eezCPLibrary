#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct TwoHubDegreeBudgetRoadTree {
    static std::optional<std::vector<int>> solve(int n,std::span<const std::pair<int,int>> roads,int s,int t,int ds,int dt){
        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n&&s!=t&&ds>=0&&dt>=0);int m=size(roads.size());
        UnionFind d(n);std::vector<int> ans,sa(n,-1),ta(n,-1),either;int direct=-1;
        for(int i=0;i<m;++i){auto [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);
            if(a!=s&&b!=s&&a!=t&&b!=t&&d.merge(a,b))ans.push_back(i);}
        for(int i=0;i<m;++i){auto [a,b]=roads[i];if(a==b)continue;if(b==s||b==t)std::swap(a,b);
            if((a==s&&b==t)||(a==t&&b==s))direct=i;
            else if(a==s)sa[d.leader(b)]=i;else if(a==t)ta[d.leader(b)]=i;}
        for(int i=0;i<n;++i)if(i!=s&&i!=t&&d.leader(i)==i){
            if(sa[i]<0&&ta[i]<0)return {};
            if(sa[i]>=0&&ta[i]>=0)either.push_back(i);
            else if(sa[i]>=0){--ds;ans.push_back(sa[i]);}else{--dt;ans.push_back(ta[i]);}}
        if(ds<=0||dt<=0)return {};
        --ds;--dt;
        if(either.empty()){if(direct<0)return {};ans.push_back(direct);}
        else{int x=either.back();either.pop_back();ans.push_back(sa[x]);ans.push_back(ta[x]);}
        if(static_cast<long long>(either.size())>static_cast<long long>(ds)+dt)return {};
        for(int x:either){if(ds>0){--ds;ans.push_back(sa[x]);}else ans.push_back(ta[x]);}
        return ans;
    }
};
} // namespace eez::daily
