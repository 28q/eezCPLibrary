#include "../fast/optimization/TwoResourceOrder.hpp"
#include "../daily/graph/BipartiteMatching.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

using S=eez::fast::TwoResourceOrder;
using J=S::Job;
using R=S::Rules;
using M=S::Count;
using W=S::Wide;
using U=S::WideCount;
using I=S::I;

static bool precedes(J a,J b,R r){
    const auto ex=W(a.x_end)+r.x_gap,ey=W(a.y_end)+r.y_gap;
    return (r.x_touch?ex<=b.x_begin:ex<b.x_begin)&&(r.y_touch?ey<=b.y_begin:ey<b.y_begin);
}
static void check_cover(const std::vector<J>& v,const std::vector<M>& cap,R r,const S::Cover& state){
    assert(state.starts.size()==cap.size()&&state.ends.size()==cap.size());
    std::vector<U> in(cap.size()),out(cap.size());
    std::set<std::pair<int,int>> links;
    for(auto e:state.links){
        assert(0<=e.from&&e.from<int(v.size())&&0<=e.to&&e.to<int(v.size()));
        assert(e.amount>0&&precedes(v[e.from],v[e.to],r));
        assert(links.emplace(e.from,e.to).second);
        out[e.from]+=e.amount;in[e.to]+=e.amount;
    }
    U a=0,b=0;
    for(std::size_t i=0;i<cap.size();i++){
        assert(U(state.starts[i])+in[i]==cap[i]&&U(state.ends[i])+out[i]==cap[i]);
        a+=state.starts[i];b+=state.ends[i];
    }
    assert(a==state.number&&b==state.number&&state.links.size()<=2*v.size());
}
static void check(const std::vector<J>& v,const std::vector<M>& cap,R rules,bool brute){
    const int n=static_cast<int>(v.size());
    std::vector<int> deg(n),topo;
    std::vector<std::vector<int>> next(n);
    for(int i=0;i<n;i++)for(int k=0;k<n;k++)if(precedes(v[i],v[k],rules)){
        next[i].push_back(k);++deg[k];
    }
    for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
    std::vector<W> dp(n);
    std::vector<int> level(n);
    W val=0;
    int longest=0;
    for(std::size_t j=0;j<topo.size();j++){
        const int i=topo[j];
        dp[i]+=v[i].weight;
        val=std::max(val,dp[i]);
        longest=std::max(longest,level[i]+1);
        for(int k:next[i]){
            dp[k]=std::max(dp[k],dp[i]);
            level[k]=std::max(level[k],level[i]+1);
            if(--deg[k]==0)topo.push_back(k);
        }
    }
    assert(topo.size()==v.size());
    if(brute){
        W max_w=0;
        for(unsigned s=0;s<(1u<<n);s++){
            bool good=true;
            W score=0;
            for(int i=0;i<n;i++)if(s>>i&1){
                score+=v[i].weight;
                for(int j=i+1;j<n;j++)if((s>>j&1)&&!precedes(v[i],v[j],rules)&&!precedes(v[j],v[i],rules))
                    good=false;
            }
            if(good)max_w=std::max(max_w,score);
        }
        assert(max_w==val);
    }
    const auto got=S::analyze(v,rules);
    assert(got.weight==val&&got.longest==longest&&got.level==level);
    W score=0;
    for(std::size_t i=0;i<got.chain.size();i++){
        score+=v[got.chain[i]].weight;
        if(i)assert(precedes(v[got.chain[i-1]],v[got.chain[i]],rules));
    }
    assert(score==got.weight);
    std::vector<int> owners;
    for(int i=0;i<n;i++)for(M j=0;j<cap[i];j++)owners.push_back(i);
    const int total=static_cast<int>(owners.size());
    std::vector<std::pair<int,int>> edges;
    for(int i=0;i<total;i++)for(int j=0;j<total;j++)
        if(precedes(v[owners[i]],v[owners[j]],rules))edges.emplace_back(i,j);
    const auto matching=eez::daily::bipartite_matching(total,total,edges);
    const auto cover=S::minimum_chain_cover(v,cap,rules);
    assert(cover.number==U(total)-matching.edge_ids.size());
    check_cover(v,cap,rules,cover);
}

int main(){
    constexpr I L=std::numeric_limits<I>::min(),H=std::numeric_limits<I>::max();
    constexpr M B=std::numeric_limits<M>::max();
    check({}, {},{},true);
    check({{L,L,L,L,H},{H,H,H,H,H}},{1,2},{true,true,B,B},true);
    check({{L,L,L,L,L},{H,H,H,H,H}},{2,1},{true,false,B,B},true);
    check({{0,0,2,2,3},{0,0,0,0,2},{0,0,1,1,3}},{3,1,2},{true,false},true);
    check({{0,1,0,0,-1},{1,2,0,0,-1},{2,3,0,0,-1}},{2,2,3},{true,true},true);
    std::mt19937_64 rng(72390114);
    for(int k=0;k<9700;k++){
        const int n=k<2300?int(rng()%12):int(rng()%36);
        const R rules{bool(rng()%2),bool(rng()%2),rng()%5,rng()%5};
        std::vector<J> v;
        std::vector<M> count;
        for(int i=0;i<n;i++){
            I x=I(rng()%21)-10,y=I(rng()%21)-10,dx=I(rng()%6),dy=I(rng()%6);
            if(rules.x_touch&&rules.y_touch&&!rules.x_gap&&!rules.y_gap&&!dx&&!dy)dx=1;
            const I w=k%29==0?(rng()%2?L:H):I(rng()%21)-10;
            v.push_back({x,x+dx,y,y+dy,w});
            count.push_back(rng()%4);
        }
        check(v,count,rules,k<2300);
    }
    {
        constexpr int n=90000;
        std::vector<J> v;
        std::vector<M> copies;
        for(int i=0;i<n;i++){
            v.push_back({2*i,2*i,2*i,2*i,1});
            copies.push_back(B-i%2);
        }
        const auto a=S::analyze(v);
        const auto c=S::minimum_chain_cover(v,copies);
        assert(a.weight==n&&a.longest==n&&a.chain.size()==v.size());
        assert(c.number==B);
        check_cover(v,copies,{},c);
        const auto d=S::minimum_chain_cover(std::vector<J>{{0,0,0,0,0},{0,0,0,0,0}},
                                            std::vector<M>{B,B});
        assert(d.number==U(B)*2);
    }
    bool loop=false,reverse=false;
    try{S::analyze(std::vector<J>{{0,0,0,0,0}},{true,true});}
    catch(const std::invalid_argument&){loop=true;}
    try{S::minimum_chain_cover(std::vector<J>{{1,0,0,0,0}});}
    catch(const std::invalid_argument&){reverse=true;}
    assert(loop&&reverse);
    std::cout<<"9705 independent chain/antichain/expanded-matching cases, including 2305 exhaustive, and 90k compressed jobs\n";
}
