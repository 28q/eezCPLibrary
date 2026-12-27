#include "daily/algorithm/FirstGenreShoppingReward.hpp"
#include "daily/algorithm/PublicLowerCardExchange.hpp"
#include "daily/algorithm/TwoMachineStageQuota.hpp"
#include "daily/algorithm/PairFloorQuotientSum.hpp"
#include "daily/algorithm/OptimalDivisionServices.hpp"
#include "daily/algorithm/DestructiveColorBoxUnions.hpp"
#include "daily/algorithm/DieProductHitChance.hpp"
#include "daily/algorithm/FiniteRerollStoppingValue.hpp"
#include "daily/algorithm/CampaignSpeakerSwings.hpp"
#include "daily/algorithm/NoOtherListedDivisors.hpp"
#include "daily/algorithm/SwissGestureTournament.hpp"
#include "daily/algorithm/CapacityBoxJewelPacking.hpp"
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
#include <cassert>
#include <random>
using U=uint64_t;using P=pair<uint32_t,uint32_t>;
static unsigned checks=0;
static void test(bool ok){++checks;if(!ok){cerr<<"failed check "<<checks<<'\n';abort();}}
static bool cards(vector<int>a,vector<int>b,vector<int>c){
 for(unsigned i=0;i<a.size();++i){auto d=a,e=c;d.erase(d.begin()+i);e.push_back(a[i]);if(!cards(b,d,e))return true;
    for(unsigned j=0;j<c.size();++j)if(c[j]<a[i]){auto dd=d,ee=e;dd.push_back(c[j]);ee.erase(ee.begin()+j);if(!cards(b,dd,ee))return true;}}
 return false;
}
static U draw(U n,U k){if(k==n)return 1;if(k>n/2)return 0;
 U sum=0;for(U d=2;d<=6;++d)sum+=draw(n,k*d);return sum%998244353*598946612%998244353;}
