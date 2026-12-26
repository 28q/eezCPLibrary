#include "daily/algorithm/LiveLimitOrderBook.hpp"
#include "daily/algorithm/RecentFrequencyPops.hpp"
#include "daily/algorithm/ExactHalfSumCuts.hpp"
#include "daily/algorithm/ThreeNutrientFloor.hpp"
#include "daily/algorithm/MatchingFacePairGame.hpp"
#include "daily/algorithm/ThresholdTopBenefits.hpp"
#include "daily/algorithm/OrderedBagProductTriples.hpp"
#include "daily/algorithm/AnchorDistanceAllocation.hpp"
#include "daily/algorithm/FullPartialGardenScore.hpp"
#include "daily/algorithm/DiminishingItemKnapsack.hpp"
#include "daily/algorithm/PivotalVotingCoalitions.hpp"
#include "daily/algorithm/FloorInstallmentRepayment.hpp"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;
static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error("packet 09 case "+std::to_string(checks));}
int main(){
    std::mt19937 rng(959573);auto rd=[&](U n)->U{return rng()%n;};
    for(int z=0;z<800;++z){
        using S=LiveLimitOrderBook::Side;LiveLimitOrderBook book;std::vector<U> buy,sell;RecentFrequencyPops stack;std::vector<I> tape;
        for(int step=0;step<32;++step){bool b=bool(rd(2));U price=rd(9),amount=rd(6),filled=0;
            for(U j=0;j<amount;++j){auto&other=b?sell:buy;auto it=b?std::min_element(other.begin(),other.end()):std::max_element(other.begin(),other.end());
                if(it!=other.end()&&(b?*it<=price:*it>=price)){other.erase(it);++filled;}else(b?buy:sell).push_back(price);}
            ck(book.submit(b?S::buy:S::sell,price,amount)==filled);ck(book.outstanding()==buy.size()+sell.size());std::optional<U> bid,ask;if(!buy.empty())bid=*std::max_element(buy.begin(),buy.end());if(!sell.empty())ask=*std::min_element(sell.begin(),sell.end());
            ck(bid==book.best_bid()&&ask==book.best_ask());
            if(rd(3)){I v=I(rd(7))-4;tape.push_back(v);stack.push(v);}else if(tape.empty())ck(!stack.pop());else{
                std::map<I,U> f;for(auto x:tape)++f[x];std::size_t best=0;for(std::size_t i=0;i<tape.size();++i)if(f[tape[i]]>=f[tape[best]])best=i;
                ck(stack.pop()==tape[best]);tape.erase(tape.begin()+std::ptrdiff_t(best));}
            ck(stack.size()==tape.size());std::size_t maxf=0;for(auto x:tape)maxf=std::max(maxf,std::size_t(std::count(tape.begin(),tape.end(),x)));ck(stack.peak_frequency()==maxf);}
        std::vector<U>a(rd(6));for(auto&x:a)x=rd(11);auto half=exact_half_sum_cuts(a);U n=U(a.size()),factor=1U<<n;L original=std::accumulate(a.begin(),a.end(),L(0))*factor,res=0;
        for(U i=0;i<n;++i){ck(half.per_item[i]<=n);res+=(L(a[i])*factor)>>half.per_item[i];}ck(2*res<=original);ck(std::accumulate(half.per_item.begin(),half.per_item.end(),std::size_t(0))==half.moves);
        auto ok=[&](auto&&self,U i,U left,L total)->bool{if(i==n)return 2*total<=original;for(U k=0;k<=left;++k)if(self(self,i+1,left-k,total+((L(a[i])*factor)>>k)))return true;return false;};U moves=0;while(!ok(ok,0,moves,0))++moves;ck(half.moves==moves);
        std::vector<NutrientFood> foods(rd(10));U budget=rd(14);for(auto&f:foods)f={B(rd(3)),rd(8),rd(12)};L optimum=0;
        for(U mask=0;mask<(1U<<foods.size());++mask){U cost=0;std::array<L,3>v{};for(U i=0;i<foods.size();++i)if(mask>>i&1){cost+=foods[i].cost;v[foods[i].kind]+=foods[i].amount;}if(cost<=budget)optimum=std::max(optimum,*std::min_element(v.begin(),v.end()));}
        ck(three_nutrient_floor(foods,budget)==optimum);
        std::vector<std::pair<I,I>> cards(rd(9));for(auto&[x,y]:cards){x=I(rd(5));y=I(rd(5));}
        auto play=[&](auto&&self,auto const& a)->bool{for(U i=0;i<a.size();++i)for(U j=i+1;j<a.size();++j)if(a[i].first==a[j].first||a[i].second==a[j].second){
            auto b=a;b.erase(b.begin()+j);b.erase(b.begin()+i);if(!self(self,b))return true;}
            return false;};auto game=matching_face_pair_game(cards);ck(game.first_wins==play(play,cards));ck(bool(game.opening)==game.first_wins);
        if(game.opening){auto [i,j]=*game.opening;ck(i<j&&j<cards.size()&&(cards[i].first==cards[j].first||cards[i].second==cards[j].second));cards.erase(cards.begin()+std::ptrdiff_t(j));cards.erase(cards.begin()+std::ptrdiff_t(i));ck(!play(play,cards));}
        std::vector<std::pair<I,I>> items(rd(11));for(auto&[x,y]:items){x=I(rd(13))-6;y=I(rd(16))-6;}U k=rd(10);auto top=threshold_top_benefits(items,k);
        for(U i=0;i<items.size();++i){std::vector<I> v;for(auto [x,y]:items)if(x<items[i].first&&y>0)v.push_back(y);std::sort(v.rbegin(),v.rend());v.resize(std::min<std::size_t>(v.size(),k));ck(top[i]==std::accumulate(v.begin(),v.end(),L(0)));}
        a.resize(rd(15));for(auto&x:a)x=1+rd(13);L triples=0;for(auto x:a)for(auto y:a)for(auto v:a)triples+=L(x)*y==v;ck(ordered_bag_product_triples(a)==triples);
        n=1+rd(6);std::vector<W> p(n),limits(n);for(auto&x:p)x=I(rd(11))-5;for(auto&x:limits)x=rd(6);auto anchor=anchor_distance_allocation(p,limits);
        std::vector<W> expected,actual;for(W x=-11;x<=11;++x){std::sort(limits.begin(),limits.end());do{bool fits=true;for(U i=0;i<n;++i)fits&=std::abs(p[i]-x)<=limits[i];if(fits){expected.push_back(x);break;}}while(std::next_permutation(limits.begin(),limits.end()));}
        W last=-100;for(auto [lo,hi]:anchor.intervals){ck(lo<=hi&&lo>last+1);last=hi;for(W x=lo;x<=hi;++x)actual.push_back(x);}ck(actual==expected && anchor.count==expected.size());
        std::vector<U> garden(rd(6));for(auto&x:garden)x=rd(7);U target=1+rd(6),extra=rd(9),full=rd(7),partial=rd(7);
        auto score=[&](auto&&self,U i,U remaining,U count,U low)->L{if(i==garden.size())return L(count)*full+(low==target?0:low*partial);
            L best=0;for(U a=0;a<=remaining;++a){U v=garden[i]+a;best=std::max(best,self(self,i+1,remaining-a,count+(v>=target),v<target?std::min(low,v):low));}return best;};
        ck(full_partial_garden_score(garden,extra,target,full,partial)==score(score,0,extra,0,target));
        std::vector<std::pair<U,U>> types(rd(6));for(auto&[w,v]:types){w=1+rd(5);v=rd(12);}U cap=rd(14);
        auto pack=[&](auto&&self,U i,U left)->W{if(i==types.size())return 0;auto [w,v]=types[i];W best=0;for(U cnt=0;cnt<=left/w;++cnt)best=std::max(best,W(cnt)*v-W(cnt)*cnt+self(self,i+1,left-cnt*w));return best;};
        ck(diminishing_item_knapsack(types,cap)==L(pack(pack,0,cap)));
        std::vector<U>weights(rd(10));for(auto&w:weights)w=rd(6);U q=rd(24);auto indices=pivotal_voting_coalitions(weights,q);for(U i=0;i<weights.size();++i){L swings=0;
            for(U s=0;s<(1U<<weights.size());++s)if(!(s>>i&1)){U h=0;for(U j=0;j<weights.size();++j)if(s>>j&1)h+=weights[j];swings+=(h<q&&h+weights[i]>=q);}
            ck(indices[i]==swings);}
    }
    for(U principal=0;principal<66;++principal)for(U days=0;days<11;++days)for(U m=0;m<=7;++m){L best=0;for(U x=1;x<=principal+1;++x){U r=principal;for(U i=0;i<days;++i)r-=std::min(r,std::max(r/x,m));if(!r)best=x;}
        using K=InstallmentLimit::Kind;auto v=floor_installment_repayment(principal,days,m);ck(best==principal+1?v.kind==K::unlimited:best==0?v.kind==K::impossible:(v.kind==K::finite&&v.divisor==best));}
    auto loan=floor_installment_repayment(UINT64_MAX,1,UINT64_MAX-1);ck(loan.kind==InstallmentLimit::Kind::finite&&loan.divisor==1);
    std::vector<U>large{UINT32_MAX,UINT32_MAX-1,UINT32_MAX};ck(exact_half_sum_cuts(large).moves==3);
    std::vector<U> zeros(60);zeros[59]=1;ck(pivotal_voting_coalitions(zeros,1)[59]==(L(1)<<59));
    std::vector<W>pt{1000000000000000000LL},len{1000000000000000000LL};auto span=anchor_distance_allocation(pt,len);ck(span.count==2000000000000000001ULL && span.intervals.front().first==0);
    bool threw=false;try{std::vector<U>huge(2642246,1);(void)ordered_bag_product_triples(huge);}catch(std::overflow_error const&){threw=true;}ck(threw);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
