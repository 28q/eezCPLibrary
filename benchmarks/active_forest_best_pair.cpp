#include "../fast/tree/ActiveForestBestPair.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
using S=eez::fast::ActiveForestBestPair;
using E=S::Edge;
using I=S::I;
using C=std::uint8_t;
using P=S::Pair;
using Clock=std::chrono::steady_clock;

class Linear {
    struct Hit {I value;int vertex;};
    struct Score {I value;int first,second;auto operator<=>(const Score&) const=default;};
    std::vector<int> p_,order_;
    std::vector<I> edge_,fee_;
    std::vector<C> part_;
    std::vector<std::array<Hit,2>> best_;
    std::vector<bool> on_;
    std::array<int,2> count_{};
    std::optional<P> cached_;
    bool cross_,reverse_;

public:
    Linear(int n,const std::vector<E>& edges,const std::vector<I>& fee,
           const std::vector<C>& parts,S::Objective objective)
        :p_(n,-2),edge_(n),fee_(fee),part_(n),best_(n),on_(n),
          cross_(!parts.empty()),reverse_(objective==S::Objective::maximum){
        if(cross_)part_=parts;
        std::vector<std::vector<std::pair<int,I>>> adj(n);
        for(auto[u,v,w]:edges){
            w=reverse_?-w:w;
            adj[u].push_back({v,w});adj[v].push_back({u,w});
        }
        if(reverse_)for(auto& f:fee_)f=-f;
        for(int i=0;i<n;i++)if(p_[i]==-2){
            std::size_t l=order_.size();
            order_.push_back(i);p_[i]=-1;
            for(;l<order_.size();++l){
                const int u=order_[l];
                for(auto[v,w]:adj[u])if(v!=p_[u]){
                    p_[v]=u;edge_[v]=w;order_.push_back(v);
                }
            }
        }
    }
    std::optional<P> set(int i,bool on){
        if(on_[i]==on)return cached_;
        on_[i]=on;
        count_[part_[i]]+=on?1:-1;
        if(cross_?(!count_[0]||!count_[1]):count_[0]<2){
            cached_.reset();return cached_;
        }
        for(std::size_t j=0;j<on_.size();++j){
            best_[j]={Hit{0,-1},Hit{0,-1}};
            if(on_[j])best_[j][part_[j]]={fee_[j],static_cast<int>(j)};
        }
        std::optional<Score> ans;
        const auto relax=[&](Hit a,Hit b,I e){
            if(a.vertex<0||b.vertex<0)return;
            const auto u=std::min(a.vertex,b.vertex),v=std::max(a.vertex,b.vertex);
            const Score next{a.value+b.value+e,u,v};
            if(!ans||next<*ans)ans=next;
        };
        for(std::size_t j=order_.size();j--;){
            const auto v=order_[j],parent=p_[v];
            if(parent<0)continue;
            auto& a=best_[parent];
            auto b=best_[v];
            if(cross_){relax(a[0],b[1],edge_[v]);relax(a[1],b[0],edge_[v]);}
            else relax(a[0],b[0],edge_[v]);
            for(int q=0;q<(cross_?2:1);q++)if(b[q].vertex>=0){
                b[q].value+=edge_[v];
                if(a[q].vertex<0||std::pair{b[q].value,b[q].vertex}<std::pair{a[q].value,a[q].vertex})
                    a[q]=b[q];
            }
        }
        if(ans)cached_=P{reverse_?-ans->value:ans->value,ans->first,ans->second};
        else cached_.reset();
        return cached_;
    }
};

int main(){
    std::mt19937_64 rng(139740129);
    for(auto[n,q,mode]:{std::tuple{18000,5100,0},{20000,4300,1},{26000,5000,2},
                          {80,22,3},{18000,4,4}}){
        std::vector<E> e;
        std::vector<I> fee;
        std::vector<C> side;
        for(int i=0;i<n;i++){
            fee.push_back(I(rng()%5001)-2500);
            if(mode!=1)side.push_back(static_cast<C>(rng()%2));
            if(i){
                const int p=mode==1?i-1:mode==2?0:int(rng()%i);
                e.push_back({p,i,I(rng()%2001)-1000});
            }
        }
        std::vector<std::pair<int,bool>> events;
        for(int i=0;i<q;i++)events.emplace_back(int(rng()%n),rng()%3!=0);
        const auto objective=mode==1?S::Objective::maximum:S::Objective::minimum;
        std::vector<std::optional<P>> expected;
        std::array<std::vector<double>,2> t,on;
        for(int j=0;j<5;j++)for(int k=0;k<2;k++){
            const int a=(j+k)%2;
            std::vector<std::optional<P>> got;
            got.reserve(q);
            const auto begin=Clock::now();
            Clock::time_point ready,end;
            if(a){
                S idx(n,e,fee,side,objective);
                ready=Clock::now();
                for(auto [i,b]:events){idx.set_active(i,b);got.push_back(idx.best());}
                end=Clock::now();
            }else{
                Linear old(n,e,fee,side,objective);
                ready=Clock::now();
                for(auto [i,b]:events)got.push_back(old.set(i,b));
                end=Clock::now();
            }
            if(expected.empty())expected=got;else assert(got==expected);
            t[a].push_back(std::chrono::duration<double,std::milli>(end-begin).count());
            on[a].push_back(std::chrono::duration<double,std::milli>(end-ready).count());
        }
        for(auto* x:{&t,&on})for(auto& y:*x)std::sort(y.begin(),y.end());
        std::cout<<"mode="<<mode<<" n="<<n<<" q="<<q<<" total linear/index "<<t[0][2]<<"/"
                 <<t[1][2]<<" online "<<on[0][2]<<"/"<<on[1][2]<<"ms\n"<<std::flush;
    }
}
