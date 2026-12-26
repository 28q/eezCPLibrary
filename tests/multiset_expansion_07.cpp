#include "daily/algorithm/StrictWinningAssignments.hpp"
#include "daily/algorithm/HighRewardRestDays.hpp"
#include "daily/algorithm/FirstRepeatFlowerValue.hpp"
#include "daily/algorithm/SquareRectangleStickStock.hpp"
#include "daily/algorithm/DisplayGiftOrCash.hpp"
#include "daily/algorithm/DecimalGrowthPopulation.hpp"
#include "daily/algorithm/MajorityDominantRunner.hpp"
#include "daily/algorithm/AdversarialCountdownRemovals.hpp"
#include "daily/algorithm/LimitedGrowthMultipliers.hpp"
#include "daily/algorithm/RewardQuestCooldown.hpp"
#include "daily/algorithm/FirstSpecialPricePurchases.hpp"
#include "daily/algorithm/ExactFixedSizeMixture.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>
using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using V=std::vector<U>;
int main(){
    unsigned checks=0;auto ck=[&](bool v){assert(v);++checks;};std::mt19937 gen(72302);auto rnd=[&](U lim){return U(gen()%lim);};
    for(U it=0;it<420;++it){
        U n=1+rnd(6),d=rnd(8),mod=1+rnd(100);std::vector<I> left(n),right(n);for(auto&x:left)x=int(rnd(6))-3;for(auto&x:right)x=int(rnd(6))-3;
        V ord(n);std::iota(ord.begin(),ord.end(),0u);U match=0;
        do{bool ok=true;for(U i=0;i<n;++i)ok&=left[ord[i]]>right[i];match+=ok;}while(std::next_permutation(ord.begin(),ord.end()));
        ck(strict_winning_assignments(left,right,mod)==match%mod);
        V rewards(n);for(auto&x:rewards)x=rnd(9);U rest=rnd(4),limit=rnd(8);
        auto chat=[&](auto&rec,U day,U unused)->U{
            if(day>=d||!unused)return 0;
            U best=rec(rec,day+1,unused);
            for(U i=0;i<n;++i)if(unused>>i&1)best=std::max(best,rewards[i]+rec(rec,day+1+(rewards[i]>limit?rest:0),unused^(1u<<i)));
            return best;
        };
        ck(max_rest_day_rewards(rewards,d,limit,rest)==chat(chat,0,(1u<<n)-1));
        std::vector<std::pair<U,U>> flowers(n);for(auto&[x,y]:flowers){x=rnd(8);y=rnd(8);}
        auto flower=[&](auto&rec,U i,U need)->U{
            if(i==n)return need?0:0;
            U best=0;for(U k=0;k<=need;++k)if(i+1<n || k==need)best=std::max(best,(k?flowers[i].first+(k-1)*flowers[i].second:0)+rec(rec,i+1,need-k));
            return best;
        };
        auto f=best_flower_multibuy(flowers,d);ck(f && f->value==flower(flower,0,d) && std::accumulate(f->counts.begin(),f->counts.end(),0u)==d);
        U val=0;for(U i=0;i<n;++i)if(f->counts[i])val+=flowers[i].first+(f->counts[i]-1)*flowers[i].second;ck(val==f->value);
        ShapeStickStock stock;V mult(4);
        for(U t=0;t<20;++t){U j=rnd(4),delta=rnd(5);if(rnd(2)){mult[j]+=delta;stock.add(j+1,delta);}else{bool can=delta<=mult[j];ck(stock.remove(j+1,delta)==can);if(can)mult[j]-=delta;}
            U sq=rnd(4),rect=rnd(4);auto build=[&](auto&rec,U a,U b)->bool{
                if(!a && !b)return true;
                if(a){for(auto& c:mult)if(c>=4){c-=4;bool ok=rec(rec,a-1,b);c+=4;if(ok)return true;}return false;}
                for(U i=0;i<mult.size();++i)if(mult[i]>=2){mult[i]-=2;
                    for(U j=i;j<mult.size();++j)if(mult[j]>=2){mult[j]-=2;bool ok=rec(rec,0,b-1);mult[j]+=2;if(ok){mult[i]+=2;return true;}}
                    mult[i]+=2;}
                return false;
            };
            ck(stock.can_make(sq,rect)==build(build,sq,rect));
        }
        auto price=rewards;std::sort(price.begin(),price.end());std::vector<std::size_t> asks(1+rnd(5));for(auto&x:asks)x=rnd(n);
        auto present=[&](auto&rec,U p,U used)->U{if(p==asks.size())return 0;U best=price[asks[p]]+rec(rec,p+1,used);
            for(U j=0;j<=asks[p];++j)if(!(used>>j&1))best=std::min(best,price[j]+rec(rec,p+1,used|(1u<<j)));
            return best;
        };
        auto plan=gift_or_cash(price,asks);ck(plan.cost==present(present,0,0));U cost=0,used=0;
        for(U i=0;i<asks.size();++i){if(plan.gift[i]){auto j=*plan.gift[i];ck(j<=asks[i] && !(used>>j&1));used|=1u<<j;cost+=price[j];}else cost+=price[asks[i]];}
        ck(cost==plan.cost);
        std::vector<std::uint8_t> digits(n);for(auto&x:digits)x=rnd(10);U steps=rnd(35);DecimalGrowthPopulation growth(steps,mod);
        auto evolved=digits;for(U step=0;step<steps;++step){std::vector<std::uint8_t> next;for(auto x:evolved)if(x==9){next.push_back(1);next.push_back(0);}else next.push_back(x+1);evolved.swap(next);}
        ck(growth.total(digits,steps)==evolved.size()%mod);
        U dimensions=1+rnd(7);std::vector<std::vector<I>> rows(n,std::vector<I>(dimensions));for(auto& row:rows)for(auto&v:row)v=rnd(5);
        std::optional<std::size_t> dominant;
        for(U i=0;i<n;++i){bool ok=true;for(U j=0;j<n;++j)if(i!=j){U yes=0;for(U k=0;k<dimensions;++k)yes+=rows[i][k]<rows[j][k];ok&=2*yes>dimensions;}if(ok)dominant=i;}
        ck(majority_dominant_runner(rows)==dominant);
        V masses(n);for(auto& x:masses)x=rnd(10);auto game=[&](auto&rec,V a,U t)->bool{
            if(!t)return true;
            for(U i=0;i<a.size();++i)if(a[i]<=t){auto next=a;next.erase(next.begin()+i);if(next.empty()){if(t==1)return true;continue;}
                bool all=true;for(auto& x:next){x+=t;bool ok=rec(rec,next,t-1);x-=t;if(!ok){all=false;break;}}if(all)return true;}
            return false;
        };
        U kg=0;for(U k=1;k<=n;++k)if(game(game,masses,k))kg=k;ck(max_guaranteed_countdown(masses)==kg);
        U init=rnd(6);std::map<std::tuple<U,U,U,U>,U> cache;
        auto grow=[&](auto&rec,U unused,U str,U two,U three)->U{
            str=std::min(str,10u);auto key=std::tuple{unused,str,two,three};if(auto it=cache.find(key);it!=cache.end())return it->second;
            U best=0;for(U i=0;i<n;++i)if((unused>>i&1) && masses[i]<str)best=std::max(best,1+rec(rec,unused^(1u<<i),str+masses[i]/2,two,three));
            if(two)best=std::max(best,rec(rec,unused,2*str,two-1,three));
            if(three)best=std::max(best,rec(rec,unused,3*str,two,three-1));
            return cache[key]=best;
        };
        ck(max_three_boost_absorptions(init,masses)==grow(grow,(1u<<n)-1,init,2,1));
        U target=rnd(26);auto actual=longest_reward_cooldown(rewards,d,target);using Kind=QuestCooldown::Kind;
        if(it<210){std::vector<int> last(n,-100);int good=-1;
            for(U k=0;k<=d;++k){auto reward=[&](auto&rec,U day)->U{if(day==d)return 0;U best=rec(rec,day+1);
                for(U i=0;i<n;++i)if(int(day)-last[i]>int(k)){auto save=last[i];last[i]=int(day);best=std::max(best,rewards[i]+rec(rec,day+1));last[i]=save;}
                return best;
            };
            if(reward(reward,0)>=target)good=int(k);}
            ck((good<0&&actual.kind==Kind::impossible)||(good==int(d)&&actual.kind==Kind::unlimited)||(good>=0&&good<int(d)&&actual.kind==Kind::finite&&actual.days==U(good)));
        }
        std::vector<std::pair<U,U>> shop(n);for(auto&[x,y]:shop){x=rnd(11);y=rnd(11);}U budget=rnd(24),cnt=0;
        for(U m=1;m<(1u<<n);++m)for(U i=0;i<n;++i)if(m>>i&1){U cost=shop[i].first;for(U j=0;j<n;++j)if(j!=i && (m>>j&1))cost+=shop[j].second;if(cost<=budget)cnt=std::max(cnt,U(std::popcount(m)));}
        auto bought=special_first_purchases(shop,budget);U spend=0,mask=0;for(auto i:bought){ck(i<n && !(mask>>i&1));spend+=mask?shop[i].second:shop[i].first;mask|=1u<<i;}ck(cnt==bought.size() && spend<=budget);
        std::vector<std::pair<U,U>> mixture(n);for(auto&[w,p]:mixture){w=1+rnd(200);p=rnd(101);}U k=1+rnd(n);L a=0,b=1;
        for(U m=0;m<(1u<<n);++m)if(U(std::popcount(m))==k){L x=0,y=0;for(U j=0;j<n;++j)if(m>>j&1){x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}
            if(x*b>a*y){a=x;b=y;}}
        auto exact=best_fixed_size_mixture(mixture,k);ck(exact.numerator*b==a*exact.denominator && std::gcd(exact.numerator,exact.denominator)==1 && exact.indices.size()==k);
        L x=0,y=0;mask=0;for(auto j:exact.indices){ck(!(mask>>j&1));mask|=1u<<j;x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}ck(x*exact.denominator==y*exact.numerator);
    }
    ShapeStickStock huge;huge.add(1,UINT64_MAX);ck(huge.can_make(UINT64_MAX/4,0) && !huge.can_make(UINT64_MAX,UINT64_MAX));
    std::vector<std::pair<U,U>> mix{ {UINT32_MAX,99},{UINT32_MAX-1,100},{UINT32_MAX-2,100} };auto z=best_fixed_size_mixture(mix,2);ck(z.numerator==100 && z.denominator==1);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
