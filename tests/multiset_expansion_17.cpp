#include <set>
#include "daily/algorithm/DistinctPackCollector.hpp"
#include "daily/algorithm/ExposedCylinderSyrup.hpp"
#include "daily/algorithm/DailyCareerPercentages.hpp"
#include "daily/algorithm/UpgradeCookieFarms.hpp"
#include "daily/algorithm/ReservedSeatPromotions.hpp"
#include "daily/algorithm/EqualServingPieceCuts.hpp"
#include "daily/algorithm/ImageGroupMedianPrize.hpp"
#include "daily/algorithm/AsymmetricTeachingPairs.hpp"
#include "daily/algorithm/MentorRatingCeilings.hpp"
#include "daily/algorithm/FractionalTwoActivityFrontier.hpp"
#include "daily/algorithm/TimeDecayingEnergyStones.hpp"
#include "daily/algorithm/IsoscelesTrapezoidStickCounts.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
#include <bit>
#include <random>
using U=uint64_t;static unsigned calls=0;static void ck(bool b){++calls;if(!b){cerr<<"check "<<calls<<"\n";abort();}}
int main(){mt19937 g(17111);
 for(unsigned n=0;n<=8;++n)for(unsigned d=0;d<=n;++d){auto z=distinct_pack_collector(n,d);if(!d&&n){ck(!z);continue;}unsigned lim=1u<<n;vector<unsigned>packs;for(unsigned s=0;s<lim;++s)if(unsigned(popcount(s))==d)packs.push_back(s);
    vector<long double>v(lim);for(unsigned s=lim-1;s-->0;){unsigned useful=0;long double sum=packs.size();for(auto m:packs)if((s|m)!=s){++useful;sum+=v[s|m];}v[s]=sum/useful;}ck(z&&abs(*z-v[0])<1e-12L);}
 for(unsigned it=0;it<1600;++it){unsigned n=g()%11,k=g()%12;vector<pair<uint32_t,uint32_t>>a(n);for(auto&[r,h]:a){r=g()%10;h=g()%10;}auto z=exposed_cylinder_syrup(a,k);ck(bool(z)==(k<=n));if(!z)continue;U best=0;
    for(unsigned s=0;s<(1u<<n);++s)if(unsigned(popcount(s))==k){U top=0,sum=0;for(unsigned i=0;i<n;++i)if(s>>i&1){auto[r,h]=a[i];sum+=2*r*h;top=max<U>(top,r);}best=max(best,sum+top*top);}
    ck(z->area_over_pi==best&&z->items.size()==k&&set<size_t>(z->items.begin(),z->items.end()).size()==k);U top=0,sum=0;for(auto i:z->items){ck(i<n);sum+=2*a[i].first*a[i].second;top=max<U>(top,a[i].first);}ck(sum+top*top==best);}
 for(unsigned n=0;n<=10;++n)for(unsigned day=0;day<=100;day+=5)for(unsigned all=0;all<=100;all+=10){bool ok=false;for(unsigned t=1;t<=n&&!ok;++t)for(unsigned w=0;w<=t&&!ok;++w)if(100*w==t*day){
     for(unsigned length=t;length<=1000;++length){if(length*all%100)continue;unsigned wins=length*all/100;if(wins>=w&&length-wins>=t-w){ok=true;break;}}}
    auto z=daily_career_percentages(n,day,all);ck(bool(z)==ok);if(z){unsigned games=z->today_wins+z->today_losses,W=z->today_wins+z->past_wins,L=z->today_losses+z->past_losses;ck(games&&games<=n&&100*z->today_wins==games*day&&100*W==(W+L)*all);}}
 for(unsigned it=0;it<500;++it){long double cost=1+g()%20,inc=g()%10,x=g()%180,rate=1+g()%7;auto z=upgrade_cookie_farms(cost,inc,x,rate);long double best=x/rate,elapsed=0;
    for(unsigned k=1;k<=200;++k){elapsed+=cost/(rate+(k-1)*inc);best=min(best,elapsed+x/(rate+k*inc));}ck(abs(z.time-best)<1e-12L);}
 for(unsigned it=0;it<570;++it){unsigned seats=1+g()%3,n=g()%7;vector<pair<size_t,uint32_t>>a(n);for(auto&[s,c]:a){s=g()%seats;c=g()%3;}auto v=reserved_seat_promotions(seats,a);unsigned ans_r=0,ans_p=0;
    for(unsigned R=0;R<=n;++R){vector<unsigned>sm(R),cm(R);unsigned best=n+1;auto en=[&](auto&&self,unsigned i,unsigned promo)->void{if(promo>=best)return;if(i==n){best=promo;return;}auto [maxseat,c]=a[i];for(unsigned r=0;r<R;++r)if(!(cm[r]>>c&1))for(unsigned s=0;s<=maxseat;++s)if(!(sm[r]>>s&1)){cm[r]|=1u<<c;sm[r]|=1u<<s;self(self,i+1,promo+(s<maxseat));cm[r]^=1u<<c;sm[r]^=1u<<s;}};en(en,0,0);if(best<=n){ans_r=R;ans_p=best;break;}}
    ck(v.rides==ans_r&&v.promotions==ans_p);}
 for(unsigned it=0;it<350;++it){unsigned n=1+g()%6,d=1+g()%6;vector<U>a(n);for(auto&x:a)x=1+g()%9;auto z=equal_serving_piece_cuts(a,d);unsigned best=999;
    auto exact=[&](unsigned p,unsigned q){vector<unsigned> v(d+1,999);v[0]=0;for(auto x:a){auto w=v;for(unsigned h=1;h<=d&&U(h)*p<=x*q;++h)for(unsigned j=0;j+h<=d;++j)w[j+h]=min(w[j+h],v[j]+h-unsigned(U(h)*p==x*q));v=w;}return v[d];};
    for(unsigned p=1;p<=12;++p)for(unsigned q=1;q<=d+2;++q)best=min(best,exact(p,q));
    ck(z&&z->cuts==best&&exact(unsigned(z->numerator),z->denominator)==best);}
 for(unsigned it=0;it<430;++it){unsigned n=1+g()%7,k=1+g()%n;vector<int32_t>a(n);for(auto&x:a)x=int(g()%15)-7;vector<vector<int>>groups(k);int best=-9999;
    auto go=[&](auto&&self,unsigned i,unsigned used)->void{if(i==n){if(used!=k)return;int sum=0;for(auto v:groups){sort(v.begin(),v.end());sum+=v[(v.size()-1)/2]+v[v.size()/2];}best=max(best,sum);return;}for(unsigned j=0;j<min(k,used+1);++j){groups[j].push_back(a[i]);self(self,i+1,max(used,j+1));groups[j].pop_back();}};go(go,0,0);ck(image_group_median_prize(a,k)==best);}
 for(unsigned it=0;it<590;++it){unsigned n=g()%12;vector<vector<uint32_t>> a(n);for(auto&v:a){v.resize(g()%7);for(auto&x:v)x=g()%9;}U cnt=0;for(auto const&x:a)for(auto const&y:a){bool has=false;for(auto s:x)has|=find(y.begin(),y.end(),s)==y.end();cnt+=has;}ck(asymmetric_teaching_pairs(a)==cnt);}
 for(unsigned it=0;it<670;++it){unsigned n=g()%16,k=g()%6;vector<uint32_t>a(n);for(auto&x:a)x=g()%19;auto z=mentor_rating_ceilings(a,k);for(unsigned i=0;i<n;++i){optional<uint32_t>hi;for(unsigned j=0;j<n;++j)if(i!=j&&a[j]<=U(a[i])*k&&(!hi||a[j]>*hi))hi=a[j];
      ck(bool(hi)==bool(z[i])&&(!hi||(*z[i]<n&&*z[i]!=i&&a[*z[i]]==*hi)));}}
 for(unsigned it=0;it<200;++it){unsigned n=g()%8;vector<pair<uint32_t,uint32_t>> a(n);for(auto&[c,e]:a){c=g()%9;e=g()%9;}FractionalTwoActivityFrontier f(a);
   for(unsigned query=0;query<32;++query){int C=g()%35,E=g()%35;bool possible=false;
    for(unsigned s=0;s<(1u<<n)&&!possible;++s){int c=0,e=0;for(unsigned i=0;i<n;++i){if(s>>i&1)c+=int(a[i].first);else e+=int(a[i].second);}if(e<E)continue;if(c>=C){possible=true;break;}
      for(unsigned i=0;i<n;++i)if(!(s>>i&1)&&int(a[i].first)>=C-c&&int(a[i].second)*(C-c)<=int(a[i].first)*(e-E))possible=true;}
    ck(f.feasible(C,E)==possible);}}
 for(unsigned it=0;it<450;++it){unsigned n=g()%8;vector<DecayingStone>a(n);for(auto&x:a){x.duration=1+g()%6;x.reward=g()%25;x.loss=g()%9;}U best=0;
    auto go=[&](auto&&self,unsigned used,unsigned t,U v)->void{best=max(best,v);for(unsigned i=0;i<n;++i)if(!(used>>i&1)){auto x=a[i];self(self,used|(1u<<i),t+x.duration,v+unsigned(max(0,int(x.reward)-int(t*x.loss))));}};go(go,0,0,0);ck(time_decaying_energy_stones(a)==best);}
 for(unsigned it=0;it<1100;++it){unsigned n=g()%12;vector<uint32_t>a(n);for(auto&x:a)x=1+g()%9;U cnt=0;
    for(unsigned i=0;i<n;++i){for(unsigned j=0;j<i;++j){for(unsigned k=0;k<j;++k){for(unsigned l=0;l<k;++l){array<unsigned,4> v{a[i],a[j],a[k],a[l]};sort(v.begin(),v.end());bool works=false;
      do{if(v[0]==v[1]&&v[2]<v[3]&&v[3]-v[2]<2*v[0])works=true;}while(!works&&next_permutation(v.begin(),v.end()));cnt+=works;}}}}
    ck(isosceles_trapezoid_stick_count(a)==cnt);}
 cout<<calls<<" independent and boundary checks passed\n";
}
