#include "daily/algorithm/CappedCheckoutLanes.hpp"
#include "daily/algorithm/ExercisePlateStackMoves.hpp"
#include "daily/algorithm/FreshBatchServiceOrders.hpp"
#include "daily/algorithm/TeachOneSharedLanguage.hpp"
#include "daily/algorithm/BaseDoubleToppingCost.hpp"
#include "daily/algorithm/ShoppingOfferBaskets.hpp"
#include "daily/algorithm/PositionalBallotRankings.hpp"
#include "daily/algorithm/WeightQuotaTalentRatio.hpp"
#include "daily/algorithm/RankedTeamBuildingCount.hpp"
#include "daily/algorithm/NearestSpareIntegerSeats.hpp"
#include "daily/algorithm/NthPeriodicServiceStart.hpp"
#include "daily/algorithm/CompleteTwoDistanceMarks.hpp"
#include <bit>
#include <iostream>
#include <random>
using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using W=std::int64_t;using I=std::int32_t;
static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error("bag test packet 12 check "+std::to_string(checks));}
int main(){
    std::mt19937 rng(128272);auto rd=[&](U n)->U{return rng()%n;};
    for(U z=0;z<670;++z){
        std::vector<CheckoutLane> lanes(rd(6));for(auto&x:lanes)x={rd(6),1+rd(4),rd(6)};U robots=rd(5),goal=rd(13);std::optional<L> earliest;
        for(U t=0;t<28&&!earliest;++t){for(U mask=0;mask<(1U<<lanes.size());++mask)if(U(std::popcount(mask))<=robots){U finished=0;for(U i=0;i<lanes.size();++i)if(mask>>i&1){auto x=lanes[i];for(U j=1;j<=x.capacity;++j)finished+=x.setup+x.per_item*j<=t;}if(finished>=goal){earliest=t;break;}}}
        ck(earliest_capped_checkout(lanes,robots,goal)==earliest);
        U exercises=rd(6),w=1+rd(3);std::vector<std::vector<U>> counts(exercises,std::vector<U>(w));for(auto& row:counts){U num=rd(6);while(num--)++row[rd(w)];}
        std::map<std::vector<U>,U> states{{{},0}};for(auto const&row:counts){std::vector<U> flat;for(U i=0;i<w;++i)for(U k=0;k<row[i];++k)flat.push_back(i);std::map<std::vector<U>,U> next;
            do{U best=999;for(auto const&[old,cost]:states){std::size_t p=0;while(p<std::min(old.size(),flat.size())&&old[p]==flat[p])++p;best=std::min(best,cost+U(old.size()+flat.size()-2*p));}next[flat]=best;}while(std::next_permutation(flat.begin(),flat.end()));states=std::move(next);}
        U actions=999;for(auto const&[s,c]:states)actions=std::min(actions,c+U(s.size()));ck(exercise_plate_stack_moves(counts)==actions);
        std::vector<U> groups(rd(8));for(auto&s:groups)s=1+rd(8);U box=1+rd(6);auto fresh=fresh_batch_service_orders(groups,box);std::vector<U> permutation=groups;std::sort(permutation.begin(),permutation.end());U happy=0;
        auto freshness=[&](auto const& g){U used=0,ok=0;for(auto num:g){ok+=used%box==0;used+=num;}return ok;};do{happy=std::max(happy,freshness(permutation));}while(std::next_permutation(permutation.begin(),permutation.end()));ck(fresh.happy==happy);
        std::vector<bool> vis(groups.size());std::vector<U> replay;for(auto id:fresh.order){ck(id<groups.size()&&!vis[id]);vis[id]=true;replay.push_back(groups[id]);}ck(replay.size()==groups.size()&&freshness(replay)==happy);
        U n=rd(7),langs=rd(5);std::vector<std::vector<std::size_t>> know(n);std::vector<U> masks(n);for(U i=0;i<n;++i){masks[i]=rd(1U<<langs);for(U j=0;j<langs;++j)if(masks[i]>>j&1)know[i].push_back(j);}
        std::vector<std::pair<std::size_t,std::size_t>> friends_;for(U i=0;i<n;++i)for(U j=i+1;j<n;++j)if(rd(3)==0)friends_.emplace_back(i,j);
        auto works=[&](auto const& m){for(auto [i,j]:friends_)if(!(m[i]&m[j]))return false;return true;};std::optional<U> least;if(works(masks))least=0;
        for(U l=0;l<langs;++l)for(U t=0;t<(1U<<n);++t){auto m=masks;for(U i=0;i<n;++i)if(t>>i&1)m[i]|=1U<<l;if(works(m)&&(!least||U(std::popcount(t))<*least))least=U(std::popcount(t));}
        auto teach=teach_one_shared_language(langs,know,friends_);ck(bool(teach)==bool(least));if(teach){ck(teach->teach.size()==*least);if(teach->language)for(auto i:teach->teach)masks.at(i)|=1U<<*teach->language;ck(works(masks));}
        std::vector<U>base(rd(5)),topping(rd(8));for(auto&c:base)c=rd(13);for(auto&c:topping)c=rd(8);U target=rd(40);auto dessert=base_double_topping_cost(base,topping,target);
        std::optional<U> near;auto dist=[&](U v){return v<target?target-v:v-target;};auto extra=[&](auto&&self,U i,U cost)->void{if(i==topping.size()){if(!near||dist(cost)<dist(*near)||(dist(cost)==dist(*near)&&cost<*near))near=cost;return;}for(U k=0;k<=2;++k)self(self,i+1,cost+k*topping[i]);};for(auto c:base)extra(extra,0,c);
        ck(bool(dessert)==bool(near));if(dessert){ck(dessert->cost==*near);L c=base.at(dessert->base);for(U i=0;i<topping.size();++i){ck(dessert->copies[i]<=2);c+=dessert->copies[i]*topping[i];}ck(c==dessert->cost);}
        n=rd(4);std::vector<U>unit(n),need(n);for(auto&v:unit)v=rd(8);for(auto&v:need)v=rd(4);std::vector<BasketOffer> offers(rd(5));for(auto&o:offers){o.price=rd(12);o.quantities.resize(n);for(auto&q:o.quantities)q=rd(4);}
        auto buy=[&](auto&&self,U idx,auto remaining)->L{if(idx==offers.size()){L cost=0;for(U j=0;j<n;++j)cost+=unit[j]*remaining[j];return cost;}auto const&o=offers[idx];L best=self(self,idx+1,remaining);if(std::any_of(o.quantities.begin(),o.quantities.end(),[](auto x){return x!=0;})){
                for(U copies=1;;++copies){bool ok=true;for(U j=0;j<n;++j)if(o.quantities[j]>remaining[j])ok=false;if(!ok)break;for(U j=0;j<n;++j)remaining[j]-=o.quantities[j];best=std::min(best,copies*o.price+self(self,idx+1,remaining));}}return best;};ck(shopping_offer_baskets(unit,need,offers)==buy(buy,0,need));
        n=rd(7);std::vector<std::vector<std::size_t>> vote(rd(10),std::vector<std::size_t>(n));for(auto&v:vote){std::iota(v.begin(),v.end(),std::size_t(0));std::shuffle(v.begin(),v.end(),rng);}
        auto ranked=positional_ballot_rankings(n,vote);auto before=[&](std::size_t x,std::size_t y){for(U j=0;j<n;++j){int score=0;for(auto const&v:vote){score+=v[j]==x;score-=v[j]==y;}if(score)return score>0;}return x<y;};
        for(std::size_t i=0;i<ranked.order.size();++i){std::size_t ahead=0;for(U y=0;y<n;++y)ahead+=before(y,ranked.order[i]);ck(ahead==i);for(U j=0;j<n;++j){U times=0;for(auto const&v:vote)times+=v[j]==i;ck(ranked.frequency[i][j]==times);}}
        std::vector<std::pair<U,U>> items(rd(9));for(auto&[kg,v]:items){kg=1+rd(9);v=rd(15);}U quota=1+rd(24),scale=1+rd(20);std::optional<L> ratio;
        for(U mask=0;mask<(1U<<items.size());++mask){U kg=0,points=0;for(U i=0;i<items.size();++i)if(mask>>i&1){kg+=items[i].first;points+=items[i].second;}if(kg>=quota){L x=L(points)*scale/kg;if(!ratio||*ratio<x)ratio=x;}}ck(weight_quota_talent_ratio(items,quota,scale)==ratio);
        std::vector<I>own(rd(7)),rival(rd(7));for(auto&v:own)v=I(rd(11))-5;for(auto&v:rival)v=I(rd(11))-5;U k=rd(5),mod=1+rd(40);L comb=0;
        for(U x=0;x<(1U<<own.size());++x)if(U(std::popcount(x))==k)for(U y=0;y<(1U<<rival.size());++y)if(U(std::popcount(y))==k){std::vector<I>a,b;for(U i=0;i<own.size();++i)if(x>>i&1)a.push_back(own[i]);for(U i=0;i<rival.size();++i)if(y>>i&1)b.push_back(rival[i]);std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());bool ok=true;for(U i=0;i<k;++i)ok&=a[i]>b[i];comb+=ok;}
        ck(ranked_team_building_count(own,rival,k,mod)==comb%mod);
        std::vector<std::pair<W,W>> intervals(rd(8));std::set<W> points;for(auto&[lo,hi]:intervals){lo=I(rd(19))-9;hi=lo+rd(8);for(W x=lo;x<=hi;++x)points.insert(x);}NearestSpareIntegerSeats seat(intervals);
        for(U i=0;i<20;++i){W x=I(rd(35))-17;std::optional<W> best;for(auto p:points)if(!best||std::abs(p-x)<std::abs(*best-x))best=p;ck(seat.take(x)==best);if(best)points.erase(*best);}
        std::vector<L> periods(1+rd(6));for(auto&p:periods)p=1+rd(11);U nth=1+rd(33);auto barber=nth_periodic_service_start(periods,nth);std::vector<L> next(periods.size());
        std::size_t who=0;L time=0;for(U round=0;round<nth;++round){who=std::size_t(std::min_element(next.begin(),next.end())-next.begin());time=next[who];next[who]+=periods[who];}ck(barber&&barber->server==who&&barber->time==time);
        U length=1+rd(11),dx=1+rd(length),dy=1+rd(length);std::set<U>orig{0,length};for(U s=1;s<length;++s)if(rd(3)==0)orig.insert(s);auto measure=[&](auto const&m){bool a=false,b=false;for(auto x:m)for(auto y:m)if(x>y){a|=x-y==dx;b|=x-y==dy;}return a&&b;};U low=3;
        for(U extra=0;extra<(1U<<(length+1));++extra)if(U(std::popcount(extra))<low){auto m=orig;for(U i=0;i<=length;++i)if(extra>>i&1)m.insert(i);if(measure(m))low=U(std::popcount(extra));}
        std::vector<U>marks(orig.begin(),orig.end());auto add=complete_two_distance_marks(marks,length,dx,dy);ck(add.size()==low);for(auto x:add){ck(x<=length&&orig.insert(x).second);}ck(measure(orig));
    }
    std::vector<std::pair<W,W>>ends{{INT64_MIN,INT64_MIN},{INT64_MAX,INT64_MAX}};NearestSpareIntegerSeats edge(ends);ck(edge.take(0)==INT64_MAX);ck(edge.take(INT64_MAX)==INT64_MIN);ck(!edge.take(0));
    std::vector<L> periods{1};auto barber=nth_periodic_service_start(periods,UINT64_MAX);ck(barber&&barber->time==UINT64_MAX-1);bool caught=false;try{periods[0]=UINT64_MAX;(void)nth_periodic_service_start(periods,3);}catch(std::overflow_error const&){caught=true;}ck(caught);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
