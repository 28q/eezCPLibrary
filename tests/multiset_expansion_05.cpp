#include "daily/algorithm/ReferenceCopyErrorReduction.hpp"
#include "daily/algorithm/WalletAndTillExchange.hpp"
#include "daily/algorithm/GreedyCoinVariety.hpp"
#include "daily/algorithm/TopTradingHouseCycles.hpp"
#include "daily/algorithm/LargestRemainderSeats.hpp"
#include "daily/algorithm/TransferableRunoffBallots.hpp"
#include "daily/algorithm/OneDrinkFruitFeast.hpp"
#include "daily/algorithm/DisjointPreferencePairCount.hpp"
#include "daily/algorithm/IncreasingMultibagSelections.hpp"
#include "daily/algorithm/TopPairSumReceipts.hpp"
#include "daily/algorithm/TwoRuleCardDuel.hpp"
#include "daily/algorithm/MarketClearingPrice.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using V=std::vector<U>;
int main(){
    unsigned count=0;auto check=[&](bool v){assert(v);++count;};std::mt19937 mt(53009);
    auto next=[&](U k){return U(mt()%k);};
    for(unsigned rep=0;rep<550;++rep){
        unsigned n=1+next(6),m=next(5),k=next(n+1);
        std::vector<std::pair<I,I>> ab(n);for(auto&[a,b]:ab){a=int(next(12))-6;b=int(next(12))-6;}
        std::vector<I> ref(m);for(auto&v:ref)v=int(next(12))-6;
        auto cost=[&](auto& rec,U i,U left)->U{if(i==n)return 0;const auto [a,b]=ab[i];
            U best=U(std::abs(a-b))+rec(rec,i+1,left);if(left)for(auto v:ref)best=std::min(best,U(std::abs(v-b))+rec(rec,i+1,left-1));
            return best;
        };
        auto copy=reduce_by_reference_copy(ab,ref,k);check(copy.error==cost(cost,0,k) && copy.copies.size()<=k);
        std::set<std::size_t> changed;for(auto [i,v]:copy.copies){check(changed.insert(i).second && std::find(ref.begin(),ref.end(),v)!=ref.end());ab[i].first=v;}
        L err=0;for(auto [a,b]:ab)err+=std::abs(a-b);check(err==copy.error);
        std::vector<std::pair<U,U>> wallet;V till,coins;U sum=0;for(U j=0;j<next(4)+1;++j){U d=1+next(6),c=next(3);wallet.emplace_back(d,c);for(U z=0;z<c;++z)coins.push_back(d);sum+=d*c;}
        for(U j=0;j<m;++j)till.push_back(1+next(6));
        U price=next(22);std::vector<int> back(sum+1,-1);std::queue<U> queue;back[0]=0;queue.push(0);
        while(!queue.empty()){auto x=queue.front();queue.pop();for(auto v:till)if(x+v<=sum && back[x+v]<0){back[x+v]=back[x]+1;queue.push(x+v);}}
        std::optional<std::pair<L,U>> bestpay;
        for(unsigned mask=0;mask<(1u<<coins.size());++mask){U paid=0;for(U j=0;j<coins.size();++j)if(mask>>j&1)paid+=coins[j];if(paid<price || back[paid-price]<0)continue;
            auto trial=std::pair{L(std::popcount(mask)+back[paid-price]),paid};if(!bestpay || trial<*bestpay)bestpay=trial;}
        check(wallet_till_exchange(wallet,till,price)==bestpay);
        std::set<U> cd{1};for(U j=0;j<n;++j)cd.insert(2+next(25));coins.assign(cd.begin(),cd.end());auto [amount,chosen]=greedy_coin_variety(coins);
        auto greedy=[&](L x){V v;for(auto it=coins.rbegin();it!=coins.rend();++it){if(x>=*it)v.push_back(*it);x%=*it;}std::reverse(v.begin(),v.end());return v;};
        std::size_t optimum=0;for(U x=0;x<4*coins.back();++x)optimum=std::max(optimum,greedy(x).size());
        check(greedy(amount)==chosen && chosen.size()==optimum);
        std::vector<std::vector<std::size_t>> prefs(n,std::vector<std::size_t>(n)),rank=prefs;
        for(U i=0;i<n;++i){std::iota(prefs[i].begin(),prefs[i].end(),std::size_t{0});std::shuffle(prefs[i].begin(),prefs[i].end(),mt);for(U j=0;j<n;++j)rank[i][prefs[i][j]]=j;}
        auto assignment=top_trading_houses(prefs);check(std::set<std::size_t>(assignment.begin(),assignment.end()).size()==n);
        for(unsigned mask=1;mask<(1u<<n);++mask){V members;for(U i=0;i<n;++i)if(mask>>i&1)members.push_back(i);auto houses=members;bool block=false;
            do{bool weak=true,strict=false;for(U j=0;j<houses.size();++j){auto i=members[j];auto newrank=rank[i][houses[j]],oldrank=rank[i][assignment[i]];weak&=newrank<=oldrank;strict|=newrank<oldrank;}block|=weak&&strict;}while(std::next_permutation(houses.begin(),houses.end()));check(!block);}
        V weights(n);int total=0;for(auto&v:weights){v=next(6);total+=int(v);}if(!total){weights[0]=1;++total;}U seats=next(7);
        auto seats_actual=largest_remainder_seats(weights,seats);int bestscore=INT32_MAX;V bestseats,picked(n);
        auto allocate=[&](auto& rec,U i,U left)->void{
            if(i==n){if(left)return;int score=0;for(U j=0;j<n;++j){int z=int(picked[j])*total-int(weights[j]*seats);score+=z*z;}
                if(score<bestscore || (score==bestscore && picked>bestseats)){bestscore=score;bestseats=picked;}return;}
            for(U s=0;s<=left;++s){picked[i]=s;rec(rec,i+1,left-s);}
        };allocate(allocate,0,seats);check(bestseats==seats_actual);
        std::vector<std::vector<std::size_t>> ballots;for(U j=0,b=next(10);j<b;++j)ballots.push_back(prefs[next(n)]);
        auto runoff=transferable_runoff(n,ballots);
        std::vector<bool> alive(n,true);std::vector<std::vector<std::size_t>> rounds;std::vector<std::size_t> winners;
        for(;;){V votes(n);for(auto& r:ballots)for(auto i:r)if(alive[i]){++votes[i];break;}
            U lo=10000,hi=0;for(U i=0;i<n;++i)if(alive[i]){lo=std::min(lo,votes[i]);hi=std::max(hi,votes[i]);}
            if(lo==hi || hi>ballots.size()/2){for(U i=0;i<n;++i)if(alive[i] && votes[i]==hi)winners.push_back(i);break;}
            std::vector<std::size_t> gone;for(U i=0;i<n;++i)if(alive[i] && votes[i]==lo){gone.push_back(i);alive[i]=false;}rounds.push_back(gone);
        }
        check(runoff.winners==winners && runoff.eliminated==rounds);
        U t=next(50),a=1+next(12),b=1+next(12),feast=0;std::set<std::pair<U,bool>> seen;std::queue<std::pair<U,bool>> q;q.emplace(0,false);
        while(!q.empty()){auto [s,drank]=q.front();q.pop();if(!seen.emplace(s,drank).second)continue;feast=std::max(feast,s);
            if(s+a<=t)q.emplace(s+a,drank);
            if(s+b<=t)q.emplace(s+b,drank);
            if(!drank)q.emplace(s/2,true);}
        check(one_drink_feast(t,a,b)==feast);
        std::vector<std::array<U,5>> favorites(n);for(auto& row:favorites){std::set<U> s;while(s.size()<5)s.insert(next(14));std::copy(s.begin(),s.end(),row.begin());std::shuffle(row.begin(),row.end(),mt);}
        U disjoint=0;for(U i=0;i<n;++i)for(U j=0;j<i;++j){U common=0;for(auto v:favorites[i])common+=(std::find(favorites[j].begin(),favorites[j].end(),v)!=favorites[j].end());disjoint+=!common;}
        check(disjoint_five_preference_pairs(favorites)==disjoint);
        std::vector<std::vector<I>> bags(next(6));for(auto& row:bags){row.resize(next(5));for(auto&v:row)v=int(next(12))-6;}U mod=1+next(18);
        auto layered=[&](auto&rec,U i,int last)->U{if(i==bags.size())return 1;U s=0;for(auto v:bags[i])if(v>last)s+=rec(rec,i+1,v);return s;};
        check(increasing_multibag_count(bags,mod)==layered(layered,0,-100)%mod);
        V x(n),y(m);for(auto&v:x)v=next(12);for(auto&v:y)v=next(12);V all;for(auto u:x)for(auto v:y)all.push_back(u+v);std::sort(all.rbegin(),all.rend());
        k=next(all.size()+3);auto ps=top_pair_sum_total(x,y,k);check(bool(ps)==(k<=all.size()));if(ps)check(*ps==std::accumulate(all.begin(),all.begin()+k,L{0}));
        U clear=0;while(std::count_if(x.begin(),x.end(),[&](U v){return v<=clear;})<std::count_if(y.begin(),y.end(),[&](U v){return v>=clear;}))++clear;
        check(smallest_clearing_price(x,y)==clear);
        std::vector<I> h(n),foes(n);for(auto&v:h)v=int(next(12))-6;for(auto&v:foes)v=int(next(12))-6;U split=next(n+1);std::span<const I> f=foes;
        auto duel=high_low_card_duels(f.first(split),f.subspan(split),h);auto win=[&](const auto& permutation){U score=0;for(U j=0;j<n;++j)score+=j<split?h[permutation[j]]>foes[j]:h[permutation[j]]<foes[j];return score;};
        V ord(n);std::iota(ord.begin(),ord.end(),0u);U maxwins=0;do{maxwins=std::max(maxwins,win(ord));}while(std::next_permutation(ord.begin(),ord.end()));
        check(duel.wins==maxwins && win(duel.cards)==maxwins && std::set<std::size_t>(duel.cards.begin(),duel.cards.end()).size()==n);
    }
    std::vector<std::vector<I>> large(40);for(U i=0;i<40;++i)large[i].assign(4,i);check(increasing_multibag_count(large,UINT64_MAX)==65536);
    V no,bid{UINT32_MAX};check(smallest_clearing_price(no,bid)==L(UINT32_MAX)+1);
    std::cout<<count<<" independent and boundary checks passed\n";
}
