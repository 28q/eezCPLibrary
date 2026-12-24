#include "../daily/string/WeightedBinaryPairFlips.hpp"
#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Price=std::uint64_t;
static void toggle(char& c) { c=c=='1'?'0':'1'; }

int main() {
    using namespace eez::daily;
    std::uint64_t pairs=0;
    for (int n=0;n<=7;++n) {
        const int states=1<<n;
        std::vector<std::string> words(states,std::string(n,'0'));
        for (int s=0;s<states;++s) for(int i=0;i<n;++i) if((s>>i)&1) words[s][i]='1';
        for (Price x : {0,1,3,9}) for (Price y : {0,1,2,7}) {
            // The operation graph commutes with XOR translation; one Dijkstra
            // from zero gives a reference for every source/target pair.
            std::vector<int> d(states,100000);
            using S=std::pair<int,int>;
            std::priority_queue<S,std::vector<S>,std::greater<S>> q;
            d[0]=0; q.emplace(0,0);
            while(!q.empty()){
                auto [dd,s]=q.top();q.pop(); if(dd!=d[s]) continue;
                for(int a=0;a<n;++a) for(int b=a+1;b<n;++b){
                    const int t=s^(1<<a)^(1<<b);
                    auto relax=[&](Price cost){
                        const int cand=dd+static_cast<int>(cost);
                        if(cand<d[t]){d[t]=cand;q.emplace(cand,t);}
                    };
                    relax(x); if(b==a+1)relax(y); // adjacent may pay EITHER price
                }
            }
            for(int i=0;i<states;++i) for(int j=0;j<states;++j){
                const auto c=weighted_binary_pair_flip_cost(words[i],words[j],x,y);
                const auto p=weighted_binary_pair_flip_plan(words[i],words[j],x,y);
                assert(c.has_value()==(d[i^j]!=100000) && p.has_value()==c.has_value());
                if(p){
                    assert(*c==static_cast<Price>(d[i^j]) && *c==p->cost);
                    std::string cur=words[i];Price spent=0;std::size_t ops=0;
                    for(auto b:p->blocks){
                        assert(b.left<b.right && b.right<cur.size());
                        if(b.kind==BinaryPairFlipKind::arbitrary_pair){
                            toggle(cur[b.left]);toggle(cur[b.right]);spent+=x;++ops;
                        }else{
                            for(std::size_t a=b.left;a<b.right;++a){toggle(cur[a]);toggle(cur[a+1]);spent+=y;++ops;}
                        }
                    }
                    assert(spent==*c && ops==p->operations && cur==words[j]);
                }
                ++pairs;
            }
        }
    }
    assert(pairs==349520);
    assert(weighted_binary_pair_flip_cost("1100011000","0101001010",2,1)==4);
    assert(!weighted_binary_pair_flip_cost("10110","00011",4,1));
    assert(!weighted_binary_pair_flip_cost("00","0",2,3));
    assert(!weighted_binary_pair_flip_plan("xx","xx",2,3));
    const auto adj=weighted_binary_pair_flip_plan("00","11",2,9);
    assert(adj && adj->cost==2 && adj->operations==1 && adj->blocks.at(0).kind==BinaryPairFlipKind::arbitrary_pair);
    const Price max=std::numeric_limits<Price>::max();
    assert(weighted_binary_pair_flip_cost("000","101",max,max)==max); // overflowed walk is not optimum
    assert(weighted_binary_pair_flip_cost("0000","1111",max,0)==0);
    assert(!weighted_binary_pair_flip_cost("00000","11111",max,max)); // impossible, not overflow
    bool overflow=false;
    try { (void)weighted_binary_pair_flip_cost("0000","1111",max,max); }
    catch (const std::overflow_error&) {overflow=true;}
    assert(overflow);
    const std::size_t n=200000;
    auto a=std::string(n,'0'), b=a; b.front()='1'; b.back()='1';
    const auto w=weighted_binary_pair_flip_plan(a,b,n+5,1);
    assert(w && w->cost==n-1 && w->operations==n-1 && w->blocks.size()==1);
    std::cout<<pairs<<" weighted Dijkstra source/target checks; all finite plans replayed\n";
}
