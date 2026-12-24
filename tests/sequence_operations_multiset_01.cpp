// Independent exhaustive small-state oracles for the multiset chooser, batch 1.
#include "../daily/algorithm/BagSplitCap.hpp"
#include "../daily/algorithm/BasketMinimumExchange.hpp"
#include "../daily/algorithm/ConsecutiveHandErasure.hpp"
#include "../daily/algorithm/DistinctColorRoundErase.hpp"
#include "../daily/algorithm/EqualFrequencyPruning.hpp"
#include "../daily/algorithm/IncreasingColorGroups.hpp"
#include "../daily/algorithm/MonochromeBalancedPacking.hpp"
#include "../daily/algorithm/RatioPairErasure.hpp"
#include "../daily/algorithm/RobinHoodMultisetDistance.hpp"
#include "../daily/algorithm/SameLevelCarryTransform.hpp"
#include "../daily/algorithm/UniqueFrequencyPruning.hpp"
#include <bit>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <set>
#include <tuple>
using A=std::vector<std::uint32_t>;
using U=std::uint64_t;
using O=std::optional<U>;
using namespace eez::daily;
static unsigned long long checks=0;
static void ck(bool b) {++checks;if(!b) throw std::runtime_error("oracle disagreement at case "+std::to_string(checks));}
template<class F> static void words(unsigned n,unsigned top,F f,bool sorted=false){
    A a;auto rec=[&](auto&&self)->void{if(a.size()==n){f(a);return;}
        for(unsigned j=sorted&&!a.empty()?a.back():0;j<=top;++j){a.push_back(j);self(self);a.pop_back();}};
    rec(rec);
}
template<class F> static std::map<A,unsigned> bfs(A s,F next) {
    std::map<A,unsigned> dist;std::queue<A> q;dist.emplace(s,0);q.push(s);
    while(!q.empty()){auto x=q.front();q.pop();auto k=dist.at(x);
        next(x,[&](A y){if(dist.emplace(y,k+1).second)q.push(y);});}
    return dist;
}
static void freqs(){
    for(unsigned d=0;d<=5;++d) words(d,4,[&](A f){
        unsigned best_equal=100,best_distinct=100,best_packs=100,best_g=0;
        A target(f.size());
        auto choices=[&](auto&&self,unsigned j)->void{
            if(j<d){for(target[j]=0;target[j]<=f[j];++target[j])self(self,j+1);return;}
            std::set<unsigned> vals;unsigned del=0,alive=0;
            for(unsigned i=0;i<d;++i){del+=f[i]-target[i];if(target[i]){vals.insert(target[i]);++alive;}}
            if(vals.size()<=1)best_equal=std::min(best_equal,del);
            if(vals.size()==alive)best_distinct=std::min(best_distinct,del);
        };choices(choices,0);
        ck(equal_frequency_pruning(f).removed==best_equal);
        ck(distinct_frequency_deletions(f)==best_distinct);
        // Enumerate the integer partitions of each color frequency, keeping only compatible bag sizes.
        auto pack=[&](auto&&self,unsigned color,unsigned left,unsigned last,unsigned lo,unsigned hi,unsigned n)->void{
            if(hi>lo+1||n>=best_packs)return;
            if(!left){if(color+1==d){best_packs=n;return;}
                self(self,color+1,f[color+1],1,lo,hi,n);return;}
            for(unsigned x=last;x<=left;++x)self(self,color,left-x,x,std::min(lo,x),std::max(hi,x),n+1);
        };
        if(!d)best_packs=0;else pack(pack,0,f[0],1,50,0,0);
        ck(balanced_monochrome_packs(f)==best_packs);
        std::set<std::pair<A,unsigned>> explored;
        auto groups=[&](auto&&self,A c,unsigned g)->void{
            best_g=std::max(best_g,g); if(!explored.emplace(c,g).second)return;
            for(unsigned mask=1;mask<(1u<<d);++mask){
                if(static_cast<unsigned>(std::popcount(mask))!=g+1)continue;
                auto b=c;bool ok=true;
                for(unsigned i=0;i<d;++i)if(mask>>i&1u){if(!b[i]){ok=false;break;}--b[i];}
                if(ok)self(self,b,g+1);
            }
        };groups(groups,f,0);ck(maximum_increasing_color_groups(f)==best_g);
    },true);
    for(unsigned k=1;k<=5;++k)words(4,2,[&](const A&p){
        const auto dist=bfs(p,[&](A x,auto push){for(unsigned m=1;m<16;++m){
            if(static_cast<unsigned>(std::popcount(m))!=k)continue;
            auto y=x;bool ok=true;for(unsigned i=0;i<4;++i)if(m>>i&1u){if(!y[i]){ok=false;break;}--y[i];}
            if(ok)push(y);
        }});
        words(4,2,[&](const A&q){ck(distinct_color_erase_rounds(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});
    });
}
static void match(){
    for(unsigned n=0;n<=8;++n) words(n,5,[&](const A&a){
        for(unsigned k=1;k<=5;++k)for(unsigned d=1;d<=3;++d) {
            unsigned full=(1u<<n)-1;std::vector<bool> ok(1u<<n);ok[0]=true;
            for(unsigned m=1;m<=full;++m)if(static_cast<unsigned>(std::popcount(m))==k){
                A z;for(unsigned i=0;i<n;++i)if(m>>i&1)z.push_back(a[i]);
                bool valid=true;for(unsigned j=1;j<k;++j)if(z[j]!=z[j-1]+d)valid=false;
                if(valid)for(unsigned old=0;old<=full;++old)if(ok[old]&&!(old&m))ok[old|m]=true;
            }
            ck(consecutive_hand_erasable(a,k,d)==ok[full]);
        }
        for(unsigned r=2;r<=4;++r){
            std::vector<bool> ok(1u<<n);ok[0]=true;
            for(unsigned m=0;m<ok.size();++m)if(ok[m])for(unsigned i=0;i<n;++i)if(!(m>>i&1))
                for(unsigned j=i+1;j<n;++j)if(!(m>>j&1)&&a[i]*r==a[j])ok[m|(1u<<i)|(1u<<j)]=true;
            ck(ratio_pair_erasable(a,r)==ok.back());
        }
    },true);
}
static void piles(){
    for(unsigned n=0;n<=5;++n) words(n,5,[&](const A&p){
        auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<n;++i)for(unsigned j=0;j<n;++j)
            if(x[i]>=x[j]+2){auto y=x;--y[i];++y[j];std::sort(y.begin(),y.end());push(y);}});
        words(n,5,[&](const A&q){ck(robin_hood_multiset_distance(p,q)==(dist.contains(q)?O(dist.at(q)):O{}));},true);
    },true);
    for(unsigned k=2;k<=4;++k)words(3,4,[&](const A&p){
        auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i+1<x.size();++i)if(x[i]>=k){
            auto y=x;y[i]-=k;++y[i+1];push(y);}});
        words(3,4,[&](const A&q){ck(same_level_carry_moves(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});
    });
    for(unsigned n=0;n<=3;++n)words(n,6,[&](const A&p){
        auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<x.size();++i)for(unsigned v=1;2*v<=x[i];++v){
            auto y=x;y[i]-=v;y.push_back(v);std::sort(y.begin(),y.end());push(y);}});
        for(unsigned b=0;b<=8;++b){
            unsigned best=100;for(auto &[s,d]:dist)if(d<=b)best=std::min(best,s.empty()?0u:s.back());
            ck(minimum_split_peak(p,b)==best);
        }
    },true);
}
static void baskets(){
    for(unsigned n=0;n<=4;++n) words(n,3,[&](const A&p){words(n,3,[&](const A&q){
        A universe=p;universe.insert(universe.end(),q.begin(),q.end());std::sort(universe.begin(),universe.end());
        using S=std::pair<unsigned,A>; std::priority_queue<S,std::vector<S>,std::greater<S>> pq;
        std::map<A,unsigned> dist;dist[p]=0;pq.emplace(0,p);O ans;
        while(!pq.empty()){auto [du,a]=pq.top();pq.pop();if(du!=dist[a])continue;
            A b;std::set_difference(universe.begin(),universe.end(),a.begin(),a.end(),std::back_inserter(b));
            if(a==b){ans=du;break;}
            for(unsigned i=0;i<n;++i)for(auto x:b){auto v=a;v[i]=x;std::sort(v.begin(),v.end());
                auto dv=du+std::min(a[i],x);if(!dist.contains(v)||dv<dist[v]){dist[v]=dv;pq.emplace(dv,v);}}
        }ck(minimum_basket_exchange_cost(p,q)==ans);
    },true);},true);
}
int main(){
    freqs();match();piles();baskets();
    constexpr auto M=std::numeric_limits<std::uint32_t>::max();
    ck(!distinct_color_erase_rounds(A{},A{},0));ck(!distinct_color_erase_rounds(A{0},A{},1));
    ck(!consecutive_hand_erasable(A{M,M},2,M));ck(!ratio_pair_erasable(A{M,M},M));
    ck(minimum_split_peak(A{M},M)==1);ck(minimum_split_peak(A{M},0)==M);
    ck(same_level_carry_moves(A{M,M},A{1,2,3221225470u},2)==5368709117ULL);
    ck(!same_level_carry_moves(A{9},A{},1));ck(!minimum_basket_exchange_cost(A{},A{1}));
    ck(minimum_basket_exchange_cost(A{M-2,M,M},A{M-2,M-1,M-1})==M-1);
    ck(distinct_color_erase_rounds(A{M,M},A{0,0},2)==M);
    ck(maximum_increasing_color_groups(A(200000,M))==200000);
    ck(equal_frequency_pruning(A(200000,M)).removed==0);
    ck(distinct_frequency_deletions(A(200000,M))==19999900000ULL);
    ck(balanced_monochrome_packs(A{M-1,M})==2);
    std::cout<<checks<<" independent comparisons and boundaries passed\n";
}
