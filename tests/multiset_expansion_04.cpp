#include "daily/algorithm/GuestHeightPairing.hpp"
#include "daily/algorithm/PerishableLotConsumption.hpp"
#include "daily/algorithm/CededBerryBaskets.hpp"
#include "daily/algorithm/UniformPlateDepletion.hpp"
#include "daily/algorithm/PairedOrSingleIncrements.hpp"
#include "daily/algorithm/LargestMidpointSplits.hpp"
#include "daily/algorithm/TwoStarUnlockCompletion.hpp"
#include "daily/algorithm/AbsorbOrEditMotes.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily;
using U=std::uint32_t;using L=std::uint64_t;
int main(){
    int checks=0;auto ck=[&](bool s){assert(s);++checks;};std::mt19937 gen(711077);
    auto rnd=[&](unsigned b){return static_cast<unsigned>(gen()%b);};
    for(unsigned rep=0;rep<460;++rep){
        unsigned n=2*rnd(4)+1,m=1+rnd(4);std::vector<std::int32_t> heights(n),guests(m);
        for(auto&x:heights)x=int(rnd(22))-10;
        for(auto&x:guests)x=int(rnd(22))-10;
        auto result=best_guest_height_pair(heights,guests);int best=10000;
        std::vector<int> guest_cost;
        for(auto g:guests){
            auto extended=heights;extended.push_back(g);auto solve=[&](auto&rec,unsigned mask)->int{
                if(!mask)return 0;
                auto first=std::countr_zero(mask);mask^=1u<<first;int optimum=10000;
                for(unsigned j=0;j<extended.size();++j)if(mask>>j&1)optimum=std::min(optimum,rec(rec,mask^(1u<<j))+std::abs(extended[first]-extended[j]));
                return optimum;
            };
            auto x=solve(solve,(1u<<(n+1))-1);guest_cost.push_back(x);best=std::min(best,x);
        }ck(result && int(result->first)==best && guest_cost[result->second]==best);
        std::vector<PerishableLot> lots;std::vector<std::pair<U,U>> apples;
        for(unsigned i=0,c=rnd(5);i<c;++i){U s=rnd(6),e=s+rnd(4),v=rnd(3);lots.push_back({s,e,v});for(U j=0;j<v;++j)apples.emplace_back(s,e);}
        auto eat=[&](auto&rec,unsigned day,unsigned active)->unsigned{
            if(day==9)return 0;
            auto b=rec(rec,day+1,active);
            for(unsigned i=0;i<apples.size();++i)if(!(active>>i&1)&&apples[i].first<=day&&day<apples[i].second)b=std::max(b,1+rec(rec,day+1,active|(1u<<i)));
            return b;
        };
        ck(consume_perishable_lots(lots)==eat(eat,0,0));
        std::vector<U> trees(1+rnd(3));for(auto& x:trees)x=rnd(7);unsigned k=2+2*rnd(3);
        // Assign every unit berry to a basket of its own tree, or leave it, then take the lower half.
        std::vector<int> owner(k,-1);std::vector<U> baskets(k);U top=0;
        auto pack=[&](auto&rec,unsigned j,unsigned pos)->void{
            if(j==trees.size()){auto sorted=baskets;std::sort(sorted.begin(),sorted.end());top=std::max(top,std::accumulate(sorted.begin(),sorted.begin()+k/2,0u));return;}
            if(pos==k){rec(rec,j+1,0);return;}
            if(owner[pos]!=-1){rec(rec,j,pos+1);return;}
            U remain=trees[j];for(unsigned i=0;i<pos;++i)if(owner[i]==int(j))remain-=baskets[i];
            rec(rec,j,pos+1);
            for(U z=1;z<=remain;++z){owner[pos]=int(j);baskets[pos]=z;rec(rec,j,pos+1);}
            owner[pos]=-1;baskets[pos]=0;
        };
        if(rep<140){pack(pack,0,0);ck(after_ceding_largest_baskets(trees,k)==top);}
        std::vector<std::uint8_t> plates(rnd(5));for(auto& x:plates)x=rnd(4);
        std::map<std::vector<std::uint8_t>,long double> memo;
        auto expect=[&](auto&rec,std::vector<std::uint8_t> v)->long double{
            if(auto it=memo.find(v);it!=memo.end())return it->second;
            unsigned active=0;long double s=v.size();auto old=v;
            for(auto& x:v)if(x){++active;--x;s+=rec(rec,v);++x;}
            return memo[old]=active?s/active:0;
        };
        ck(std::abs(expected_plate_draws(plates)-expect(expect,plates))<1e-12L);
        std::vector<U> a(1+rnd(5));for(auto& x:a)x=rnd(6);U c1=rnd(7),c2=rnd(7);
        auto actual=paired_increment_equalization(a,c1,c2);
        // For each target, enumerate all distinct pairings of the outstanding unit increments.
        L ans=~L(0);std::map<std::vector<U>,L> prices;
        auto pay=[&](auto&rec,std::vector<U> need)->L{
            std::sort(need.begin(),need.end());if(!need.back())return 0;
            if(auto it=prices.find(need);it!=prices.end())return it->second;
            auto saved=need;--need.back();L b=c1+rec(rec,need);
            for(unsigned i=0;i+1<need.size();++i)if(need[i] && (i==0 || need[i]!=need[i-1])){--need[i];b=std::min(b,c2+rec(rec,need));++need[i];}
            return prices[saved]=b;
        };
        // Small values: after T=2*max(a)+2, either all deficits are balanced or n<=2.
        unsigned mx=*std::max_element(a.begin(),a.end());
        for(unsigned t=mx;t<=2*mx+2;++t){auto deficits=a;for(auto& x:deficits)x=t-x;ans=std::min(ans,pay(pay,deficits));}
        ck(actual.first==ans && actual.second>=mx);
        auto deficits=a;for(auto& x:deficits)x=static_cast<U>(actual.second)-x;
        ck(pay(pay,deficits)==actual.first);
        std::vector<L> len(rnd(5));for(auto& x:len)x=rnd(13);
        auto vals=len;vals.erase(std::remove(vals.begin(),vals.end(),0),vals.end());
        for(U step=1;!vals.empty();++step){auto it=std::max_element(vals.begin(),vals.end());auto left=(*it-1)/2,right=*it/2;vals.erase(it);if(left)vals.push_back(left);if(right)vals.push_back(right);
            ck(kth_largest_midpoint_split(len,step)==std::pair{right,left});
        }ck(!kth_largest_midpoint_split(len,std::accumulate(len.begin(),len.end(),L{1})));
        n=1+rnd(6);std::vector<std::pair<U,U>> levels(n);for(auto& [x,y]:levels){x=rnd(2*n+1);y=rnd(2*n+1);}
        std::vector<U> power(n+1,1);for(U i=0;i<n;++i)power[i+1]=3*power[i];
        std::vector<int> distance(power[n],-1);std::queue<U> qu;qu.push(0);distance[0]=0;
        while(!qu.empty()){auto t=qu.front();qu.pop();unsigned s=0;for(unsigned i=0;i<n;++i)s+=t/power[i]%3;
            for(unsigned i=0;i<n;++i)for(unsigned mode=1;mode<=2;++mode){U before=t/power[i]%3,gate=mode==1?levels[i].first:levels[i].second;
                if(before>=mode||s<gate)continue;
                auto to=t+(mode-before)*power[i];if(distance[to]==-1){distance[to]=distance[t]+1;qu.push(to);}
            }
        }auto plan=two_star_route(levels);ck(bool(plan)==(distance.back()>=0));
        if(plan){ck(int(plan->size())==distance.back());U stars=0;std::vector<U> state(n);for(auto [j,mode]:*plan){ck(j<n && (mode==1 || mode==2) && state[j]<mode && stars>=(mode==1?levels[j].first:levels[j].second));stars+=mode-state[j];state[j]=mode;}ck(stars==2*n);}
        n=rnd(5);std::vector<U> motes(n);for(auto& x:motes)x=1+rnd(6);U initial=1+rnd(5);
        // Shortest-path closure on masses and explicit unabsorbed-index subsets;
        // added particles need only be considered in [1,s), one edge per mass.
        U limit=7;std::vector<int> costs((1u<<n)*(limit+1),9999);
        using S=std::tuple<int,U,U>;std::priority_queue<S,std::vector<S>,std::greater<>> pq;
        auto put=[&](int d,U mask,U mass){mass=std::min(mass,limit);auto& old=costs[mask*(limit+1)+mass];if(d<old){old=d;pq.emplace(d,mask,mass);}};
        put(0,(1u<<n)-1,initial);unsigned exact=~0u;
        while(!pq.empty()){auto [d,mask,s]=pq.top();pq.pop();if(d!=costs[mask*(limit+1)+s])continue;if(!mask){exact=d;break;}
            for(unsigned i=0;i<n;++i)if(mask>>i&1){auto t=mask^(1u<<i);put(d+1,t,s);if(motes[i]<s)put(d,t,s+motes[i]);}
            for(U x=1;x<s;++x)put(d+1,mask,s+x);
        }ck(mote_edit_count(initial,motes)==exact);
    }
    std::vector<PerishableLot> huge{ {0,UINT64_MAX,UINT64_MAX},{UINT64_MAX,UINT64_MAX,1} };ck(consume_perishable_lots(huge)==UINT64_MAX);
    std::vector<U> a{0,UINT32_MAX,UINT32_MAX};auto [price,target]=paired_increment_equalization(a,100,1);ck(target==2*L(UINT32_MAX)&&price==2*L(UINT32_MAX));
    std::vector<L> l{UINT64_MAX};auto split=kth_largest_midpoint_split(l,UINT64_MAX);ck(split && split->first==0 && split->second==0);
    std::vector<std::uint8_t> big(300,3);auto expected=expected_plate_draws(big);ck(expected>900 && expected<5000);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
