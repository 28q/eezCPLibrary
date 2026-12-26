#include "daily/algorithm/ActiveCohortRewards.hpp"
#include "daily/algorithm/TargetCreditRoulette.hpp"
#include "daily/algorithm/OverlappingProductionStreams.hpp"
#include "daily/algorithm/BestNearbyBagTrade.hpp"
#include "daily/algorithm/DiscardConsecutiveResidues.hpp"
#include "daily/algorithm/ThresholdPatienceRemoval.hpp"
#include "daily/algorithm/DistinctLabelSubsets.hpp"
#include "daily/algorithm/FiniteDeckDigitDuel.hpp"
#include "daily/algorithm/GlobalBagSubstitutions.hpp"
#include "daily/algorithm/MovableGroupMaxima.hpp"
#include "daily/algorithm/ThreeCounterTransferPlan.hpp"
#include "daily/algorithm/FixedSubsetSpreadSum.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;
static L checks=0;
void ck(bool ok){++checks;if(!ok)throw std::runtime_error("bag operations packet 08 check "+std::to_string(checks));}
int main(){
    std::mt19937 rng(808347);auto rd=[&](U n)->U{return rng()%n;};
    for(int z=0;z<1400;++z){
        U n=1+rd(7);std::vector<U> history(rd(21));std::vector<L> score(n);std::vector<bool> in(n);
        for(auto& t:history){t=rd(n);in[t]=!in[t];auto count=std::count(in.begin(),in.end(),true);for(U i=0;i<n;++i)if(in[i])score[i]+=count;}ck(active_cohort_rewards(n,history)==score);
        std::vector<W>a(rd(8)),b(rd(8));for(auto&x:a)x=I(rd(61))-30;for(auto&x:b)x=I(rd(61))-30;L gap=rd(12);std::optional<W> best;
        for(auto x:a)for(auto y:b)if(L(std::abs(x-y))<=gap && (!best||x+y>*best))best=x+y;
        auto trade=best_nearby_bag_trade(a,b,gap);ck(bool(trade)==bool(best));if(trade)ck(trade->sum==*best && trade->left<a.size() && trade->right<b.size() && trade->sum==a[trade->left]+b[trade->right]);
        U m=1+rd(8);std::vector<U> c(rd(8));for(auto&x:c)x=rd(m);L best_rem=std::accumulate(c.begin(),c.end(),L(0));
        auto discard=[&](auto&&self,U mask,U prev,L rem)->void{best_rem=std::min(rem,best_rem);for(U i=0;i<c.size();++i)if(!(mask>>i&1) && (!mask||c[i]==prev||c[i]==(prev+1)%m))self(self,mask|(U(1)<<i),c[i],rem-c[i]);};
        discard(discard,0,0,best_rem);ck(minimum_residue_discard_remainder(c,m)==best_rem);
        std::vector<I> cards(rd(11));std::iota(cards.begin(),cards.end(),-5);std::shuffle(cards.begin(),cards.end(),rng);U k=1+rd(6);std::vector<std::vector<std::size_t>> stacks;std::vector<std::size_t> times(cards.size());
        for(std::size_t i=0;i<cards.size();++i){std::size_t j=stacks.size();for(std::size_t h=0;h<stacks.size();++h)if(cards[stacks[h].back()]>=cards[i] && (j==stacks.size()||cards[stacks[h].back()]<cards[stacks[j].back()]))j=h;
            if(j==stacks.size())stacks.emplace_back();
            stacks[j].push_back(i);if(stacks[j].size()==k){for(auto p:stacks[j])times[p]=i+1;stacks.erase(stacks.begin()+std::ptrdiff_t(j));}}
        ck(threshold_patience_removal(cards,k)==times);
        std::vector<I> labels(rd(11));for(auto&x:labels)x=I(rd(9))-5;k=rd(12);L ss=0,distinct=0;for(U mask=0;mask<(U(1)<<labels.size());++mask)if(U(std::popcount(mask))==k){
            std::vector<I>s;for(U i=0;i<labels.size();++i)if(mask>>i&1)s.push_back(labels[i]);std::sort(s.begin(),s.end());if(!s.empty())ss+=L(W(s.back())-s.front());if(std::adjacent_find(s.begin(),s.end())==s.end())++distinct;}
        U mod=1+rd(40);ck(distinct_label_subsets(labels,k,mod)==distinct%mod);ck(distinct_label_subsets_exact(labels,k)==distinct);ck(fixed_subset_spread_sum(labels,k)==ss%1000000007);
        std::vector<U> vals(rd(13));for(auto&x:vals)x=rd(12);GlobalBagSubstitutions sg(vals);
        for(int i=0;i<12;++i){U from=rd(15),to=rd(15);std::replace(vals.begin(),vals.end(),from,to);ck(sg.replace_all(from,to)==std::accumulate(vals.begin(),vals.end(),L(0)));ck(sg.count(to)==std::count(vals.begin(),vals.end(),to));}
        std::vector<std::pair<std::size_t,I>> people(n);U groups=1+rd(6);for(auto&[g,s]:people){g=rd(groups);s=I(rd(11))-6;}MovableGroupMaxima reps(groups,people);
        for(int i=0;i<12;++i){U person=rd(n),g=rd(groups);people[person].first=g;std::map<std::size_t,I> high;for(auto [group,rating]:people){if(!high.count(group))high[group]=rating;else high[group]=std::max(high[group],rating);}
            I floor=99;for(auto [group,mx]:high){(void)group;floor=std::min(floor,mx);}ck(reps.move(person,g)==floor);}
    }
    for(U t=0;t<900;++t){U n=rd(4);std::vector<std::pair<U,U>> types(n);for(auto&[life,rate]:types){life=rd(5);rate=rd(6);}
        L target=rd(22);std::optional<L> day;for(U d=0;d<=target&&!day;++d){L capacity=0;for(U start=0;start<d;++start){L gain=0;for(auto [life,rate]:types){L x=0;for(U now=start;now<d&&now-start<life;++now)x+=rate;gain=std::max(gain,x);}capacity+=gain;}
            if(capacity>=target)day=d;}ck(earliest_overlapping_production(types,target)==day);}
    for(U z=0;z<400;++z){U k=2+rd(4);std::vector<B> deck;for(U d=1;d<=9;++d)for(U j=0;j<k;++j)deck.push_back(B(d));std::shuffle(deck.begin(),deck.end(),rng);
        std::array<B,4>a{},b{};std::copy_n(deck.begin(),4,a.begin());std::copy_n(deck.begin()+4,4,b.begin());
        auto calc=[](auto const&hand,B extra){std::array<U,10> freq{};for(auto v:hand)++freq[v];++freq[extra];U ans=0;for(U i=1;i<=9;++i){U v=i;for(U h=0;h<freq[i];++h)v*=10;ans+=v;}return ans;};
        L wins=0,tot=0;for(auto i=std::size_t(8);i<deck.size();++i)for(auto j=std::size_t(8);j<deck.size();++j)if(i!=j){++tot;if(calc(a,deck[i])>calc(b,deck[j]))++wins;}
        auto [p,q]=finite_deck_digit_duel(k,a,b);ck(p*tot==wins*q&&std::gcd(p,q)==1);}
    for(U z=0;z<280;++z){U k=1+rd(5);std::vector<TargetCreditWheel> wheel(1+rd(3));for(auto&w:wheel){w.price=1+rd(5);w.outcomes.resize(1+rd(4));for(auto&x:w.outcomes)x=rd(4);}
        // Enumerate all deterministic policies, and solve the expectation of each fixed policy by Gaussian elimination.
        std::vector<U> policy(k);long double best=std::numeric_limits<long double>::infinity();
        auto enumerate=[&](auto&&self,U i)->void{if(i!=k){for(U j=0;j<wheel.size();++j){policy[i]=j;self(self,i+1);}return;}
            std::vector<std::vector<long double>> mat(k,std::vector<long double>(k+1));for(U r=1;r<=k;++r){auto const&w=wheel[policy[r-1]];mat[r-1][r-1]+=w.outcomes.size();mat[r-1][k]=static_cast<long double>(w.price)*w.outcomes.size();for(auto g:w.outcomes)if(g<r)mat[r-1][r-g-1]-=1;}
            for(U row=0;row<k;++row){long double pivot=mat[row][row];if(pivot==0)return;for(U c=0;c<=k;++c)mat[row][c]/=pivot;for(U other=0;other<k;++other)if(other!=row){auto mult=mat[other][row];for(U c=0;c<=k;++c)mat[other][c]-=mult*mat[row][c];}}
            best=std::min(best,mat[k-1][k]);};enumerate(enumerate,0);auto ans=target_credit_roulette(wheel,k);ck(bool(ans)==std::isfinite(best));if(ans)ck(std::abs(ans->cost.back()-best)<1e-9L);}
    std::array<std::pair<B,B>,3> opts{std::pair<B,B>{0,1},{0,2},{1,2}};
    for(U z=0;z<8000;++z){std::array<U,3> a{rd(4),rd(4),rd(4)};std::vector<std::pair<B,B>> pairs(rd(11));for(auto&v:pairs)v=opts[rd(3)];
        auto dfs=[&](auto&&self,std::array<U,3> stock,std::size_t i)->bool{if(i==pairs.size())return true;auto [x,y]=pairs[i];for(int f=0;f<2;++f){if(stock[x]){auto next=stock;--next[x];++next[y];if(self(self,next,i+1))return true;}std::swap(x,y);}return false;};
        auto plan=three_counter_transfers(a,pairs);ck(bool(plan)==dfs(dfs,a,0));if(plan){ck(plan->size()==pairs.size());for(std::size_t i=0;i<pairs.size();++i){auto [x,y]=pairs[i];auto inc=(*plan)[i];ck((inc==x||inc==y)&&a[inc==x?y:x]>0);++a[inc];--a[inc==x?y:x];}}}
    std::vector<std::pair<U,U>> stream{{1,1}};ck(earliest_overlapping_production(stream,UINT64_MAX)==UINT64_MAX);stream={{UINT32_MAX,UINT32_MAX}};L target=UINT64_MAX;
    auto big=earliest_overlapping_production(stream,target);ck(big && *big==92682);
    std::vector<I> many(80);std::iota(many.begin(),many.end(),-40);ck(!distinct_label_subsets_exact(many,40));ck(distinct_label_subsets_exact(many,80)==1);
    std::vector<W> top{1000000000000000000LL},other{999999999999999999LL};ck(best_nearby_bag_trade(top,other,1)->sum==1999999999999999999LL);
    ck(!MovableGroupMaxima(0,{}).floor());ck(!target_credit_roulette({},1));ck(target_credit_roulette({},0)->cost[0]==0);
    bool threw=false;try{std::vector<I>a{2,2};(void)threshold_patience_removal(a,2);}catch(const std::invalid_argument&){threw=true;}ck(threw);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
