#include "daily/algorithm/SynchronousCookieExchange.hpp"
#include "daily/algorithm/WholeDecimalProductPairs.hpp"
#include "daily/algorithm/ProportionalUrnRace.hpp"
#include "daily/algorithm/LimitedCardValueReplacements.hpp"
#include "daily/algorithm/SubsetExtremaProductTotal.hpp"
#include "daily/algorithm/TwoFacedDistinctDisplays.hpp"
#include "daily/algorithm/ContestPenaltyScoreboard.hpp"
#include "daily/algorithm/PancakeParallelEating.hpp"
#include "daily/algorithm/TruthfulAndClaimedWeightDuels.hpp"
#include "daily/algorithm/RentalMarketListings.hpp"
#include "daily/algorithm/YahtzeeCategoryScorecard.hpp"
#include "daily/algorithm/ResidueThreeStoneDuel.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;using namespace eez::daily;
#include <random>
#include <queue>
#include <functional>
using U=uint64_t;static unsigned ncheck=0;
static void ck(bool ok){++ncheck;if(!ok){cerr<<"failed check "<<ncheck<<'\n';abort();}}
static unsigned cake(vector<unsigned> start){
 sort(start.begin(),start.end());start.erase(remove(start.begin(),start.end(),0u),start.end());
 queue<vector<unsigned>> q;map<vector<unsigned>,unsigned> dist;dist[start]=0;q.push(start);
 while(!q.empty()){auto s=q.front();q.pop();auto t=dist.at(s);if(s.empty())return t;
   auto put=[&](vector<unsigned> a){sort(a.begin(),a.end());if(!dist.count(a)){dist[a]=t+1;q.push(a);}};
   vector<unsigned>a;for(auto x:s)if(x>1)a.push_back(x-1);put(a);
   for(unsigned i=0;i<s.size();++i)for(unsigned part=1;part<=s[i]/2;++part){a=s;a[i]-=part;a.push_back(part);put(a);}
 }abort();
}
static bool win3(vector<unsigned> a,unsigned mod,bool first){
 if(a.empty())return false;
 for(unsigned i=0;i<a.size();++i){unsigned v=(mod+a[i])%3;if(!v)continue;auto b=a;b.erase(b.begin()+i);if(win3(b,v,!first)==first)return first;}
 return !first;
}
static int yscore(array<unsigned,5> a,unsigned k,bool full5){
 sort(a.begin(),a.end());int sum=accumulate(a.begin(),a.end(),0);
 if(k<6)return int(count(a.begin(),a.end(),k+1)*(k+1));
 if(k==6)return sum;
 if(k==7||k==8||k==9){for(unsigned i=0;i+unsigned(k-5)<5;++i)if(a[i]==a[i+k-5])return k==9?50:sum;return 0;}
 if(k==12){if(!full5&&a.front()==a.back())return 0;return (a[0]==a[1]&&a[2]==a[4])||(a[0]==a[2]&&a[3]==a[4])?40:0;}
 for(unsigned beg=1;beg<=7-(k-6);++beg){bool ok=true;for(unsigned x=beg;x<beg+(k-6);++x)ok&=find(a.begin(),a.end(),x)!=a.end();if(ok)return k==10?25:35;}return 0;
}
int main(){mt19937 rng(23012);
 for(unsigned a=0;a<=25;++a)for(unsigned b=0;b<=25;++b)for(unsigned c=0;c<=25;++c){optional<unsigned> best;set<array<unsigned,3>> seen;array<unsigned,3> x{a,b,c};unsigned t=0;
    while(seen.insert(x).second){if(x[0]%2||x[1]%2||x[2]%2){best=t;break;}array<unsigned,3> next{};for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)if(i!=j)next[j]+=x[i]/2;x=next;++t;}
    ck(synchronous_cookie_exchange({a,b,c})==best);}
 for(unsigned it=0;it<1500;++it){vector<unsigned>x(rng()%17);vector<string>s;U expected=0;for(unsigned i=0;i<x.size();++i){x[i]=rng()%1000;for(unsigned j=0;j<i;++j)expected+=(x[i]*x[j])%10000==0;
     string v=to_string(x[i]/100)+"."+to_string(x[i]/10%10)+to_string(x[i]%10);s.push_back(v);}ck(whole_decimal_product_pairs(s)==expected);}
 ck(whole_decimal_product_pairs(vector<string>{"0","18446744073.709551615","0.000000001"})==2);
 for(unsigned h=1;h<=7;++h)for(unsigned x=0;x<=h;++x)for(unsigned y=0;y<=h;++y)for(unsigned z=0;z<=h;++z){auto a=proportional_urn_race({x,y,z},h);if(x+y+z==0){ck(!a);continue;}
   map<array<unsigned,3>,long double> states{{{x,y,z},1}};long double stop=0;
   for(unsigned step=0;!states.empty();++step){map<array<unsigned,3>,long double> next;for(auto [s,p]:states){if(*max_element(s.begin(),s.end())>=h){stop+=step*p;continue;}
        for(unsigned i=0;i<3;++i)if(s[i]){auto t=s;++t[i];next[t]+=p*s[i]/(s[0]+s[1]+s[2]);}}states=std::move(next);}ck(a&&abs(*a-stop)<1e-12L);}
 for(unsigned it=0;it<1800;++it){vector<uint32_t>a(rng()%9);for(auto&x:a)x=rng()%14;vector<pair<uint32_t,uint32_t>>o(rng()%6);vector<uint32_t> pool=a;
   for(auto&[n,x]:o){n=rng()%4;x=rng()%15;pool.insert(pool.end(),n,x);}sort(pool.rbegin(),pool.rend());pool.resize(a.size());auto p=limited_card_value_replacements(a,o);auto z=p.final_values;
   ck(z.size()==a.size());for(unsigned i=0;i<z.size();++i)ck(z[i]>=a[i]);sort(z.rbegin(),z.rend());ck(z==pool&&p.sum==accumulate(z.begin(),z.end(),U(0)));}
 constexpr int64_t mod=998244353;for(unsigned it=0;it<1700;++it){vector<int64_t> a(rng()%11);for(auto& x:a)x=int(rng()%31)-15;int64_t sum=0;
    for(unsigned s=1;s<(1u<<a.size());++s){int64_t lo=100,hi=-100;for(unsigned i=0;i<a.size();++i)if(s>>i&1){lo=min(lo,a[i]);hi=max(hi,a[i]);}sum+=lo*hi;}ck(subset_extrema_product_total(a)==(sum%mod+mod)%mod);}
 for(unsigned it=0;it<1700;++it){vector<pair<int64_t,int64_t>>a(rng()%10);for(auto&[x,y]:a){x=int(rng()%8)-3;y=int(rng()%8)-3;}size_t best=0;
    for(unsigned s=0;s<(1u<<a.size());++s){set<int64_t> seen;for(unsigned i=0;i<a.size();++i)seen.insert(s>>i&1?a[i].second:a[i].first);best=max(best,seen.size());}
    ck(two_faced_distinct_displays(a)==best);}
 for(unsigned it=0;it<900;++it){vector<ContestSubmission>a;for(unsigned t=0;t<40;++t)if(rng()%2)a.push_back({unsigned(rng()%8),unsigned(rng()%4),t,"CIRU"[rng()%4]});unsigned price=rng()%23;auto v=contest_penalty_scoreboard(a,price);
    vector<tuple<int,U,unsigned>> gold;for(unsigned id=0;id<8;++id){if(none_of(a.begin(),a.end(),[&](auto z){return z.team==id;}))continue;unsigned solved=0;U penalty=0;
      for(unsigned p=0;p<4;++p){unsigned wrong=0;for(auto z:a)if(z.team==id&&z.problem==p){if(z.verdict=='I')++wrong;if(z.verdict=='C'){++solved;penalty+=z.time+price*wrong;break;}}}
      gold.emplace_back(-int(solved),penalty,id);}sort(gold.begin(),gold.end());ck(v.size()==gold.size());for(unsigned i=0;i<v.size();++i)ck(make_tuple(-int(v[i].solved),v[i].penalty,v[i].team)==gold[i]);}
 for(unsigned a=0;a<=6;++a)for(unsigned b=0;b<=5;++b)for(unsigned c=0;c<=3;++c){auto z=pancake_parallel_eating(vector<uint32_t>{a,b,c});ck(z.minutes==cake({a,b,c})&&z.splits+z.eating==z.minutes);}
 for(unsigned n=0;n<=5;++n)for(unsigned s=0;s<(1u<<(2*n));++s)if(unsigned(popcount(s))==n){vector<int64_t>a,b;for(unsigned j=0;j<2*n;++j)(s>>j&1?a:b).push_back(j);auto z=weight_duel_scores(a,b);size_t honest=0,bluff=0;
   do{auto t=b;size_t score=0;for(auto x:a){auto it=upper_bound(t.begin(),t.end(),x);if(it==t.end())it=t.begin();score+=x>*it;t.erase(it);}honest=max(honest,score);score=0;for(unsigned i=0;i<n;++i)score+=a[i]>b[i];bluff=max(bluff,score);}while(next_permutation(a.begin(),a.end()));ck(z.truthful==honest&&z.claimed==bluff);}
 for(unsigned run=0;run<300;++run){vector<array<uint32_t,3>>a;map<pair<unsigned,unsigned>,bool> rent;for(unsigned s=0;s<6;++s)for(unsigned m=0;m<5;++m)if(rng()%2){a.push_back({s,m,uint32_t(rng()%8)});rent[{s,m}]=false;}
    RentalMarketListings v(a);for(unsigned j=0;j<100;++j){unsigned s=rng()%7,m=rng()%6;bool take=rng()%2;auto it=rent.find({s,m});bool ok=it!=rent.end()&&it->second!=take;ck((take?v.rent(s,m):v.drop(s,m))==ok);if(ok)it->second=take;
      auto k=rng()%5;auto sorted=a;sort(sorted.begin(),sorted.end(),[](auto x,auto y){return tie(x[2],x[0],x[1])<tie(y[2],y[0],y[1]);});
      vector<uint32_t> av;vector<pair<uint32_t,uint32_t>> out;for(auto [sh,mo,p]:sorted){if(rent.at({sh,mo})){if(out.size()<k)out.emplace_back(sh,mo);}else if(mo==m&&av.size()<k)av.push_back(sh);}
      ck(v.available(m,k)==av&&v.rented(k)==out);}}
 for(unsigned it=0;it<45;++it){bool f=it%2;array<array<unsigned,5>,13>a;for(auto&r:a)for(auto& x:r)x=1+rng()%6;
   array<array<int,13>,13> score{};for(unsigned i=0;i<13;++i)for(unsigned j=0;j<13;++j)score[i][j]=yscore(a[i],j,f);
   array<int,8192> up{},dn{};for(unsigned s=1;s<8192;++s){unsigned k=popcount(s);for(unsigned b=s;b;b&=b-1){unsigned i=countr_zero(b),t=s^(1u<<i);
      if(k<=6)up[s]=max(up[s],up[t]+score[i][k-1]);
      if(k<=7)dn[s]=max(dn[s],dn[t]+score[i][13-k]);}}
   int best=0;for(unsigned s=0;s<8192;++s)if(popcount(s)==6){auto u=up[s];best=max(best,u+(u>=63?35:0)+dn[8191^s]);}
   auto z=yahtzee_scorecard(a,f);ck(z.total==unsigned(best));set<unsigned> used;unsigned val=0;for(unsigned j=0;j<13;++j){ck(z.round[j]<13&&used.insert(z.round[j]).second&&z.score[j]==unsigned(score[z.round[j]][j]));val+=z.score[j];if(j==5){ck(z.bonus==(val>=63?35u:0u));val+=z.bonus;}}ck(z.total==val);}
 for(unsigned x=0;x<=3;++x)for(unsigned y=0;y<6;++y)for(unsigned z=0;z<6;++z)if(x+y+z<=9){vector<unsigned>a(x,0);a.insert(a.end(),y,1);a.insert(a.end(),z,2);ck(residue_three_stone_duel(a)==win3(a,0,true));}
 cout<<ncheck<<" independent and boundary checks passed\n";
}
