#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestCompatibleUpstreamStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestCompatibleUpstreamStations.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct NearestCompatibleUpstreamStations {
    static std::vector<int> find(const std::vector<int>& p,const std::vector<int>& type,const std::vector<std::vector<int>>& allowed) {
        using namespace transport_detail;Tree t(p);int c=size(allowed.size());check(type.size()==p.size());
        for(const auto& row:allowed){check(size(row.size())==c);bits(row);}for(int x:type)check(0<=x&&x<c);
        std::vector<int> active(c,-1),result(t.n,-1),old(t.n);
        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto [v,exit]=stack.back();stack.pop_back();int k=type[v];
            if(exit){active[k]=old[v];continue;}int best=-1;
            for(int j=0;j<c;++j)if(allowed[k][j]&&active[j]>=0&&(best<0||t.depth[active[j]]>t.depth[best]))best=active[j];
            result[v]=best;old[v]=active[k];active[k]=v;stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}
        return result;
    }
};
} // namespace eez::daily
