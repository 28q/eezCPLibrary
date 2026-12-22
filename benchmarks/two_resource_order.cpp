#include "../fast/optimization/TwoResourceOrder.hpp"
#include "../daily/graph/BipartiteMatching.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
using S=eez::fast::TwoResourceOrder;
using W=S::Wide;
using I=S::I;
using M=S::Count;
using U=S::WideCount;
using J=S::Job;
using R=S::Rules;
using Clock=std::chrono::steady_clock;

static bool before(J a,J b,R r){
    const auto x=W(a.x_end)+r.x_gap,y=W(a.y_end)+r.y_gap;
    return (r.x_touch?x<=b.x_begin:x<b.x_begin)&&(r.y_touch?y<=b.y_begin:y<b.y_begin);
}
static std::pair<W,int> quadratic(const std::vector<J>& jobs,R rules){
    const int n=static_cast<int>(jobs.size());
    std::vector<int> ord(n);
    std::iota(ord.begin(),ord.end(),0);
    std::sort(ord.begin(),ord.end(),[&](int a,int b){
        return std::pair{jobs[a].x_begin,jobs[a].y_begin}<std::pair{jobs[b].x_begin,jobs[b].y_begin};
    });
    std::vector<I> score(n);
    std::vector<int> depth(n);
    I weight=0;
    int longest=0;
    for(int i=0;i<n;i++){
        const auto b=jobs[ord[i]];
        const I x=b.x_begin,y=b.y_begin;
        I w=0;
        int d=0;
        for(int j=0;j<i;j++){
            const auto a=jobs[ord[j]];
            // Benchmark coordinates/gaps are small enough for the 64-bit implementation.
            const I ax=a.x_end+I(rules.x_gap),ay=a.y_end+I(rules.y_gap);
            if((rules.x_touch?ax<=x:ax<x)&&(rules.y_touch?ay<=y:ay<y)){
                w=std::max(w,score[j]);d=std::max(d,depth[j]);
            }
        }
        score[i]=w+b.weight;depth[i]=d+1;
        weight=std::max(weight,score[i]);longest=std::max(longest,depth[i]);
    }
    return {weight,longest};
}
static std::pair<U,int> explicit_cover(const std::vector<J>& jobs,const std::vector<M>& c,R r){
    std::vector<int> owner;
    for(int i=0;i<static_cast<int>(jobs.size());++i)for(M j=0;j<c[i];j++)owner.push_back(i);
    const int n=static_cast<int>(owner.size());
    std::vector<std::pair<int,int>> edges;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)
        if(before(jobs[owner[i]],jobs[owner[j]],r))edges.emplace_back(i,j);
    const auto m=eez::daily::bipartite_matching(n,n,edges);
    return {U(n)-m.edge_ids.size(),n};
}
static void verify_cover(const std::vector<J>& jobs,const std::vector<M>& c,R r,const S::Cover& out){
    std::vector<U> in(c.size()),leave(c.size());
    for(auto e:out.links){
        assert(e.amount&&before(jobs[e.from],jobs[e.to],r));
        leave[e.from]+=e.amount;in[e.to]+=e.amount;
    }
    U starts=0,ends=0;
    for(std::size_t i=0;i<c.size();++i){
        assert(in[i]+out.starts[i]==c[i]&&leave[i]+out.ends[i]==c[i]);
        starts+=out.starts[i];ends+=out.ends[i];
    }
    assert(starts==out.number&&ends==out.number);
}

int main(){
    std::mt19937_64 rng(204567161);
    for(auto[n,mode]:{std::pair{8500,0},{3300,1},{1150,2},{50,3}}){
        const R rule{mode!=0,mode==2,0,0};
        std::vector<J> jobs;
        std::vector<M> copies;
        for(int i=0;i<n;i++){
            const I x=I(rng()%200000),y=I(rng()%200000);
            jobs.push_back({x,x+1+I(rng()%2100),y,y+1+I(rng()%2000),I(rng()%2001)-1000});
            copies.push_back(mode==2?1+rng()%4:1);
        }
        const auto expected=quadratic(jobs,rule);
        const auto expected_cover=mode==0?std::pair<U,int>{0,0}:explicit_cover(jobs,copies,rule);
        std::array<std::vector<double>,4> ms;
        for(int run=0;run<5;run++)for(int k=0;k<(mode==0?2:4);k++){
            const int method=(run+k)%(mode==0?2:4);
            const auto start=Clock::now();
            Clock::time_point end;
            if(method==0){
                const auto out=quadratic(jobs,rule);
                end=Clock::now();
                assert(out==expected);
            }else if(method==1){
                const auto out=S::analyze(jobs,rule);
                end=Clock::now();
                assert(out.weight==expected.first&&out.longest==expected.second);
                W score=0;
                for(std::size_t j=0;j<out.chain.size();j++){
                    score+=jobs[out.chain[j]].weight;
                    if(j)assert(before(jobs[out.chain[j-1]],jobs[out.chain[j]],rule));
                }
                assert(score==out.weight);
            }else if(method==2){
                const auto out=explicit_cover(jobs,copies,rule);
                end=Clock::now();
                assert(out==expected_cover);
            }else{
                const auto out=S::minimum_chain_cover(jobs,copies,rule);
                end=Clock::now();
                assert(out.number==expected_cover.first);
                verify_cover(jobs,copies,rule,out);
            }
            ms[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());
        }
        for(auto& t:ms)std::sort(t.begin(),t.end());
        std::cout<<"n="<<n<<" expanded="<<expected_cover.second<<" analyze "
                 <<ms[0][2]<<"/"<<ms[1][2];
        if(mode)std::cout<<" cover "<<ms[2][2]<<"/"<<ms[3][2];
        std::cout<<"ms\n"<<std::flush;
    }
}
