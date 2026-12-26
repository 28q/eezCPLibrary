#include "daily/algorithm/GuaranteedTopElection.hpp"
#include "daily/algorithm/GiftExtremaAllocation.hpp"
#include "daily/algorithm/OneHeroReserve.hpp"
#include "daily/algorithm/SpecialistJobReassignment.hpp"
#include "daily/algorithm/OneDonationMinima.hpp"
#include "daily/algorithm/CopyOrDecrementSum.hpp"
#include "daily/algorithm/ParallelOrPersonalOrders.hpp"
#include "daily/algorithm/RentOrSellYield.hpp"
#include "daily/algorithm/ReviewCitationIndex.hpp"
#include "daily/algorithm/ManhattanCakeSelection.hpp"
#include "daily/algorithm/PositiveBlankSum.hpp"
#include "daily/algorithm/AlternatingValuationDraft.hpp"
#include "daily/algorithm/LabelSelfFrequency.hpp"
#include "daily/algorithm/UniformDominoFace.hpp"
#include "daily/algorithm/TradeForPrefixVolumes.hpp"
#include "daily/algorithm/WildcardColorPairs.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using U=std::uint32_t;using W=std::uint64_t;using A=std::vector<U>;
std::uint64_t checks=0;
void ck(bool a){if(!a)throw std::runtime_error("oracle 2 mismatch "+std::to_string(checks));++checks;}

