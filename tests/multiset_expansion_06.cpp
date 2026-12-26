#include "daily/algorithm/ScoreFrequencyClasses.hpp"
#include "daily/algorithm/UniformGrowthHarvest.hpp"
#include "daily/algorithm/OptimalAgreeingDice.hpp"
#include "daily/algorithm/ExchangeableNestLabels.hpp"
#include "daily/algorithm/IntegralAverageSubsetCount.hpp"
#include "daily/algorithm/JointStockTwoRecipes.hpp"
#include "daily/algorithm/SingleOrJointOrders.hpp"
#include "daily/algorithm/ThreeNoteExactCount.hpp"
#include "daily/algorithm/ProcessorStartupGroups.hpp"
#include "daily/algorithm/DisjointEqualSumBarter.hpp"
#include "daily/algorithm/BoundedDiameterGroups.hpp"
#include "daily/algorithm/NextLowerExistingLevel.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <set>
using namespace eez::daily;
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;
int main(){
    unsigned checks=0;auto ck=[&](bool v){assert(v);++checks;};std::mt19937 g(61331);auto rand=[&](U s){return U(g()%s);};
    for(U test=0;test<500;++test){
        U n=1+rand(8);std::vector<std::int64_t> points(n);ScoreFrequencyClasses scoreboard(n);
        UniformGrowthHarvest garden;std::vector<L> plants;ExchangeableNests nests(n);std::vector<std::size_t> loc(n);std::iota(loc.begin(),loc.end(),std::size_t{0});
        for(U q=0;q<26;++q){
            U i=rand(n),j=rand(n);int d=int(rand(20))-10;points[i]+=d;
            ck(scoreboard.change(i,d)==std::set<std::int64_t>(points.begin(),points.end()).size());
            ck(scoreboard.score(i)==points[i] && scoreboard.frequency(points[j])==std::size_t(std::count(points.begin(),points.end(),points[j])));
            U type=rand(3),v=rand(10);
            if(type==0){plants.insert(plants.end(),v,0);garden.plant(v);}
            else if(type==1){for(auto& h:plants)h+=v;garden.grow(v);}
            else{auto old=plants.size();std::erase_if(plants,[&](auto h){return h>=v;});ck(garden.harvest(v)==old-plants.size());}
            ck(garden.size()==plants.size());
            if(rand(2)){nests.move(i,j);loc[i]=j;}else{nests.swap_contents(i,j);for(auto&x:loc){if(x==i)x=j;else if(x==j)x=i;}}
            for(U who=0;who<n;++who)ck(nests.nest_of(who)==loc[who]);
        }
        std::vector<std::vector<I>> dice(n);for(auto& die:dice){die.resize(1+rand(7));for(auto&x:die)x=int(rand(7))-3;}
        auto p=best_agreeing_dice(dice);ck(bool(p)==(n>=2));if(p){
            U a=0,b=1,ii=0,jj=1;for(U i=0;i<n;++i)for(U j=i+1;j<n;++j){U x=0,y=0;for(auto l:dice[i])for(auto r:dice[j]){++y;x+=l==r;}
                if(x*b>a*y){a=x;b=y;ii=i;jj=j;}}
            ck(ii==p->i && jj==p->j && p->numerator*b==p->denominator*a && std::gcd(p->numerator,p->denominator)==1);}
        auto mod=1+rand(300);unsigned average=0;
        for(unsigned mask=1;mask<(1u<<n);++mask){std::int64_t s=0;for(U i=0;i<n;++i)if(mask>>i&1)s+=points[i];average+=!(s%std::popcount(mask));}
        ck(integer_average_subset_count(points,mod)==average%mod);
        std::vector<U> stock(n),a(n),b(n);for(U i=0;i<n;++i){stock[i]=rand(13);a[i]=rand(4);b[i]=rand(4);}
        auto mix=two_recipe_stock(stock,a,b);bool finite=*std::max_element(a.begin(),a.end()) && *std::max_element(b.begin(),b.end());ck(bool(mix)==finite);
        if(finite){unsigned best=0;auto can=[&](U x,U y){for(U i=0;i<n;++i)if(x*a[i]+y*b[i]>stock[i])return false;return true;};
            for(U x=0;x<=12;++x)for(U y=0;y<=12;++y)if(can(x,y))best=std::max(best,x+y);
            ck(mix->first+mix->second==best && can(mix->first,mix->second));}
        U a0=rand(9),b0=rand(9),pa=rand(10),pb=rand(10),pc=rand(10);
        auto buy=single_or_joint_orders(a0,b0,pa,pb,pc);U mincost=UINT32_MAX;
        for(U x=0;x<=a0;++x)for(U y=0;y<=b0;++y)for(U z=0;z<=std::max(a0,b0);++z)if(x+z>=a0 && y+z>=b0)mincost=std::min(mincost,x*pa+y*pb+z*pc);
        ck(buy.cost==mincost && buy.a+buy.pairs>=a0 && buy.b+buy.pairs>=b0 && buy.a*pa+buy.b*pb+buy.pairs*pc==mincost);
        std::set<U> kinds;while(kinds.size()<3)kinds.insert(1+rand(15));std::array<U,3> den;std::copy(kinds.begin(),kinds.end(),den.begin());std::shuffle(den.begin(),den.end(),g);
        U qty=rand(15),total=rand(90),valid=0;for(U x=0;x<=qty;++x)for(U y=0;y<=qty-x;++y)valid+=x*den[0]+y*den[1]+(qty-x-y)*den[2]==total;
        auto notes=three_note_count(den,qty,total);ck(notes.count==valid && bool(notes.example)==bool(valid));
        if(valid){auto x=*notes.example;ck(x[0]+x[1]+x[2]==qty&&x[0]*den[0]+x[1]*den[1]+x[2]*den[2]==total);}
        std::vector<std::pair<U,U>> proc(1+rand(4));for(auto& [start,slots]:proc){start=rand(6);slots=rand(4);}
        std::vector<U> durations(rand(7));for(auto& d:durations)d=rand(10);
        auto assign=[&](auto&rec,U j,U now)->U{
            if(j==durations.size())return now;
            U best=UINT32_MAX;for(auto& [s,cap]:proc)if(cap){--cap;best=std::min(best,rec(rec,j+1,std::max(now,s+durations[j])));++cap;}
            return best;
        };
        U finish=assign(assign,0,0);auto result=assign_startup_slots(proc,durations);ck(bool(result)==(finish!=UINT32_MAX));
        if(result){ck(result->finish==finish && result->owner.size()==durations.size());std::vector<U> load(proc.size());
            for(U j=0;j<durations.size();++j){auto who=result->owner[j];ck(who<proc.size() && ++load[who]<=proc[who].second && proc[who].first+durations[j]<=finish);}}
        std::vector<I> values(n);for(auto& v:values)v=int(rand(12))-6;
        bool edge=false;for(U i=0;i<n;++i)for(U j=0;j<i;++j)for(U s=0;s<n;++s)for(U t=0;t<s;++t){
            if(i!=s && i!=t && j!=s && j!=t)edge|=(values[i]+values[j]==values[s]+values[t]);}
        auto barter=equal_sum_barter(values);ck(bool(barter)==edge);if(barter){auto w=*barter;ck(std::set<std::size_t>(w.begin(),w.end()).size()==4 && values[w[0]]+values[w[1]]==values[w[2]]+values[w[3]]);}
        U k=rand(7);std::vector<unsigned> groups(1u<<n,n+1);groups[0]=0;for(U m=1;m<groups.size();++m){for(U s=m;s;s=(s-1)&m){int lo=100,hi=-100;for(U i=0;i<n;++i)if(s>>i&1){lo=std::min(lo,values[i]);hi=std::max(hi,values[i]);}
                if(hi-lo<=int(k))groups[m]=std::min(groups[m],groups[m^s]+1);}}
        auto partition=bounded_width_groups(values,k);ck(*std::max_element(partition.begin(),partition.end())+1==groups.back());
        for(U i=0;i<n;++i)for(U j=0;j<i;++j)if(partition[i]==partition[j])ck(std::abs(values[i]-values[j])<=int(k));
        U steps=0;auto v=values;for(;;){auto h=std::max_element(v.begin(),v.end());I second=INT32_MIN;bool found=false;for(auto x:v)if(x<*h){found=true;second=std::max(second,x);}if(!found)break;*h=second;++steps;}
        ck(next_lower_equalization_steps(values)==steps);
    }
    UniformGrowthHarvest all;all.plant(UINT64_MAX);all.grow(UINT64_MAX);ck(all.harvest(UINT64_MAX)==UINT64_MAX);
    ScoreFrequencyClasses s(1,INT64_MAX);bool exc=false;try{s.change(0,1);}catch(const std::overflow_error&){exc=true;}ck(exc && s.score(0)==INT64_MAX && s.classes()==1);
    auto notes=three_note_count({1,2,3},1000000000U,2000000000);ck(notes.count==500000001);
    auto deal=single_or_joint_orders(UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,0);ck(deal.cost==0);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
