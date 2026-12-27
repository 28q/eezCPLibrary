#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostIncreasingTourStops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MostIncreasingTourStops.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
inline std::vector<int> most_increasing_tour_stops(const std::vector<int>& p,const std::vector<std::int64_t>& value){
    using namespace transport_detail;Tree t(p);check(value.size()==p.size());int best=0,source=0,last=0;std::vector<std::vector<int>> g(t.n);
    for(int v=0;v<t.n;++v)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}
    for(int s=0;s<t.n;++s){std::vector<std::int64_t> tails;using Frame=std::tuple<int,int,bool,int,std::int64_t>;std::vector<Frame> st{{s,-1,false,0,0}};
        while(!st.empty()){auto[v,par,exit,i,old]=st.back();st.pop_back();if(exit){if(i<0)tails.pop_back();else tails[i]=old;continue;}
            auto it=std::lower_bound(tails.begin(),tails.end(),value[v]);if(it==tails.end()){tails.push_back(value[v]);st.emplace_back(v,par,true,-1,0);}
            else{st.emplace_back(v,par,true,static_cast<int>(it-tails.begin()),*it);*it=value[v];}
            if(size(tails.size())>best){best=size(tails.size());source=s;last=v;}
            for(int u:g[v])if(u!=par)st.emplace_back(u,v,false,0,0);}}
    std::vector<int> prev(t.n,-1),q{source},path;prev[source]=source;for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}
    for(int v=last;;v=prev[v]){path.push_back(v);if(v==source)break;}std::reverse(path.begin(),path.end());std::vector<int> tails,from(t.n,-1);
    for(int v:path){auto it=std::lower_bound(tails.begin(),tails.end(),value[v],[&](int u,std::int64_t x){return value[u]<x;});if(it!=tails.begin())from[v]=*(it-1);
        if(it==tails.end())tails.push_back(v);else *it=v;}
    std::vector<int> result;for(int v=tails.back();v>=0;v=from[v])result.push_back(v);std::reverse(result.begin(),result.end());return result;
}
} // namespace eez::daily
