#include "daily/algorithm/NonmultipleScoreSelection.hpp"
#include "daily/algorithm/WeeklyOverlapShopProfits.hpp"
#include "daily/algorithm/ThreeCustomRodOrders.hpp"
#include "daily/algorithm/DoublingTicketChance.hpp"
#include "daily/algorithm/NonorthogonalBagSelections.hpp"
#include "daily/algorithm/CappedUpgradeStaffing.hpp"
#include "daily/algorithm/GreedyCashMachine.hpp"
#include "daily/algorithm/ChangingTwoListPairSums.hpp"
#include "daily/algorithm/NearestEligibleRoomId.hpp"
#include "daily/algorithm/ForbiddenGapSubsetCounts.hpp"
#include "daily/algorithm/MinimumForbiddenPairSum.hpp"
#include "daily/algorithm/RunningRewardThresholds.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
#include <random>
using U=uint64_t;using S=int64_t;static unsigned checks=0;
static void ck(bool v){++checks;if(!v){cerr<<"check "<<checks<<'\n';abort();}}
int main(){mt19937 gen(202615);
 for(unsigned it=0;it<1600;++it){unsigned n=gen()%10,d=1+gen()%15;vector<uint32_t>a(n);for(auto&x:a)x=gen()%14;optional<U> best;
    for(unsigned s=0;s<(1u<<n);++s){U v=0;for(unsigned i=0;i<n;++i)if(s>>i&1)v+=a[i];if(v%d&&(!best||v>*best))best=v;}auto z=nonmultiple_score_selection(a,d);ck(bool(z)==bool(best));if(z){ck(z->sum==*best);U sum=0;for(unsigned i=0;i<n;++i)if(z->discarded!=i)sum+=a[i];ck(sum==*best);}}
 for(unsigned it=0;it<600;++it){unsigned w=1+gen()%7;vector<OverlapProfitShop>a(gen()%7);for(auto&z:a){z.mask=gen()%(1u<<w);for(unsigned i=0;i<=w;++i)z.profit.push_back(int(gen()%25)-12);}auto r=weekly_overlap_shop_profits(w,a);S best=numeric_limits<S>::min();
    for(unsigned mask=1;mask<(1u<<w);++mask){S val=0;for(auto&p:a){unsigned k=0;for(unsigned i=0;i<w;++i)k+=((mask>>i)&(p.mask>>i)&1u);val+=p.profit[k];}best=max(best,val);if(r.mask==mask)ck(r.profit==val);}ck(r.mask>0&&r.mask<(1u<<w)&&r.profit==best);}
 for(unsigned it=0;it<210;++it){unsigned n=gen()%8,join=gen()%7,unit=gen()%6;vector<uint32_t>a(n);for(auto&x:a)x=gen()%15;array<uint32_t,3> t;for(auto&x:t)x=gen()%20;
    auto z=three_custom_rod_orders(a,t,join,unit);ck(bool(z)==(n>=3));if(!z)continue;
    unsigned lim=1u<<n;vector<U> sums(lim);for(unsigned s=1;s<lim;++s)sums[s]=sums[s&(s-1)]+a[countr_zero(s)];
    auto cost=[&](unsigned s,unsigned j){return U(join)*(popcount(s)-1)+U(unit)*(sums[s]>=t[j]?sums[s]-t[j]:t[j]-sums[s]);};U best=~U(0);
    for(unsigned i=1;i<lim;++i)for(unsigned j=(lim-1)^i;j;j=(j-1)&((lim-1)^i))for(unsigned k=(lim-1)^i^j;k;k=(k-1)&((lim-1)^i^j))best=min(best,cost(i,0)+cost(j,1)+cost(k,2));
    ck(z->cost==best&&z->assignment.size()==n);array<unsigned,3> mask{};for(unsigned i=0;i<n;++i){auto j=z->assignment[i];ck(j<=3);if(j)mask[j-1]|=1u<<i;}ck(mask[0]&&mask[1]&&mask[2]&&cost(mask[0],0)+cost(mask[1],1)+cost(mask[2],2)==best);}
 for(unsigned n=1;n<=60;++n)for(unsigned t=0;t<=120;++t){auto z=doubling_ticket_chance(n,t);vector<U> cnt;long double p=0;for(unsigned x=1;x<=n;++x){unsigned v=x,k=0;long double g=1;while(v<t){v*=2;++k;g/=2;}if(k>=cnt.size())cnt.resize(k+1);++cnt[k];p+=g;}
    ck(abs(p/n-z.probability)<1e-14L&&cnt==z.starts);}
 {auto z=doubling_ticket_chance(numeric_limits<U>::max(),numeric_limits<U>::max());U sum=0;for(auto n:z.starts)sum+=n;ck(sum==numeric_limits<U>::max()&&z.starts.back()==1);}
 for(unsigned it=0;it<1400;++it){vector<pair<S,S>>a(gen()%11);for(auto&[x,y]:a){x=int(gen()%9)-4;y=int(gen()%9)-4;}unsigned ans=0;for(unsigned s=1;s<(1u<<a.size());++s){bool ok=true;for(unsigned i=0;i<a.size();++i)if(s>>i&1)for(unsigned j=0;j<i;++j)if(s>>j&1)ok&=a[i].first*a[j].first+a[i].second*a[j].second!=0;ans+=ok;}
    ck(nonorthogonal_bag_selections(a)==ans);}
 {S m=numeric_limits<S>::max();ck(nonorthogonal_bag_selections(vector<pair<S,S>>{{m,m-1},{1-m,m}})==2);}
 for(unsigned it=0;it<1000;++it){unsigned n=gen()%9,d=1+gen()%4;vector<UpgradePlan>a(n);vector<unsigned>t(d);for(auto&x:t)x=gen()%5;
   for(auto& p:a){p.cost=gen()%15;p.gain.resize(d);for(auto&x:p.gain)x=gen()%4;}optional<U> best;for(unsigned mask=0;mask<(1u<<n);++mask){vector<unsigned> sum(d);U cost=0;for(unsigned i=0;i<n;++i)if(mask>>i&1){cost+=a[i].cost;for(unsigned j=0;j<d;++j)sum[j]+=a[i].gain[j];}bool ok=true;for(unsigned j=0;j<d;++j)ok&=sum[j]>=t[j];if(ok&&(!best||cost<*best))best=cost;}
   ck(capped_upgrade_staffing(t,a)==best);}
 for(unsigned it=0;it<450;++it){vector<U> denominations{1+gen()%3,4+gen()%3,7+gen()%4};GreedyCashMachine m(denominations);vector<U> c(3);
   for(unsigned step=0;step<45;++step){if(gen()%3==0){vector<U> add(3);for(auto&x:add)x=gen()%4;m.deposit(add);for(unsigned i=0;i<3;++i)c[i]+=add[i];}else{U goal=gen()%80,remain=goal;vector<U> req(3);for(unsigned i=3;i-->0;)while(req[i]<c[i]&&remain>=denominations[i]){++req[i];remain-=denominations[i];}
     auto z=m.withdraw(goal);ck(bool(z)==(remain==0));if(z){ck(*z==req);for(unsigned i=0;i<3;++i)c[i]-=req[i];}}ck(m.stock()==c);}}
 for(unsigned it=0;it<350;++it){vector<int32_t>a(gen()%10),b(1+gen()%10);for(auto p:{&a,&b})for(auto&x:*p)x=int(gen()%12)-6;ChangingTwoListPairSums s(a,b);
   for(unsigned j=0;j<55;++j){unsigned i=gen()%b.size();if(gen()%2){auto x=int(gen()%12)-6;b[i]=x;s.set(i,x);}else{auto x=int(gen()%7)-3;b[i]+=x;s.add(i,x);}int t=int(gen()%20)-10;U ans=0;for(auto x:a)for(auto y:b)ans+=x+y==t;ck(s.count(t)==ans);}}
 for(unsigned it=0;it<650;++it){unsigned n=gen()%15;vector<pair<int32_t,uint32_t>>rooms,q(10);for(unsigned j=0;j<n;++j)rooms.emplace_back(int(2*j)-13,gen()%15);shuffle(rooms.begin(),rooms.end(),gen);for(auto&[x,y]:q){x=int(gen()%31)-15;y=gen()%17;}
   auto z=nearest_eligible_room_ids(rooms,q);for(unsigned j=0;j<q.size();++j){auto [x,y]=q[j];optional<pair<int,int>> best;for(auto [id,size]:rooms)if(size>=y){auto cand=make_pair(abs(id-x),int(id));if(!best||cand<*best)best=cand;}ck(bool(z[j])==bool(best)&&(!best||*z[j]==best->second));}}
 for(unsigned it=0;it<1300;++it){vector<int32_t>a(gen()%11);for(auto&x:a)x=int(gen()%11)-5;unsigned k=gen()%7,ans=0;for(unsigned s=1;s<(1u<<a.size());++s){bool ok=true;for(unsigned i=0;i<a.size();++i)if(s>>i&1)for(unsigned j=0;j<i;++j)if(s>>j&1)ok&=unsigned(abs(a[i]-a[j]))!=k;ans+=ok;}ck(forbidden_gap_subset_count(a,k)==ans);}
 ck(forbidden_gap_subset_count(vector<int32_t>(63,-4),1)==(U(1)<<63)-1);
 for(unsigned n=0;n<=6;++n)for(unsigned t=0;t<=11;++t){unsigned lim=n+t;auto ans=numeric_limits<U>::max();
   auto go=[&](auto&&self,unsigned x,unsigned left,unsigned mask,U sum)->void{if(!left){ans=min(ans,sum);return;}if(x>lim||lim-x+1<left)return;self(self,x+1,left,mask,sum);if(t<=x||t-x==x||!((mask>>(t-x))&1u))self(self,x+1,left-1,mask|(1u<<x),sum+x);};go(go,1,n,0,0);
   auto v=minimum_forbidden_pair_sum(n,t);ck(v.sum==ans);set<U> p;U sum=0;for(auto [l,r]:v.ranges)for(auto i=l;i<=r;++i){ck(i>0&&p.insert(i).second);sum+=i;}ck(p.size()==n&&sum==ans);}
 for(unsigned it=0;it<1100;++it){vector<uint32_t>a(gen()%10);for(auto&x:a)x=gen()%140;unsigned best=0;auto dfs=[&](auto&& self,unsigned used,unsigned score)->void{best=max(best,score);for(unsigned i=0;i<a.size();++i)if(!(used>>i&1)&&a[i]>score)self(self,used|(1u<<i),score+a[i]);};dfs(dfs,0,0);ck(running_reward_thresholds(a)==best);}
 ck(running_reward_thresholds({63,64,65,127,128,129})==257);
 cout<<checks<<" independent and boundary checks passed\n";
}
