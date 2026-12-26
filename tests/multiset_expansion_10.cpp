#include "daily/algorithm/StableGapBridges.hpp"
#include "daily/algorithm/RankedQuartersPursuit.hpp"
#include "daily/algorithm/RisingDailyStorePrices.hpp"
#include "daily/algorithm/ExtremeOneOrTwoDisposals.hpp"
#include "daily/algorithm/PriorityQuantumCompletions.hpp"
#include "daily/algorithm/ExactTwoComponentPurchase.hpp"
#include "daily/algorithm/CompleteSeriesBonuses.hpp"
#include "daily/algorithm/StickTriangleProfiles.hpp"
#include "daily/algorithm/ChangingOutputLeaders.hpp"
#include "daily/algorithm/TwoChoicePrioritySuffix.hpp"
#include "daily/algorithm/WeightedCompletionDishes.hpp"
#include "daily/algorithm/RoundWeightedPairScores.hpp"
#include <bit>
#include <iostream>
#include <random>
using U=std::uint32_t;using L=std::uint64_t;using W=std::int64_t;using I=std::int32_t;using namespace eez::daily;
static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error("bag operations packet 10 check "+std::to_string(checks));}
int main(){
    std::mt19937 r(10100867);auto rd=[&](U n)->U{return r()%n;};
    for(U z=0;z<1000;++z){
        std::vector<W> a(rd(7));for(auto&x:a)x=rd(10);U d=1+rd(5),budget=rd(5);std::size_t best=a.empty()?0:a.size();
        for(U mask=0;mask<(1U<<10);++mask)if(U(std::popcount(mask))<=budget){auto s=a;for(U i=0;i<10;++i)if(mask>>i&1)s.push_back(i);std::sort(s.begin(),s.end());
            std::size_t cnt=s.empty()?0:1;for(std::size_t i=1;i<s.size();++i)cnt+=s[i]-s[i-1]>d;best=std::min(best,cnt);}
        auto bridges=stable_gap_bridges(a,d,budget);ck(bridges.groups==best);L spend=0;for(auto [l,h,k]:bridges.bridged){ck(h>l && (L(h-l)-1)/d==k);spend+=k;}ck(spend<=budget);
        U n=rd(9),max_score=rd(8);std::vector<U> mine(n),op(n);for(auto&x:mine)x=rd(max_score+1);for(auto&x:op)x=rd(max_score+1);
        auto quest=ranked_quarters_pursuit(mine,op,max_score);auto score=[](auto s){std::sort(s.rbegin(),s.rend());s.resize(s.size()-s.size()/4);return std::accumulate(s.begin(),s.end(),L(0));};
        U additions=0;while(score(mine)<score(op)){mine.push_back(max_score);op.push_back(0);++additions;}ck(quest==additions);
        std::vector<U> prices(rd(8));for(auto&x:prices)x=rd(10);U limit=rd(16);L count=0;for(U day=0;day<=limit;++day){U largest=0;for(U mask=0;mask<(1U<<prices.size());++mask){U cash=0;
            for(std::size_t i=0;i<prices.size();++i)if(mask>>i&1)cash+=prices[i]+day;
            if(cash<=limit)largest=std::max(largest,U(std::popcount(mask)));}count+=largest;}ck(rising_daily_purchase_count(prices,limit)==count);
        std::vector<I> small(rd(10));for(auto&x:small)x=I(rd(11))-6;U k=rd(11);auto dispose=[&](auto&& self,auto bag,U steps)->std::optional<W>{if(!steps)return std::accumulate(bag.begin(),bag.end(),W(0));if(bag.empty())return std::nullopt;
            auto x=bag;x.pop_back();auto opt=self(self,x,steps-1);if(bag.size()>=2){bag.erase(bag.begin(),bag.begin()+2);auto f=self(self,bag,steps-1);if(f&&(!opt||*opt<*f))opt=f;}return opt;};
        auto got=extreme_one_two_disposals(small,k);std::sort(small.begin(),small.end());auto val=dispose(dispose,small,k);ck(bool(val)==bool(got));if(got){ck(got->retained==*val);U t=U(got->doubles);ck(2*t<=small.size() && small.size()-(k-t)>=2*t && std::accumulate(small.begin()+2*t,small.end()-(k-t),W(0))==got->retained);}
        std::vector<L> work(rd(10));for(auto&x:work)x=1+rd(35);k=1+rd(8);auto order=priority_quantum_completions(work,k);std::vector<std::size_t> by;
        while(by.size()<work.size()){auto i=std::size_t(std::max_element(work.begin(),work.end())-work.begin());work[i]-=std::min<L>(k,work[i]);if(!work[i])by.push_back(i);}ck(order==by);
        std::vector<TwoComponentPack> packs(rd(10));for(auto&v:packs)v={std::uint16_t(rd(6)),std::uint16_t(rd(6)),rd(8)};auto ra=std::uint16_t(1+rd(4)),rb=std::uint16_t(1+rd(4));std::optional<L> cheap;
        for(U mask=1;mask<(1U<<packs.size());++mask){L x=0,y=0,cost=0;for(U i=0;i<packs.size();++i)if(mask>>i&1){x+=packs[i].a;y+=packs[i].b;cost+=packs[i].cost;}if(x&&y&&x*rb==y*ra&&(!cheap||*cheap>cost))cheap=cost;}ck(exact_two_component_purchase(packs,ra,rb)==cheap);
        std::vector<BonusSeries> tasks(rd(6));for(auto&t:tasks)t={1+rd(4),rd(6),rd(8)};U target=rd(55);std::optional<L> minq;
        auto ask=[&](auto&&self,U i,L q,L pts)->void{if(i==tasks.size()){if(pts>=target&&(!minq||*minq>q))minq=q;return;}auto t=tasks[i];for(U solved=0;solved<=t.count;++solved)self(self,i+1,q+solved,pts+solved*t.points+(solved==t.count?t.bonus:0));};ask(ask,0,0,0);
        auto bonus=complete_series_bonuses(tasks,target);ck(bool(bonus)==bool(minq));if(bonus){ck(bonus->problems==*minq);L num=0,pts=0;for(U i=0;i<tasks.size();++i){auto c=bonus->solved[i];ck(c<=tasks[i].count);num+=c;pts+=c*tasks[i].points+(c==tasks[i].count?tasks[i].bonus:0);}ck(num==*minq&&pts>=target);}
        std::vector<U> sticks(rd(13));for(auto&s:sticks)s=1+rd(20);StickAngleCounts cnt{};for(U i=0;i<sticks.size();++i)for(U j=i+1;j<sticks.size();++j)for(U k=j+1;k<sticks.size();++k){std::array<L,3>b{sticks[i],sticks[j],sticks[k]};std::sort(b.begin(),b.end());
            if(b[0]+b[1]<=b[2])++cnt.invalid;else if(b[0]*b[0]+b[1]*b[1]==b[2]*b[2])++cnt.right;else if(b[0]*b[0]+b[1]*b[1]>b[2]*b[2])++cnt.acute;else ++cnt.obtuse;}
        auto tri=stick_triangle_profiles(sticks);ck(tri.acute==cnt.acute&&tri.obtuse==cnt.obtuse&&tri.invalid==cnt.invalid&&tri.right==cnt.right);
        n=1+rd(7);bool base=rd(2);ChangingOutputLeaders board(n,5,base);std::vector<W> vals(n+base,5);auto leaders=[&](){std::set<std::size_t>s;auto h=*std::max_element(vals.begin(),vals.end());for(std::size_t i=0;i<vals.size();++i)if(vals[i]==h)s.insert(i);return s;};
        for(U step=0;step<14;++step){auto old=leaders();U i=rd(n);I delta=I(rd(9))-4;vals[i]+=delta;ck(board.change(i,delta)==(old!=leaders()));ck(board.top()==*std::max_element(vals.begin(),vals.end()));}
        std::vector<std::pair<std::size_t,std::size_t>> pref(rd(20));U m=1+rd(8);for(auto&[a,b]:pref){a=rd(m);b=rd(m);}auto cereals=two_choice_priority_suffix(m,pref);
        for(U start=0;start<pref.size();++start){std::vector<bool> used(m);for(U i=start;i<pref.size();++i){auto [a,b]=pref[i];if(!used[a])used[a]=true;else if(!used[b])used[b]=true;}ck(cereals[start]==std::size_t(std::count(used.begin(),used.end(),true)));}
        std::vector<I>dishes(rd(7));for(auto&x:dishes)x=I(rd(17))-8;std::vector<U>perm(dishes.size());std::iota(perm.begin(),perm.end(),0U);W bestscore=0;
        do{W total=0;for(std::size_t i=0;i<perm.size();++i){total+=W(i+1)*dishes[perm[i]];bestscore=std::max(bestscore,total);}}while(std::next_permutation(perm.begin(),perm.end()));
        auto plate=weighted_completion_dishes(dishes);ck(plate.score==L(bestscore));W replay=0;std::set<std::size_t> ids;for(std::size_t i=0;i<plate.order.size();++i){ck(ids.insert(plate.order[i]).second);replay+=W(i+1)*dishes[plate.order[i]];}ck(replay==bestscore);
    }
    for(U z=0;z<500;++z){std::vector<U>a(2*rd(5));for(auto&x:a)x=1+rd(20);L best=0;std::vector<U> gains;
        auto matching=[&](auto&&self,U mask)->void{if(!mask){auto g=gains;std::sort(g.begin(),g.end());L v=0;for(U i=0;i<g.size();++i)v+=L(i+1)*g[i];best=std::max(best,v);return;}U i=U(std::countr_zero(mask));for(U j=i+1;j<a.size();++j)if(mask>>j&1){gains.push_back(std::gcd(a[i],a[j]));self(self,mask^(1U<<i)^(1U<<j));gains.pop_back();}};
        matching(matching,(1U<<a.size())-1);auto plan=round_weighted_pair_scores(a);ck(plan.score==best);U used=0;L v=0;for(U r=0;r<plan.rounds.size();++r){auto [i,j]=plan.rounds[r];ck(i!=j && i<a.size()&&j<a.size() && !(used>>i&1)&&!(used>>j&1));used|=(1U<<i)|(1U<<j);v+=L(r+1)*std::gcd(a[i],a[j]);}ck(v==best&&used==(1U<<a.size())-1);}
    std::vector<W> wide{INT64_MIN,INT64_MAX};ck(stable_gap_bridges(wide,1,UINT64_MAX-1).groups==1);ck(stable_gap_bridges(wide,1,UINT64_MAX-2).groups==2);
    std::vector<U>edge{UINT32_MAX,UINT32_MAX,UINT32_MAX};ck(stick_triangle_profiles(edge).acute==1);ChangingOutputLeaders edgeboard(1,INT64_MAX);bool threw=false;try{edgeboard.change(0,1);}catch(std::overflow_error const&){threw=true;}ck(threw&&edgeboard.top()==INT64_MAX);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