bool losing(A& votes,U i,U m,U left,U p){
    if(p==votes.size()){U higher=0;for(auto v:votes)higher+=v>votes[i];return higher>=m;}
    if(p==i)return losing(votes,i,m,left,p+1);
    for(U x=0;x<=left;++x){votes[p]+=x;bool r=losing(votes,i,m,left-x,p+1);votes[p]-=x;if(r)return true;}
    return false;
}
void elections(A v,U m,U budget){
    auto got=guaranteed_election_votes(v,m,budget);
    for(U i=0;i<v.size();++i){
        std::optional<U> want;
        for(U x=0;x<=budget;++x){v[i]+=x;bool loses=losing(v,i,m,budget-x,0);v[i]-=x;if(!loses){want=x;break;}}
        ck(got[i]==want);
    }
}
U assignment(const A& jobs,U at,A& loads){
    if(at==jobs.size())return *std::max_element(loads.begin(),loads.end());
    U best=9999;
    for(U p=0;p<loads.size();++p){U cost=(p==jobs[at]?1:2);loads[p]+=cost;best=std::min(best,assignment(jobs,at+1,loads));loads[p]-=cost;}
    return best;
}
W donate(const std::vector<A>& orig,std::vector<A>& added,std::vector<int>& gone,U at){
    if(at==orig.size()){
        W ans=0;for(U i=0;i<orig.size();++i){
            U mn=UINT32_MAX;
            for(U j=0;j<orig[i].size();++j)if(int(j)!=gone[i])mn=std::min(mn,orig[i][j]);
            for(auto x:added[i])mn=std::min(mn,x);
            ans+=mn;
        }
        return ans;
    }
    W ans=donate(orig,added,gone,at+1);
    for(U g=0;g<orig.size();++g)if(g!=at)for(U j=0;j<orig[at].size();++j){
        gone[at]=int(j);added[g].push_back(orig[at][j]);ans=std::max(ans,donate(orig,added,gone,at+1));added[g].pop_back();gone[at]=-1;
    }
    return ans;
}
U copy_bfs(const A& a,int ceiling){
    using V=std::vector<int>;V x(a.begin(),a.end());std::sort(x.begin(),x.end());
    std::map<V,U> dist;std::queue<V> q;dist[x]=0;q.push(x);
    while(!q.empty()){
        auto s=q.front();q.pop();auto d=dist.at(s);
        if(std::accumulate(s.begin(),s.end(),0)<=ceiling)return d;
        auto offer=[&](V next){std::sort(next.begin(),next.end());if(dist.emplace(next,d+1).second)q.push(next);};
        for(U i=0;i<s.size();++i){V t=s;--t[i];offer(t);for(auto z:s)if(z<s[i]){t=s;t[i]=z;offer(t);}}
    }throw std::logic_error("bfs");
}
U hindex(const A& a){U h=0;for(U j=1;j<=a.size();++j){U n=0;for(auto v:a)n+=v>=j;if(n>=j)h=j;}return h;}
U reviews(A& a,U k,U l){
    if(!k)return hindex(a);
    U best=0;
    for(U m=0;m<(1U<<a.size());++m)if(U(std::popcount(m))<=l){
        for(U i=0;i<a.size();++i)a[i]+=m>>i&1U;
        best=std::max(best,reviews(a,k-1,l));
        for(U i=0;i<a.size();++i)a[i]-=m>>i&1U;
    }
    return best;
}
int draft(const std::vector<DraftValuations>& a,U mask,bool first){
    if(!mask)return 0;
    int best=first?-100000:100000;
    for(U i=0;i<a.size();++i)if(mask>>i&1U){
        auto d=draft(a,mask^(1U<<i),!first)+(first?int(a[i].first):-int(a[i].second));
        best=first?std::max(best,d):std::min(best,d);
    }
    return best;
}
using Col=std::optional<U>;
U match(const std::vector<Col>& a,const std::vector<Col>& b,U at,U used){
    if(at==a.size())return 0;
    U m=match(a,b,at+1,used);
    for(U j=0;j<b.size();++j)if(!(used>>j&1U)&&(!a[at]||!b[j]||a[at]==b[j]))
        m=std::max(m,1+match(a,b,at+1,used|(1U<<j)));
    return m;
}
U book_dfs(A a,U n,U rate,std::map<A,U>& memo){
    std::sort(a.begin(),a.end());if(memo.count(a))return memo[a];
    U k=0;while(std::binary_search(a.begin(),a.end(),k+1))++k;
    if(rate<2)return n;
    for(U mask=0;mask<(1U<<a.size());++mask)if(U(std::popcount(mask))==rate){
        A left;for(U i=0;i<a.size();++i)if(!(mask>>i&1U))left.push_back(a[i]);
        for(U v=1;v<=n;++v){left.push_back(v);k=std::max(k,book_dfs(left,n,rate,memo));left.pop_back();}
    }
    return memo[a]=k;
}
int main(){
    std::mt19937 rng(502);auto num=[&](U x){return static_cast<U>(rng()%x);};
    for(U t=0;t<750;++t){
        U n=1+num(6);A a(n);for(auto& x:a)x=num(6);
        elections(a,1+num(n),num(6));
        HeroReserveIndex hero(a);U x=num(20),y=num(20);
        std::optional<W> train;
        for(U i=0;i<n;++i)if(n>1||!y){
            U own=a[i],others=0;
            for(U j=0;j<n;++j)if(j!=i)others+=a[j];
            W cost=0;while(own<x){++own;++cost;}while(others<y){++others;++cost;}
            if(!train||cost<*train)train=cost;
        }
        ck(hero.minimum_training(x,y)==train);
        A counts;for(U rem=n;rem;){U sz=1+num(rem);counts.push_back(sz);rem-=sz;}
        auto plan=allocate_gift_extrema(a,counts);A used(n);ck(plan.size()==counts.size());
        W actual=0;
        for(U i=0;i<plan.size();++i){ck(plan[i].size()==counts[i]);U mn=99,mx=0;
            for(auto j:plan[i]){ck(j<n&&!used.at(j)++);mn=std::min(mn,a[j]);mx=std::max(mx,a[j]);}
            actual+=mn+mx;}
        A p=a;std::sort(p.begin(),p.end());W optimum=0;
        do{U off=0;W score=0;for(auto c:counts){auto [l,h]=std::minmax_element(p.begin()+off,p.begin()+off+c);score+=*l+*h;off+=c;}optimum=std::max(optimum,score);}while(std::next_permutation(p.begin(),p.end()));
        ck(optimum==actual);
        std::vector<FulfillmentTime> orders;std::vector<DraftValuations> scores;std::vector<std::array<std::int32_t,3>> cakes;std::vector<std::pair<U,U>> bones;
        for(auto v:a){orders.push_back({v,num(10)});scores.push_back({v,num(10)});cakes.push_back({int(v)-2,int(num(11))-5,int(num(9))-4});bones.emplace_back(v,num(4));}
        U k=num(n+2);std::optional<W> best3;std::optional<std::size_t> turns;U duration=9999,edits=n;
        for(U m=0;m<(1U<<n);++m){
            U time1=0,time2=0;std::array<int,3> axis{};std::map<U,U> freq;bool top=true,bottom=true;
            auto face=[&](U i){auto x=bones[i];if(m>>i&1U)std::swap(x.first,x.second);return x;};
            for(U i=0;i<n;++i){auto f=face(i);top=top&&f.first==face(0).first;bottom=bottom&&f.second==face(0).second;
                if(m>>i&1U){time1=std::max(time1,orders[i].parallel);++freq[a[i]];for(U d=0;d<3;++d)axis[d]+=cakes[i][d];}
                else time2+=orders[i].personal;
            }
            auto cnt=U(std::popcount(m));duration=std::min(duration,std::max(time1,time2));
            if(std::all_of(freq.begin(),freq.end(),[](auto p){return p.first==p.second;}))edits=std::min(edits,n-cnt);
            if(cnt==k){W val=0;for(auto z:axis)val+=std::abs(z);if(!best3||val>*best3)best3=val;}
            if((top||bottom)&&(!turns||cnt<*turns))turns=cnt;
        }
        ck(minimum_parallel_personal_time(orders)==duration);ck(maximum_three_attribute_norm(cakes,k)==best3);
        ck(minimum_self_frequency_deletions(a)==edits);ck(minimum_uniform_domino_rotations(bones)==turns);
        auto game=alternating_valuation_draft(scores);
        ck(game.score_difference==draft(scores,(1U<<n)-1,true));
        {
            std::set<std::size_t> unique(game.order.begin(),game.order.end());int score=0;
            for(U i=0;i<game.order.size();++i)score+=i%2?-int(scores.at(game.order[i]).second):int(scores.at(game.order[i]).first);
            ck(unique.size()==n&&score==game.score_difference);
        }
        A b(num(7));for(auto& z:b)z=num(5);
        // Enumerate finite totals independently with DP up to the largest candidate minimum.
        auto totals=[](const A& v){
            std::set<U> d{0};
            for(auto z:v){std::set<U> e;for(auto sum:d)for(U s=z?z:1;s<=(z?z:40)&&sum+s<=40;++s)e.insert(sum+s);d.swap(e);}return d;
        };
        auto left=totals(a),right=totals(b);std::optional<W> sum;
        for(auto v:left){if(right.count(v)){sum=v;break;}}
        ck(minimum_positive_blank_sum(a,b)==sum);
        std::vector<Col> cl,cr;for(auto z:a)cl.push_back(z<2?Col(z):Col{});for(auto z:b)cr.push_back(z<2?Col(z):Col{});
        auto pairs=wildcard_color_pairs(cl,cr);std::set<std::size_t> iused,jused;
        for(auto [i,j]:pairs){ck(iused.insert(i).second&&jused.insert(j).second);ck(!cl.at(i)||!cr.at(j)||cl[i]==cr[j]);}
        ck(pairs.size()==match(cl,cr,0,0));
        U jobs_count=num(8),w=1+num(4);A jobs(jobs_count),work(w),load(w);
        for(auto& owner:jobs){owner=num(w);++work[owner];}ck(minimum_specialist_makespan(work)==assignment(jobs,0,load));
        if(t<300){
            U cap=num(13);A tiny(a.begin(),a.begin()+std::min<U>(n,4));ck(minimum_copy_decrement_sum(tiny,cap)==copy_bfs(tiny,int(cap)));
            U reviews_count=num(3),per=num(5);ck(maximum_review_h_index(a,reviews_count,per)==reviews(a,reviews_count,per));
            auto rate=1+num(4);std::map<A,U> memo;ck(longest_tradable_book_prefix(tiny,rate)==book_dfs(tiny,U(tiny.size()),rate,memo));
        }
        if(t<400){
            U g=1+num(3);std::vector<A> bags(g),received(g);std::vector<int> gone(g,-1);
            for(auto& bag:bags){bag.resize(2+num(3));for(auto& z:bag)z=num(8);}
            ck(maximum_one_donation_minima(bags)==donate(bags,received,gone,0));
        }
        std::vector<YieldBid> bids(num(5));A rent(num(7)),unit_price;
        for(auto& v:bids){v.units=num(5);v.price=num(9);unit_price.insert(unit_price.end(),v.units,v.price);}
        for(auto& f:rent)f=num(15);
        std::sort(unit_price.rbegin(),unit_price.rend());std::sort(rent.rbegin(),rent.rend());W gold=0;
        for(U m=0;m<(1U<<n);++m){U goods=0,rc=0;for(U i=0;i<n;++i){if(m>>i&1U)goods+=a[i];else ++rc;}
            W z=std::accumulate(unit_price.begin(),unit_price.begin()+std::min<std::size_t>(goods,unit_price.size()),W(0))
                +std::accumulate(rent.begin(),rent.begin()+std::min<std::size_t>(rc,rent.size()),W(0));gold=std::max(gold,z);
        }ck(maximum_rent_or_sell(a,bids,rent)==gold);
    }
    A high{UINT32_MAX,UINT32_MAX,UINT32_MAX};auto el=guaranteed_election_votes(high,1,UINT32_MAX);
    ck(el[0]==2147483648U&&el[1]==el[0]&&el[2]==el[0]);
    bool threw=false;try{A y{UINT32_MAX,UINT32_MAX},r;std::vector<YieldBid> b(2,YieldBid{UINT32_MAX,UINT32_MAX});(void)maximum_rent_or_sell(y,b,r);}catch(const std::overflow_error&){threw=true;}ck(threw);
    std::vector<std::array<std::int32_t,3>> v{ {INT32_MIN,INT32_MIN,INT32_MIN} };ck(maximum_three_attribute_norm(v,1)==6442450944ULL);
    std::vector<W> wide{UINT64_MAX,0};auto z=guaranteed_election_votes(wide,1,0);ck(z[0]==0 && !z[1]);
    std::vector<W> zero(2);z=guaranteed_election_votes(zero,1,UINT64_MAX);ck(z[0]==(W{1}<<63) && z[1]==z[0]);
    std::vector<std::array<std::int64_t,3>> large{ {2000000000LL,-9000000000LL,4000000000LL},{7000000000LL,-5000000000LL,3000000000LL},{6000000000LL,-1000000000LL,8000000000LL} };ck(maximum_three_attribute_norm(large,2)==30000000000ULL);
    std::cout<<checks<<" independent and boundary checks passed\n";
}
