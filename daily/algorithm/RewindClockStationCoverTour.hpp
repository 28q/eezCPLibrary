#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewindClockStationCoverTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RewindClockStationCoverTour.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct RewindClockStationCoverTour {
    struct Result{int maximum;std::vector<std::pair<int,int>> visits;};
    static Result solve(std::span<const int> p){
        using namespace transport_detail;Tree t(p);int d=0;for(int u:t.order)d=std::max(d,size(t.child[u].size())+(p[u]>=0));
        Result r{d,{}};struct Action{int v,time;bool expand;};std::vector<Action> st{{t.root,0,true}};
        while(!st.empty()){auto[u,time,expand]=st.back();st.pop_back();r.visits.emplace_back(u,time);if(!expand)continue;
            const auto &c=t.child[u];int k=size(c.size()),pre=std::min(k,d-time);std::vector<Action> next;
            auto visit=[&](int v){++time;next.push_back({v,time,true});next.push_back({u,time,false});};
            int entry=time;for(int j=0;j<pre;++j)visit(c[j]);if(u!=t.root){
                time=entry-1-(k-pre);next.push_back({u,time,false});}
            for(int j=pre;j<k;++j)visit(c[j]);
            st.insert(st.end(),next.rbegin(),next.rend());
        }
        return r;
    }
};
} // namespace eez::daily