int main(){mt19937 g(20261227);
 for(unsigned it=0;it<2000;++it){unsigned n=g()%10,b=g()%15,bonus=g()%8;vector<GenrePurchase> a;for(unsigned i=0;i<n;++i)a.push_back({uint32_t(1+g()%7),uint32_t(g()%8),uint32_t(g()%4)});
   U best=0;for(unsigned s=0;s<(1u<<n);++s){unsigned cost=0,sum=0;set<unsigned> types;for(unsigned i=0;i<n;++i)if(s>>i&1){cost+=a[i].price;sum+=a[i].value;types.insert(a[i].genre);}if(cost<=b)best=max<U>(best,sum+bonus*types.size());}test(first_genre_shopping_reward(a,b,bonus)==best);}
 for(unsigned s=0;s<729;++s){unsigned code=s;vector<int> hands[3];for(unsigned i=0;i<6;++i){hands[code%3].push_back(int(i%3));code/=3;}test(public_lower_card_exchange(hands[0],hands[1],hands[2])==cards(hands[0],hands[1],hands[2]));}
 for(unsigned it=0;it<1500;++it){unsigned n=1+g()%4,b=g()%22;vector<MachineStage> a;for(unsigned i=0;i<n;++i)a.push_back({uint32_t(1+g()%5),uint32_t(1+g()%7),uint32_t(1+g()%5),uint32_t(1+g()%7)});
   vector<unsigned> prev(b+1,999999);for(auto [x,p,y,q]:a){vector<unsigned> next(b+1);for(unsigned i=0;i*p<=b;++i)for(unsigned j=0;i*p+j*q<=b;++j){auto rem=i*p+j*q;for(auto k=rem;k<=b;++k)next[k]=max(next[k],min(prev[k-rem],i*x+j*y));}prev=next;}test(two_machine_stage_quota(a,b)==prev[b]);}
 for(unsigned it=0;it<5000;++it){vector<uint32_t>a(g()%14);for(auto& x:a)x=1+g()%28;U qs=0;vector<size_t> ids;
    for(unsigned i=0;i<a.size();++i){bool ok=true;for(unsigned j=0;j<a.size();++j){if(i!=j&&a[i]%a[j]==0)ok=false;if(i<j)qs+=max(a[i],a[j])/min(a[i],a[j]);}if(ok)ids.push_back(i);}
    test(no_other_listed_divisors(a)==ids);test(pair_floor_quotient_sum(a)==qs);}
 for(unsigned aa=2;aa<=6;++aa)for(unsigned x=0;x<6;++x)for(unsigned y=0;y<6;++y){vector<long double>d(80,1e5L);d[0]=0;
    for(unsigned it=0;it<95;++it)for(unsigned n=1;n<d.size();++n){long double s=0;for(unsigned div=1;div<=6;++div)s+=d[n/div];d[n]=min(x+d[n/aa],y+s/6);}
    for(unsigned n=0;n<d.size();++n)test(abs(optimal_division_service(n,aa,x,y)-d[n])<1e-11L);}
 for(unsigned it=0;it<300;++it){size_t n=1+g()%20;vector<int64_t> c(n);vector<vector<int64_t>> slow(n);for(unsigned i=0;i<n;++i){c[i]=g()%5;slow[i]={c[i]};}DestructiveColorBoxes d(c);
    for(unsigned step=0;step<60;++step){auto i=g()%n,j=g()%n;if(i!=j){slow[j].insert(slow[j].end(),slow[i].begin(),slow[i].end());slow[i].clear();}test(d.move_all(i,j)==set<int64_t>(slow[j].begin(),slow[j].end()).size());test(d.distinct(i)==set<int64_t>(slow[i].begin(),slow[i].end()).size());}}
 for(unsigned n=1;n<=500;++n)test(die_product_hit_chance(n)==draw(n,1));
 for(unsigned it=0;it<700;++it){vector<int32_t>a(1+g()%10);for(auto&v:a)v=int(g()%17)-8;auto k=g()%10;auto v=finite_reroll_values(a,k);test(v.size()==k);
   long double prev=0;for(unsigned j=0;j<k;++j){long double next=0;for(auto z:a)next+=j?max<long double>(z,prev):z;prev=next/a.size();test(abs(prev-v[j])<1e-12L);}}
 for(unsigned it=0;it<1800;++it){unsigned n=g()%10;vector<P>a(n);for(auto&[x,y]:a){x=g()%6;y=g()%6;}unsigned best=n+1;
   for(unsigned mask=0;mask<(1u<<n);++mask){unsigned own=0,other=0;for(unsigned i=0;i<n;++i){auto [x,y]=a[i];if(mask>>i&1)own+=x+y;else other+=x;}if(own>other)best=min(best,unsigned(popcount(mask)));}
   auto v=campaign_speaker_swings(a);test(bool(v)==(best<=n));if(v){test(v->size()==best);unsigned mask=0;for(auto x:*v){test(x<n&&!(mask>>x&1));mask|=1u<<x;}unsigned own=0,other=0;for(unsigned i=0;i<n;++i){auto [x,y]=a[i];if(mask>>i&1)own+=x+y;else other+=x;}test(own>other);}}
 for(unsigned it=0;it<900;++it){unsigned n=2*(g()%6),r=g()%6;vector<string>a(n);string abc="GCP";for(auto& s:a)for(unsigned j=0;j<r;++j)s+=abc[g()%3];vector<size_t>w(n),pos(n);iota(pos.begin(),pos.end(),0);
   for(unsigned j=0;j<r;++j){auto old=w;for(unsigned i=0;i<n;++i){auto p=find(pos.begin(),pos.end(),pos[i]^1u)-pos.begin();auto u=abc.find(a[i][j]),v=abc.find(a[p][j]);w[i]=old[i]+((u+1)%3==v);}
     for(unsigned i=0;i<n;++i){pos[i]=0;for(unsigned h=0;h<n;++h)pos[i]+=(w[h]>w[i]||(w[h]==w[i]&&h<i));}}
   auto z=swiss_gesture_tournament(a);test(z.size()==n);for(unsigned i=0;i<n;++i)test(z[pos[i]]==make_pair(size_t(i),w[i]));}
 for(unsigned it=0;it<1000;++it){unsigned n=g()%7,m=g()%6;vector<P> a(n);for(auto&[w,v]:a){w=g()%9;v=g()%9;}vector<uint32_t>b(m);for(auto&c:b)c=g()%9;
   auto rec=[&](auto&& self,unsigned room,unsigned used)->U{if(room==m)return 0;U best=self(self,room+1,used);for(unsigned i=0;i<n;++i)if(!(used>>i&1)&&a[i].first<=b[room])best=max(best,a[i].second+self(self,room+1,used|(1u<<i)));return best;};
   auto z=capacity_box_jewel_packing(a,b);test(z.value==rec(rec,0,0));test(z.item_at_box.size()==m);U val=0;unsigned used=0;for(unsigned j=0;j<m;++j)if(z.item_at_box[j]){auto i=*z.item_at_box[j];test(i<n&&!(used>>i&1)&&a[i].first<=b[j]);used|=1u<<i;val+=a[i].second;}test(val==z.value);}
 cout<<checks<<" independent and boundary checks passed\n";
}
