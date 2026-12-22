#include "../fast/graph/OfflineDynamicSpanningForest.hpp"
#include "../fast/graph/IntervalMSF.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
using S=eez::fast::OfflineDynamicSpanningForest;
using E=S::Edge;
using U=S::Update;
using I=S::Weight;
using C=std::chrono::steady_clock;

static S::Result ordered(int n,std::vector<E> e,const std::vector<U>& updates){
    std::set<std::pair<I,std::size_t>> active;
    for(std::size_t i=0;i<e.size();i++)
        if(e[i].weight&&e[i].u!=e[i].v)active.emplace(*e[i].weight,i);
    S::Result out{std::vector<S::State>(updates.size()+1),S::Trace{}};
    auto& trace=*out.trace;
    trace.changes.resize(updates.size());
    std::vector<int> dsu(n);
    const auto find=[&](int x){
        while(dsu[x]>=0){
            if(dsu[dsu[x]]>=0)dsu[x]=dsu[dsu[x]];
            x=dsu[x];
        }
        return x;
    };
    std::vector<std::size_t> stamp(e.size()),prev,now;
    std::size_t serial=0;
    for(std::size_t t=0;t<=updates.size();t++){
        if(t){
            const auto u=updates[t-1];
            auto& a=e[u.edge];
            if(a.weight==u.weight||a.u==a.v){
                a.weight=u.weight;
                out.states[t]=out.states[t-1];
                continue;
            }
            if(a.weight)active.erase({*a.weight,u.edge});
            if(u.weight)active.emplace(*u.weight,u.edge);
            a.weight=u.weight;
        }
        std::fill(dsu.begin(),dsu.end(),-1);
        auto state=S::State{0,n};
        now.clear();
        for(auto[w,i]:active){
            int x=find(e[i].u),y=find(e[i].v);
            if(x==y)continue;
            if(dsu[x]>dsu[y])std::swap(x,y);
            dsu[x]+=dsu[y];dsu[y]=x;
            --state.components;state.weight+=w;
            if(t&&stamp[i]!=serial)trace.changes[t-1].added=i;
            stamp[i]=serial+1;
            now.push_back(i);
            if(state.components==1)break;
        }
        if(t){
            for(auto id:prev)if(stamp[id]!=serial+1)trace.changes[t-1].removed=id;
        }else{
            trace.initial_edges=now;
            std::sort(trace.initial_edges.begin(),trace.initial_edges.end());
        }
        prev.swap(now);
        ++serial;
        out.states[t]=state;
    }
    return out;
}
// Equivalent use of the existing fixed-weight lifetime solver:
// group all versions by logical edge ID to preserve the original tie rule.
static S::Result lifetimes(int n,const std::vector<E>& e,const std::vector<U>& updates){
    using namespace eez::fast::interval_msf;
    std::vector<std::vector<Edge>> versions(e.size());
    std::vector<int> start(e.size());
    std::vector<std::optional<I>> w;
    w.reserve(e.size());
    for(auto a:e)w.push_back(a.weight);
    for(std::size_t j=0;j<updates.size();j++){
        const auto u=updates[j];
        const auto i=u.edge;
        const auto a=e[i];
        const int t=int(j+1);
        if(w[i]==u.weight||a.u==a.v)continue;
        if(w[i])versions[i].push_back({a.u,a.v,*w[i],start[i],t});
        start[i]=t;
        w[i]=u.weight;
    }
    const int finish=int(updates.size()+1);
    std::vector<Edge> flat;
    std::vector<std::size_t> end;
    for(std::size_t i=0;i<e.size();i++){
        const auto a=e[i];
        if(w[i]&&a.u!=a.v)versions[i].push_back({a.u,a.v,*w[i],start[i],finish});
        for(auto b:versions[i])flat.push_back(b);
        end.push_back(flat.size());
    }
    const auto raw=solve(n,finish,flat);
    S::Result out{{},S::Trace{}};
    out.states.reserve(raw.at.size());
    for(auto c:raw.at)out.states.push_back({c.weight,c.components});
    out.trace->changes.resize(updates.size());
    std::size_t b=0;
    for(std::size_t i=0;i<e.size();i++){
        int l=-1,r=-1;
        const auto emit=[&](){
            if(l==0)out.trace->initial_edges.push_back(i);
            else if(l>0)out.trace->changes[l-1].added=i;
            if(r>0&&r<finish)out.trace->changes[r-1].removed=i;
        };
        while(b<end[i])for(auto [x,y]:raw.active[b++]){
            if(x==r)r=y;
            else {emit();l=x;r=y;}
        }
        emit();
    }
    return out;
}
int main(){
    std::mt19937_64 rng(230547113);
    for(auto[n,m,q,mode]:{std::tuple{4200,18500,4000,0},{3600,16000,5200,1},
                          {2800,2800,3000,2},{95,220,3,3},{1800,7200,3000,4}}){
        std::vector<E> edges;
        std::vector<U> updates;
        const auto weight=[&]()->I{return I(rng()%2000001)-1000000;};
        for(int i=1;i<n;i++)edges.push_back({i,i-1,weight()});
        while(int(edges.size())<m)edges.push_back({int(rng()%n),int(rng()%n),weight()});
        if(mode==0)for(std::size_t i=n-1;i<edges.size();i++)if(i%4==0)edges[i].weight.reset();
        if(mode==2)edges.back()={0,n-1,0};
        for(int i=0;i<q;i++){
            if(mode==4){const auto j=rng()%std::size_t(m);updates.push_back({j,edges[j].weight});}
            else{
                const auto j=mode==1?rng()%16:mode==2?std::size_t(m-1):rng()%std::size_t(m);
                updates.push_back({j,(i%7==0||(mode==2&&i%2==0))?std::nullopt:std::optional<I>{weight()}});
            }
        }
        std::array<std::vector<double>,3> ms;
        const auto expected=ordered(n,edges,updates);
        for(int i=0;i<5;i++)for(int j=0;j<3;j++){
            const int approach=(i+j)%3;
            const auto start=C::now();
            const auto got=approach==0?ordered(n,edges,updates):approach==1?S::solve(n,edges,updates,true):lifetimes(n,edges,updates);
            const auto finish=C::now();
            assert(got==expected);
            ms[approach].push_back(std::chrono::duration<double,std::milli>(finish-start).count());
        }
        for(auto& a:ms)std::sort(a.begin(),a.end());
        std::cout<<"mode="<<mode<<" n="<<n<<" m="<<m<<" q="<<q<<" ordered/adapter/manual-versions "
                 <<ms[0][2]<<"/"<<ms[1][2]<<"/"<<ms[2][2]<<"ms\n"<<std::flush;
    }
}
