#include <set>
#include <map>
#include "daily/algorithm/BestBinomialCardPair.hpp"
#include "daily/algorithm/FadingHappinessSelections.hpp"
#include "daily/algorithm/RepeatedMinimumMultipliers.hpp"
#include "daily/algorithm/ParallelUnitTakeaway.hpp"
#include "daily/algorithm/FourDayPailExchanges.hpp"
#include "daily/algorithm/PatienceLineMinimum.hpp"
#include "daily/algorithm/IndependentDrawInversions.hpp"
#include "daily/algorithm/YumChaTableOrder.hpp"
#include "daily/algorithm/OvertimeRoutePairs.hpp"
#include "daily/algorithm/AnnualStrongestRetirement.hpp"
#include "daily/algorithm/MaximumIncrementProduct.hpp"
#include "daily/algorithm/RisingEmptyBottleCost.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
#include <random>
using U=uint64_t;static unsigned checks=0;static void ck(bool good){++checks;if(!good){cerr<<"failed check "<<checks<<'\n';abort();}}
int main(){mt19937 g(1607);array<array<U,32>,32> c{};c[0][0]=1;for(unsigned i=1;i<=31;++i){c[i][0]=1;for(unsigned j=1;j<=i;++j)c[i][j]=c[i-1][j]+c[i-1][j-1];}
 for(unsigned it=0;it<2000;++it){vector<uint32_t>a(g()%15);for(auto&x:a)x=g()%32;auto z=best_binomial_card_pair(a);ck(bool(z)==(a.size()>=2));if(z){auto [i,j]=*z;U best=0;for(unsigned h=0;h<a.size();++h)for(unsigned k=0;k<a.size();++k)if(h!=k&&a[h]>=a[k])best=max(best,c[a[h]][a[k]]);ck(i<a.size()&&j<a.size()&&i!=j&&a[i]>=a[j]&&c[a[i]][a[j]]==best);}}
 for(unsigned it=0;it<450;++it){unsigned n=g()%8,k=g()%(n+1),dec=g()%4;vector<uint32_t>a(n);for(auto&x:a)x=g()%12;
   auto z=fading_happiness_selections(a,k,dec);vector<unsigned>id(n);iota(id.begin(),id.end(),0);U best=0;auto score=[&](auto const&ids){auto v=a;U t=0;for(unsigned j=0;j<k;++j){t+=v[ids[j]];for(auto&x:v)x=x>dec?x-dec:0;}return t;};
   do{best=max(best,score(id));}while(next_permutation(id.begin(),id.end()));ck(z.total==best&&z.order.size()==k&&set<size_t>(z.order.begin(),z.order.end()).size()==k&&score(z.order)==best);}
 for(unsigned it=0;it<3500;++it){unsigned n=1+g()%12,k=g()%18,m=g()%7;vector<uint32_t>a(n);for(auto&x:a)x=g()%18;vector<U>p(a.begin(),a.end());for(unsigned j=0;j<k;++j)*min_element(p.begin(),p.end())*=m;
    auto z=repeated_minimum_multipliers(a,k,m);for(unsigned i=0;i<n;++i)ck(z[i]==p[i]%1000000007);}
 {U k=numeric_limits<U>::max();vector<uint32_t>a{2};auto z=repeated_minimum_multipliers(a,k,2);U pow=2,e=k,b=2;while(e){if(e&1)pow=pow*b%1000000007;b=b*b%1000000007;e/=2;}ck(z[0]==pow);}
 map<array<unsigned,4>,bool> memo;auto game=[&](auto&&self,array<unsigned,4>a)->bool{auto it=memo.find(a);if(it!=memo.end())return it->second;
    for(unsigned m=1;m<16;++m){auto b=a;bool ok=true;for(unsigned i=0;i<4;++i)if(m>>i&1){if(!b[i]){ok=false;break;}--b[i];}if(ok&&!self(self,b))return memo[a]=true;}return memo[a]=false;};
 for(unsigned s=0;s<625;++s){unsigned code=s;array<unsigned,4>a;for(auto&x:a){x=code%5;code/=5;}vector<U>p(a.begin(),a.end());auto z=parallel_unit_takeaway(p);ck(bool(z)==game(game,a));if(z){for(auto j:*z){ck(j<4&&a[j]>0);--a[j];}ck(!game(game,a));}}
 for(unsigned it=0;it<300;++it){vector<uint32_t>a(g()%6),b(g()%6);for(auto p:{&a,&b})for(auto&x:*p)x=g()%9;set<int64_t> gold;
   auto visit=[&](auto&&self,vector<uint32_t>f,vector<uint32_t>t,unsigned day,int64_t v)->void{if(day==4){gold.insert(v);return;}for(unsigned j=0;j<f.size();++j){auto x=f,y=t;auto cap=x[j];x.erase(x.begin()+j);y.push_back(cap);self(self,y,x,day+1,v+(day%2?int64_t(cap):-int64_t(cap)));}};visit(visit,a,b,0,0);
   ck(four_day_pail_exchanges(a,b)==vector<int64_t>(gold.begin(),gold.end()));}
 for(unsigned it=0;it<600;++it){vector<U> a(g()%8);for(auto&x:a)x=g()%8;auto z=patience_line_minimum(a);auto v=a;sort(v.begin(),v.end());size_t best=a.size();do{size_t n=0;for(auto w:v)n+=w>=n;best=min(n,best);}while(next_permutation(v.begin(),v.end()));
   size_t real=0;set<size_t> ix;for(auto j:z.arrival){ck(j<a.size()&&ix.insert(j).second);real+=real<=a[j];}ck(z.joined==best&&real==best&&ix.size()==a.size());}
 for(unsigned it=0;it<260;++it){vector<unsigned>a(g()%7),p;for(auto&x:a)x=1+g()%5;U sum=0,count=0;auto en=[&](auto&&self,unsigned i)->void{if(i==a.size()){++count;for(unsigned h=0;h<i;++h)for(unsigned j=h+1;j<i;++j)sum+=p[h]>p[j];return;}for(unsigned x=1;x<=a[i];++x){p.push_back(x);self(self,i+1);p.pop_back();}};en(en,0);U scaled=sum*1000000,ans=scaled/count,rem=scaled%count;if(2*rem>count||(2*rem==count&&(ans&1)))++ans;ck(independent_draw_inversion_millionths(a)==ans);}
 ck(independent_draw_inversion_millionths(vector<unsigned>{2,64})==7812);ck(independent_draw_inversion_millionths(vector<unsigned>{4,64})==23438);
 for(unsigned it=0;it<800;++it){unsigned n=1+g()%5,x=g()%30,t=g()%10;vector<pair<uint32_t,uint32_t>>a(g()%7);for(auto&[pr,va]:a){pr=g()%14;va=g()%18;}optional<U> best;
   auto en=[&](auto&&self,unsigned i,unsigned cost,unsigned dishes,U val)->void{if(i==a.size()){if(dishes<=2*n&&(11*(cost+t*n)+9)/10<=x*n&&(!best||val>*best))best=val;return;}for(unsigned k=0;k<=2;++k)self(self,i+1,cost+a[i].first*k,dishes+k,val+a[i].second*k);};en(en,0,0,0,0);ck(yum_cha_table_order(n,x,t,a)==best);}
 for(unsigned it=0;it<650;++it){unsigned n=g()%8,limit=g()%20;vector<uint32_t>a(n),b(n);for(auto p:{&a,&b})for(auto& x:*p)x=g()%20;auto cpy=b;sort(cpy.begin(),cpy.end());U best=~U(0);do{U val=0;for(unsigned i=0;i<n;++i)val+=unsigned(max(0,int(a[i]+cpy[i])-int(limit)));best=min(best,val);}while(next_permutation(cpy.begin(),cpy.end()));auto z=overtime_route_pairs(a,b,limit);U sum=0;set<size_t> ids;for(unsigned i=0;i<n;++i){auto j=z.evening_at_morning[i];ck(j<n&&ids.insert(j).second);sum+=unsigned(max(0,int(a[i]+b[j])-int(limit)));}ck(sum==best&&z.excess==best);}
 for(unsigned it=0;it<500;++it){unsigned n=g()%15,Y=g()%9;vector<pair<int32_t,int32_t>>a(n);for(auto&[y,s]:a){y=int(g()%12)-5;s=int(g()%12)-4;}auto z=annual_strongest_retirement(a,-5,Y);vector<bool> used(n);
   for(unsigned t=0;t<Y;++t){optional<size_t> best;for(unsigned i=0;i<n;++i)if(!used[i]&&a[i].first<=int(t)-5&&(!best||a[i].second>a[*best].second))best=i;ck(z[t]==best);if(best)used[*best]=true;}}
 for(unsigned it=0;it<700;++it){unsigned n=1+g()%6,k=g()%7;vector<uint32_t>a(n);for(auto&x:a)x=g()%8;U best=0;
   auto rec=[&](auto&&self,unsigned i,unsigned left,U prod)->void{if(i+1==n){best=max(best,prod*(a[i]+left));return;}for(unsigned j=0;j<=left;++j)self(self,i+1,left-j,prod*(a[i]+j));};rec(rec,0,k,1);
   auto z=maximum_increment_product(a,k);U sum=0,prod=1;for(unsigned j=0;j<n;++j){ck(z.values[j]>=a[j]);sum+=z.values[j]-a[j];prod*=z.values[j];}ck(sum==k&&best==prod&&z.product==best%1000000007);}
 for(unsigned initial=0;initial<60;++initial)for(unsigned fee=1;fee<16;++fee)for(unsigned up=0;up<8;++up){auto z=rising_empty_bottle_cost(initial,fee,up);if(initial&&fee==1&&!up){ck(!z);continue;}unsigned price=fee,n=initial,ex=0;while(n>=price){n=n-price+1;price+=up;++ex;}ck(z&&z->drinks==initial+ex&&z->exchanges==ex);}
 cout<<checks<<" independent and boundary checks passed\n";
}
