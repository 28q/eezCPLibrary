#include "daily/algorithm/BudgetedSkillPartitions.hpp"
#include "daily/algorithm/TolerantApartmentMatches.hpp"
#include "daily/algorithm/CardDuelOutcomeTable.hpp"
#include "daily/algorithm/UniformDiceSumDistribution.hpp"
#include "daily/algorithm/RepeatedPrizeMaximum.hpp"
#include "daily/algorithm/ExplicitSubsetGcdHistogram.hpp"
#include "daily/algorithm/HappyParticipationSizes.hpp"
#include "daily/algorithm/ReusableRecipeUnlocks.hpp"
#include "daily/algorithm/RankedShareGroups.hpp"
#include "daily/algorithm/TwoDimensionalCoinRadius.hpp"
#include "daily/algorithm/TriggeredRebateShopping.hpp"
#include "daily/algorithm/BalancedTwoSlotChambers.hpp"
#include <bit>
#include <iostream>
#include <random>
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using namespace eez::daily;
static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error("bag test packet 11 check "+std::to_string(checks));}
static W round6(W p,W q){bool neg=p<0;p=std::abs(p)*1000000;W w=p/q,r=p%q;if(2*r>q||(2*r==q&&w%2))++w;return neg?-w:w;}
int main(){
    for(U mod:{1U,8U,1000000007U}){CardDuelOutcomeTable duel(9,mod);U fact=1;for(U n=0;n<=9;++n){if(n)fact*=n;std::vector<U> p(n);std::iota(p.begin(),p.end(),1U);std::vector<std::vector<L>> count(n+1,std::vector<L>(n+1));
        do{U a=0,b=0;for(U i=0;i<n;++i){a+=i+1>p[i];b+=i+1<p[i];}count[a][b]+=fact;}while(std::next_permutation(p.begin(),p.end()));
        for(U a=0;a<=n;++a)for(U b=0;b<=n;++b){ck(duel.count(n,a,b)==count[a][b]%mod);auto ex=duel.example(n,a,b);ck(bool(ex)==(count[a][b]!=0));if(ex){auto [x,y]=*ex;U w=0,l=0;
            for(U i=0;i<n;++i){w+=x[i]>y[i];l+=x[i]<y[i];}ck(w==a&&l==b);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());ck(x==p&&y==p);}}}}
    std::mt19937 rng(110197);auto rd=[&](U n)->U{return rng()%n;};
    for(U z=0;z<600;++z){
        std::vector<I> skill(rd(8));for(auto&x:skill)x=I(rd(9))-4;U budget=rd(16),mod=1+rd(50);std::vector<std::vector<I>>groups;L num=0;
        auto assign=[&](auto&&self,U i)->void{if(i==skill.size()){U width=0;for(auto const&g:groups){auto [lo,hi]=std::minmax_element(g.begin(),g.end());width+=U(*hi-*lo);}num+=width<=budget;return;}
            auto m=groups.size();for(U j=0;j<m;++j){groups[j].push_back(skill[i]);self(self,i+1);groups[j].pop_back();}groups.push_back({skill[i]});self(self,i+1);groups.pop_back();};assign(assign,0);
        ck(budgeted_skill_partitions(skill,budget,mod)==num%mod);
        std::vector<W>a(rd(7)),b(rd(7));for(auto&x:a)x=I(rd(11))-5;for(auto&y:b)y=I(rd(11))-5;U d=rd(5);auto find=[&](auto&&self,U i,U used)->U{if(i==a.size())return 0;U best=self(self,i+1,used);
            for(U j=0;j<b.size();++j)if(!(used>>j&1)&&std::abs(a[i]-b[j])<=d)best=std::max(best,1+self(self,i+1,used|(1U<<j)));
            return best;};
        auto pairs=tolerant_apartment_matches(a,b,d);ck(pairs.size()==find(find,0,0));U seen1=0,seen2=0;for(auto [i,j]:pairs){ck(i<a.size()&&j<b.size()&&std::abs(a[i]-b[j])<=d&&!(seen1>>i&1)&&!(seen2>>j&1));seen1|=1U<<i;seen2|=1U<<j;}
        std::vector<U> dice(rd(6));for(auto&s:dice)s=1+rd(5);U lo=rd(12),hi=lo+rd(12);std::map<U,L> counts;auto roll=[&](auto&&self,U i,U sum)->void{if(i==dice.size()){++counts[sum];return;}for(U v=1;v<=dice[i];++v)self(self,i+1,sum+v);};roll(roll,0,0);
        auto dist=uniform_dice_sum_distribution(dice);L ways=0,good=0;for(auto [v,c]:counts){ways+=c;if(lo<=v&&v<=hi)good+=c;}for(auto [v,c]:counts)ck(std::abs(dist.masses[v-dist.lower]*ways-c)<1e-9L);ck(std::abs(dist.between(lo,hi)*ways-good)<1e-9L);ck(exact_dice_interval_millionths(dice,lo,hi)==round6(W(good),W(ways)));
        std::vector<std::pair<I,U>> prizes(1+rd(4));for(auto&[v,w]:prizes){v=I(rd(12))-6;w=rd(5);}U pulls=1+rd(4);W total=0,top=0;
        auto draw=[&](auto&&self,U i,I best,W mult)->void{if(i==pulls){total+=mult;top+=mult*best;return;}for(auto [v,w]:prizes)if(w)self(self,i+1,std::max(v,best),mult*w);};draw(draw,0,INT32_MIN,1);
        auto pr=expected_best_prize(prizes,pulls);auto ex=exact_best_prize_millionths(prizes,pulls);ck(bool(pr)==bool(total)&&bool(ex)==bool(total));if(pr){ck(std::abs(*pr*total-top)<1e-8L);ck(*ex==round6(top,total));}
        std::vector<U> vals(rd(10));for(auto&x:vals)x=1+rd(12);auto hist=explicit_subset_gcd_histogram(vals,mod);std::vector<U> actual(hist.size());for(U mask=1;mask<(1U<<vals.size());++mask){U gcd=0;for(U i=0;i<vals.size();++i)if(mask>>i&1)gcd=std::gcd(gcd,vals[i]);actual[gcd]=(actual[gcd]+1)%mod;}ck(hist==actual);
        std::vector<I> threshold(rd(10));for(auto&x:threshold)x=I(rd(12))-2;std::vector<std::size_t> possible;for(U mask=0;mask<(1U<<threshold.size());++mask){I k=std::popcount(mask);bool ok=true;for(U i=0;i<threshold.size();++i)ok&=(mask>>i&1)?k>threshold[i]:k<threshold[i];if(ok)possible.push_back(std::size_t(k));}
        std::sort(possible.begin(),possible.end());ck(happy_participation_sizes(threshold)==possible);
        U n=1+rd(9);std::vector<ReusableRecipe> recipes;std::vector<bool> on(n);std::vector<std::size_t> supplied;
        for(U v=0;v<n;++v){if(rd(3)==0){on[v]=true;supplied.push_back(v);}if(rd(3)){recipes.push_back({v,{}});for(U q=rd(4);q--;)recipes.back().inputs.push_back(rd(n));}}
        auto unlock=reusable_recipe_unlocks(n,recipes,supplied);auto rst=on;for(auto res:unlock.produced){ck(!rst[res]);auto it=std::find_if(recipes.begin(),recipes.end(),[&](auto const&r){return r.output==res;});ck(it!=recipes.end());for(auto v:it->inputs)ck(rst[v]);rst[res]=true;}ck(rst==unlock.available);
        for(U pass=0;pass<n;++pass)for(auto const&recipe:recipes)if(std::all_of(recipe.inputs.begin(),recipe.inputs.end(),[&](auto v){return on[v];}))on[recipe.output]=true;
        ck(on==unlock.available);
        U size=1+rd(3),rank=1+rd(size),g=rd(2)+(size<=3?1:0);std::vector<I> items(g*size);for(auto&v:items)v=I(rd(12))-6;std::sort(items.begin(),items.end());W best=INT64_MIN;
        do{W sum=0;for(U j=0;j<g;++j){std::vector<I> cur(items.begin()+j*size,items.begin()+(j+1)*size);std::sort(cur.rbegin(),cur.rend());sum+=cur[rank-1];}best=std::max(best,sum);}while(std::next_permutation(items.begin(),items.end()));auto shares=ranked_share_groups(items,size,rank);ck(shares.score==best);std::set<std::size_t> take;W sum=0;
        for(auto const& group:shares.groups){std::vector<I> s;for(auto i:group){ck(i<items.size()&&take.insert(i).second);s.push_back(items[i]);}std::sort(s.rbegin(),s.rend());ck(s.size()==size);sum+=s[rank-1];}ck(sum==best&&take.size()==items.size());
        U radius=rd(9);std::vector<std::pair<U,U>> coins(rd(6));for(auto&[x,y]:coins){x=rd(5);y=rd(5);}std::vector<std::vector<int>> dp(radius+1,std::vector<int>(radius+1,999));dp[0][0]=0;int reached=999;
        for(U x=0;x<=radius;++x)for(U y=0;y<=radius;++y){for(auto [a,b]:coins)if((a||b)&&x>=a&&y>=b)dp[x][y]=std::min(dp[x][y],dp[x-a][y-b]+1);if(x*x+y*y==radius*radius)reached=std::min(reached,dp[x][y]);}
        auto path=two_dimensional_coin_radius(coins,radius);ck(bool(path)==(reached<999));if(path){ck(int(path->size())==reached);U x=0,y=0;for(auto j:*path){ck(j<coins.size());x+=coins[j].first;y+=coins[j].second;}ck(x*x+y*y==radius*radius);}
        std::vector<std::pair<U,U>> shop(rd(11));for(auto&[price,happy]:shop){price=rd(12);happy=rd(12);}U cap=rd(20),trigger=rd(25),reb=rd(15),max_value=0,listed=0;for(U mask=0;mask<(1U<<shop.size());++mask){U p=0,v=0;for(U j=0;j<shop.size();++j)if(mask>>j&1){p+=shop[j].first;v+=shop[j].second;}
            if((p<=cap || (p>trigger&&p<=cap+reb))&&(v>max_value||(v==max_value&&p<listed))){max_value=v;listed=p;}}
        auto choice=triggered_rebate_shopping(shop,cap,trigger,reb);ck(choice.value==max_value&&choice.listed==listed);
        U rooms=1+rd(4);std::vector<U> mass(rd(2*rooms+1));for(auto&x:mass)x=rd(20);auto bal=balanced_two_slot_chambers(mass,rooms);U total_mass=std::accumulate(mass.begin(),mass.end(),U(0));L obs=0,least=UINT64_MAX;std::set<std::size_t> seen;
        for(auto const&room:bal.rooms){ck(room.size()<=2);U load=0;for(auto i:room){ck(i<mass.size()&&seen.insert(i).second);load+=mass[i];}obs+=L(std::abs(W(load)*rooms-total_mass));}ck(seen.size()==mass.size()&&obs==bal.numerator);
        mass.resize(2*rooms);auto chambers=[&](auto&&self,U mask,L penalty)->void{if(!mask){least=std::min(least,penalty);return;}U i=U(std::countr_zero(mask));for(U j=i+1;j<mass.size();++j)if(mask>>j&1)self(self,mask^(1U<<i)^(1U<<j),penalty+L(std::abs(W(mass[i]+mass[j])*rooms-total_mass)));};chambers(chambers,(1U<<mass.size())-1,0);ck(obs==least);
    }
    std::vector<U> die{128};ck(exact_dice_interval_millionths(die,1,1)==7812);ck(exact_dice_interval_millionths(die,1,3)==23438);
    std::vector<std::pair<I,U>> prizes{{0,127},{1,1}};ck(exact_best_prize_millionths(prizes,1)==7812);prizes={{-1,3},{0,125}};ck(exact_best_prize_millionths(prizes,1)==-23438);
    std::vector<W> a{INT64_MIN},b{INT64_MAX};ck(tolerant_apartment_matches(a,b,UINT64_MAX).size()==1);ck(tolerant_apartment_matches(a,b,UINT64_MAX-1).empty());
    {CardDuelOutcomeTable largest(5000);ck(largest.count(5000,0,1)==0);ck(largest.example(5000,2500,2500)->first.size()==5000);}
    std::cout<<checks<<" independent and boundary checks passed\n";
}
