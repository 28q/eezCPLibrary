#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
struct HistoricalUpwardDocumentItineraries {
    enum class Kind{link,dispatch,ask};
    struct Event{Kind kind;int a,b;
        static Event link(int child,int parent){return {Kind::link,child,parent};}
        static Event dispatch(int sender){return {Kind::dispatch,sender,0};}
        static Event ask(int station,int doc){return {Kind::ask,station,doc};}
    };
    static std::vector<bool> solve(int n,std::span<const Event> events){
        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());UnionFind d(n);std::vector<int> p(n+1,n),root(n);p[n]=-1;
        std::iota(root.begin(),root.end(),0);std::vector<std::pair<int,int>> docs,ask;
        for(auto [k,a,b]:events){check(0<=a&&a<n);
            if(k==Kind::link){check(0<=b&&b<n&&p[a]==n&&!d.same(a,b));int top=root[d.leader(b)];p[a]=b;d.merge(a,b);root[d.leader(a)]=top;}
            else if(k==Kind::dispatch)docs.emplace_back(a,root[d.leader(a)]);
            else{check(k==Kind::ask&&0<=b&&std::size_t(b)<docs.size());ask.emplace_back(a,b);}}
        Tree t(p);Preorder po(t);std::vector<bool> result;for(auto [u,j]:ask){auto [s,r]=docs[j];
            result.push_back(po.contains(r,u)&&po.contains(u,s));}return result;
    }
};
} // namespace eez::daily
