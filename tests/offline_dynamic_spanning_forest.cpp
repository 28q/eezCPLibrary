#include "../fast/graph/OfflineDynamicSpanningForest.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using S=eez::fast::OfflineDynamicSpanningForest;
using E=S::Edge;
using U=S::Update;
using I=S::Weight;

struct Ref {S::State state;std::vector<std::size_t> ids;};
static Ref baseline(int n,const std::vector<E>& edges,bool exhaustive){
    std::vector<std::size_t> a;
    for(std::size_t i=0;i<edges.size();i++)if(edges[i].weight)a.push_back(i);
    std::sort(a.begin(),a.end(),[&](auto i,auto j){
        return std::pair{*edges[i].weight,i}<std::pair{*edges[j].weight,j};
    });
    std::vector<int> p(n);
    const auto root=[&](int i){while(p[i]!=i)i=p[i];return i;};
    std::iota(p.begin(),p.end(),0);
    Ref r{{0,n},{}};
    for(auto i:a){
        const auto& e=edges[i];
        const int x=root(e.u),y=root(e.v);
        if(x!=y){p[x]=y;--r.state.components;r.state.weight+=*e.weight;r.ids.push_back(i);}
    }
    std::sort(r.ids.begin(),r.ids.end());
    if(exhaustive){
        int card=-1;
        S::Total cost=0;
        std::vector<std::size_t> lex,best;
        for(unsigned mask=0;mask<(1u<<a.size());mask++){
            const int k=std::popcount(mask);
            if(k<card)continue;
            std::iota(p.begin(),p.end(),0);
            bool valid=true;
            S::Total total=0;
            std::vector<std::size_t> now;
            for(std::size_t j=0;j<a.size();j++)if(mask>>j&1){
                const auto& e=edges[a[j]];
                const int x=root(e.u),y=root(e.v);
                if(x==y){valid=false;break;}
                p[x]=y;total+=*e.weight;now.push_back(j);
            }
            if(valid&&(k>card||total<cost||(total==cost&&now<lex))){
                card=k;cost=total;lex=std::move(now);
            }
        }
        for(auto j:lex)best.push_back(a[j]);
        std::sort(best.begin(),best.end());
        assert(r.ids==best&&r.state.weight==cost&&r.state.components==n-card);
    }
    return r;
}
static std::size_t checked=0,enum_checked=0;
static void check(int n,std::vector<E> e,const std::vector<U>& u,bool exhaustive){
    const auto a=S::solve(n,e,u,true),b=S::solve(n,e,u);
    assert(a.states==b.states&&a.trace&&!b.trace&&a.states.size()==u.size()+1);
    assert(a.trace->changes.size()==u.size());
    auto known=a.trace->initial_edges;
    for(std::size_t t=0;t<=u.size();t++){
        if(t){
            e[u[t-1].edge].weight=u[t-1].weight;
            const auto change=a.trace->changes[t-1];
            if(change.removed){
                const auto x=std::lower_bound(known.begin(),known.end(),*change.removed);
                assert(x!=known.end()&&*x==*change.removed);
                known.erase(x);
            }
            if(change.added){
                const auto x=std::lower_bound(known.begin(),known.end(),*change.added);
                assert(x==known.end()||*x!=*change.added);
                known.insert(x,*change.added);
            }
        }
        auto v=baseline(n,e,exhaustive);
        assert(a.states[t]==v.state&&known==v.ids);
        ++checked;
        enum_checked+=exhaustive;
    }
}
int main(){
    std::mt19937_64 gen(17951347);
    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();
    check(0,{}, {},true);
    check(5,{{0,1,L},{0,1,L},{1,0,R},{2,2,L},{3,4,std::nullopt}},
          {{0,L},{1,L},{0,std::nullopt},{4,R},{2,L},{3,std::nullopt},{2,std::nullopt},{0,L},
           {4,std::nullopt},{4,L}},true);
    for(int z=0;z<4500;z++){
        const int n=z<650?1+int(gen()%7):1+int(gen()%29);
        const int m=z<650?int(gen()%11):int(gen()%98);
        const int q=z<650?int(gen()%21):int(gen()%96);
        std::vector<E> e;
        std::vector<U> u;
        const auto weight=[&]()->std::optional<I>{
            if(gen()%7==0)return std::nullopt;
            if(z%9==0&&gen()%3==0)return gen()%2?L:R;
            return I(gen()%13)-6;
        };
        for(int i=0;i<m;i++)e.push_back({int(gen()%n),int(gen()%n),weight()});
        for(int j=0;j<q&&m;j++)u.push_back({gen()%std::size_t(m),weight()});
        check(n,e,u,z<650);
    }
    {
        constexpr std::size_t q=180000;
        std::vector<U> u;
        for(std::size_t i=0;i<q;i++){
            if(i%3==0)u.push_back({2,L});
            else if(i%3==1)u.push_back({2,R});
            else u.push_back({2,std::nullopt});
        }
        const std::vector<E> e{{0,1,1},{1,2,2},{0,2,std::nullopt}};
        const auto a=S::solve(3,e,u,true);
        assert(a.states[0].weight==3&&a.trace->initial_edges==std::vector<std::size_t>({0,1}));
        for(std::size_t i=0;i<q;i++){
            assert(a.states[i+1].components==1);
            assert(a.states[i+1].weight==(i%3==0?S::Total(L)+1:3));
            if(i%3==0)assert(a.trace->changes[i].added==2&&a.trace->changes[i].removed==1);
            if(i%3==1)assert(a.trace->changes[i].added==1&&a.trace->changes[i].removed==2);
            if(i%3==2)assert((a.trace->changes[i]==S::Change{}));
        }
    }
    {
        const std::vector<E> loops{{149999,149999,0}};
        const std::vector<U> updates(20000,{0,1});
        const auto a=S::solve(150000,loops,updates,true);
        assert(a.states.back().components==150000&&a.states.back().weight==0);
        assert(a.trace->initial_edges.empty()&&a.trace->changes.back()==S::Change{});
    }
    bool bad_edge=false,bad_update=false;
    try{S::solve(1,std::vector<E>{{0,1,0}},{});}catch(const std::out_of_range&){bad_edge=true;}
    try{S::solve(1,{},std::vector<U>{{0,0}});}catch(const std::out_of_range&){bad_update=true;}
    assert(bad_edge&&bad_update);
    std::cout<<checked<<" snapshots with exact canonical membership and "<<enum_checked<<" exhaustive forest checks\n";
}
