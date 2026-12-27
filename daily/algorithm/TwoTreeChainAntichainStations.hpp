#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTreeChainAntichainStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTreeChainAntichainStations.hpp.html
#include "detail/TransportPreorder.hpp"
#include <set>
#include <tuple>

namespace eez::daily {
inline std::vector<int> two_tree_chain_antichain_stations(const std::vector<int>& chain,const std::vector<int>& apart){
    using namespace transport_detail;check(chain.size()==apart.size());Tree a(chain),b(apart);Preorder e(b);std::set<int> minimal;int best=0,tip=a.root;
    using F=std::tuple<int,bool,bool,int>;std::vector<F> st{{a.root,false,false,-1}};
    while(!st.empty()){auto[v,exit,inserted,replaced]=st.back();st.pop_back();
        if(exit){if(inserted)minimal.erase(e.first[v]);if(replaced>=0)minimal.insert(replaced);continue;}
        auto it=minimal.lower_bound(e.first[v]);if(it==minimal.end() || *it>=e.past[v]){
            if(it!=minimal.begin()){int z=*std::prev(it);if(e.contains(e.at[z],v)){replaced=z;minimal.erase(z);}}
            minimal.insert(e.first[v]);inserted=true;}
        if(size(minimal.size())>best){best=size(minimal.size());tip=v;}
        st.emplace_back(v,true,inserted,replaced);for(int u:a.child[v])st.emplace_back(u,false,false,-1);}
    std::vector<int> path;for(int v=tip;v>=0;v=chain[v])path.push_back(e.first[v]);std::sort(path.begin(),path.end());std::vector<int> out;
    for(std::size_t i=0;i<path.size();++i){int v=e.at[path[i]];if(i+1==path.size() || path[i+1]>=e.past[v])out.push_back(v);}return out;
}
} // namespace eez::daily
