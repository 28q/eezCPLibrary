#include "daily/algorithm/BoostedWorkerMatches.hpp"
#include "daily/algorithm/RepresentativeValueRange.hpp"
#include "daily/algorithm/FundedProjectSelection.hpp"
#include "daily/algorithm/TwoLocationQuotaAssignment.hpp"
#include "daily/algorithm/SplittingWorkerBlocks.hpp"
#include "daily/algorithm/SignedProductSelection.hpp"
#include "daily/algorithm/DistinctUnitPortions.hpp"
#include "daily/algorithm/MajoritySafeEvacuation.hpp"
#include "daily/algorithm/PortionedPackageKits.hpp"
#include "daily/algorithm/LargestStickPolygon.hpp"
#include "daily/algorithm/CoordinateMaximumSelection.hpp"
#include "daily/algorithm/OrderedDualDiscounts.hpp"
#include "daily/algorithm/WidelySpacedSelection.hpp"
#include "daily/algorithm/LossyLiquidLeveling.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using U=std::uint32_t;using L=std::uint64_t;using V=std::vector<U>;using I=std::int32_t;
int main(){
    std::mt19937 g(31427);int checks=0;
    auto check=[&](bool c){assert(c);++checks;};
    for(int rep=0;rep<550;++rep){
        unsigned n=1+g()%7,m=1+g()%6,k=g()%(n+1);
        V a(n),w(m);for(auto&v:a)v=g()%10;for(auto&v:w)v=g()%10;
        unsigned p=g()%4,boost=g()%6;
        auto assign=[&](auto& rec,unsigned i,unsigned mask,unsigned left)->unsigned{
            if(i==m)return 0;
            unsigned best=rec(rec,i+1,mask,left);
            for(unsigned j=0;j<n;++j)if(!(mask>>j&1)){
                unsigned extra=w[i]<a[j];
                if(extra<=left && a[j]<=w[i]+(extra?boost:0))best=std::max(best,1+rec(rec,i+1,mask|(1u<<j),left-extra));
            }
            return best;
        };
        check(max_boosted_jobs(a,w,p,boost)==assign(assign,0,0,p));
        std::vector<std::vector<I>> bags(1+g()%4);
        for(auto& b:bags){b.resize(1+g()%4);for(auto&v:b)v=I(g()%11)-5;}
        auto best_range=std::pair<int,int>{999,999};
        auto choose=[&](auto& rec,unsigned i,int low,int high)->void{
            if(i==bags.size()){best_range=std::min(best_range,std::pair{high-low,low});return;}
            for(auto v:bags[i])rec(rec,i+1,std::min(low,int(v)),std::max(high,int(v)));
        };choose(choose,0,99,-99);auto range=representative_range(bags);check(bool(range));
        check(best_range==std::pair{int(range->high-range->low),int(range->low)});
        for(unsigned i=0;i<bags.size();++i)check(range->low<=bags[i][range->index[i]] && bags[i][range->index[i]]<=range->high);
        std::vector<std::pair<L,L>> projects(n);for(auto& [gate,gain]:projects){gate=g()%10;gain=g()%7;}
        L init=g()%6;auto recproj=[&](auto&rec,unsigned mask,L c)->L{
            L best=c;if(unsigned(std::popcount(mask))==k)return c;
            for(unsigned j=0;j<n;++j)if(!(mask>>j&1)&&projects[j].first<=c)best=std::max(best,rec(rec,mask|(1u<<j),c+projects[j].second));
            return best;
        };
        auto proj=select_funded_projects(projects,init,k);check(proj.capital==recproj(recproj,0,init));L cp=init;std::set<std::size_t> seen;
        for(auto j:proj.order){check(seen.insert(j).second && projects[j].first<=cp);cp+=projects[j].second;}
        check(cp==proj.capital && proj.order.size()<=k);
        std::vector<std::pair<U,U>> costs(n);for(auto&[x,y]:costs){x=g()%21;y=g()%21;}
        auto site=first_site_assignment(costs,k);unsigned best=~0u;unsigned smask=0;for(auto i:site)smask|=1u<<i;
        auto score=[&](unsigned mask){unsigned s=0;for(unsigned j=0;j<n;++j)s+=(mask>>j&1)?costs[j].first:costs[j].second;return s;};
        for(unsigned mask=0;mask<(1u<<n);++mask)if(unsigned(std::popcount(mask))==k)best=std::min(best,score(mask));
        check(score(smask)==best && unsigned(std::popcount(smask))==k);
        unsigned split=g()%8;std::vector<unsigned> dp(1u<<n);for(unsigned mask=1;mask<dp.size();++mask){
            if(std::has_single_bit(mask)){dp[mask]=a[std::countr_zero(mask)];continue;}
            dp[mask]=~0u;for(unsigned t=(mask-1)&mask;t;t=(t-1)&mask)dp[mask]=std::min(dp[mask],split+std::max(dp[t],dp[mask^t]));
        }
        check(split_worker_finish(a,split)==dp.back());
        std::vector<I> signed_a(n);for(auto& v:signed_a)v=I(g()%13)-6;
        auto product=[&](unsigned mask){std::int64_t s=1;for(unsigned i=0;i<n;++i)if(mask>>i&1)s*=signed_a[i];return s;};
        auto ids=max_product_indices(signed_a,k);unsigned mask=0;for(auto i:ids)mask|=1u<<i;
        auto value=std::numeric_limits<std::int64_t>::min();for(unsigned t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==k)value=std::max(value,product(t));
        check(unsigned(std::popcount(mask))==k && value==product(mask));
        V positive=a;for(auto&v:positive)++v;
        std::optional<L> polygon;
        for(unsigned t=0;t<(1u<<n);++t)if(std::popcount(t)>=3){unsigned largest=0,sum=0;for(unsigned i=0;i<n;++i)if(t>>i&1){largest=std::max(largest,positive[i]);sum+=positive[i];}if(2*largest<sum && (!polygon||*polygon<sum))polygon=sum;}
        check(polygon==max_polygon_perimeter(positive));
        unsigned d=g()%5;std::vector<I> target(d);for(auto&v:target)v=I(g()%4);
        std::vector<std::vector<I>> vectors(n,std::vector<I>(d));for(auto& v:vectors)for(auto&x:v)x=I(g()%4);
        auto join=[&](unsigned t){std::vector<I> z(d,-1);for(unsigned i=0;i<n;++i)if(t>>i&1)for(unsigned j=0;j<d;++j)z[j]=std::max(z[j],vectors[i][j]);return z;};
        bool joinable=false;for(unsigned t=1;t<(1u<<n);++t)joinable|=(join(t)==target);
        auto joined=coordinate_maximum_selection(vectors,target);check(bool(joined)==joinable);
        if(joined){unsigned t=0;for(auto i:*joined)t|=1u<<i;check(t && join(t)==target);}
        unsigned cap1=g()%4,cap2=g()%4,off=g()%7;
        auto price=[&](auto&rec,unsigned j,unsigned half,unsigned disc)->unsigned{
            if(j==n)return 0;
            unsigned x=a[j];unsigned best=x+rec(rec,j+1,half,disc);
            auto try_op=[&](auto& ops,unsigned v,bool h,bool s)->void{
                if(h||s)best=std::min(best,v+rec(rec,j+1,half-h,disc-s));
                if(half && !h)ops(ops,(v+1)/2,true,s);
                if(disc && !s && v>=off)ops(ops,v-off,h,true);
            };try_op(try_op,x,false,false);return best;
        };
        check(two_discount_minimum(a,off,cap1,cap2)==price(price,0,cap1,cap2));
        if(n>=2){unsigned cnt=2+g()%(n-1),gap=0;
            auto spacing=[&](unsigned mask){int dmin=999;for(unsigned i=0;i<n;++i)for(unsigned j=0;j<i;++j)if((mask>>i&1)&&(mask>>j&1))dmin=std::min(dmin,std::abs(signed_a[i]-signed_a[j]));return unsigned(dmin);};
            for(unsigned t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==cnt)gap=std::max(gap,spacing(t));
            auto [actual,selected]=widely_spaced_selection(signed_a,cnt);unsigned t=0;for(auto j:selected)t|=1u<<j;
            check(actual==gap && unsigned(std::popcount(t))==cnt && spacing(t)==gap);
        }
        auto retained=g()%101;auto [num,den]=max_equal_liquid(a,retained);L def=0,sur=0;
        for(auto v:a){if(v*den>=num)sur+=v*den-num;else def+=num-v*den;}
        check(den>0 && std::gcd(num,den)==1 && def*100==sur*retained);
        if(!retained)check(num==*std::min_element(a.begin(),a.end()) && den==1);
    }
    for(U unit=1;unit<=6;++unit)for(U total=0;total<=120;++total){
        // Independent 0/1 exact knapsack over every distinct allowed portion.
        std::vector<int> dp(total+1,-10000);dp[0]=0;
        for(U x=unit;x<=total;x+=unit)for(int s=int(total);s>=int(x);--s)dp[s]=std::max(dp[s],1+dp[s-x]);
        auto plan=distinct_unit_portions(total,unit);check(bool(plan)==(dp[total]>=0));
        if(plan){auto [count,last]=*plan;L sum=last;for(U j=1;j<count;++j)sum+=unit*j;check(count==U(dp[total]) && sum==total && (count==0||last>(count-1)*unit));}
    }
    for(unsigned i=0;i<6;++i)for(unsigned j=0;j<6;++j)for(unsigned k=0;k<6;++k){
        V v{i,j,k};auto ok=[](const V& x){return 2*(*std::max_element(x.begin(),x.end()))<=std::accumulate(x.begin(),x.end(),0u);};
        std::set<V> seen;auto search=[&](auto&rec,V state)->bool{
            if(state==V(3,0))return true;
            if(!seen.insert(state).second)return false;
            for(unsigned s=0;s<3;++s)if(state[s]){--state[s];
                if(ok(state)&&rec(rec,state))return true;
                for(unsigned t=s;t<3;++t)if(state[t]){--state[t];if(ok(state)&&rec(rec,state))return true;++state[t];}
                ++state[s];
            }
            return false;
        };
        auto plan=majority_safe_evacuation(v);check(bool(plan)==search(search,v));if(plan){for(auto [a,b]:*plan){check(v[a]-->0);if(b)check(v[*b]-->0);check(ok(v));}check(v==V(3,0));}
    }
    for(unsigned rep=0;rep<550;++rep){
        unsigned n=1+g()%3,m=1+g()%3;V r(n);std::vector<V> packs(n,V(m));for(unsigned i=0;i<n;++i){r[i]=1+g()%8;for(auto& v:packs[i])v=1+g()%60;}
        // Enumerate serving counts directly, then all compatible tuples, then disjoint pack covers.
        std::set<unsigned> candidates;
        for(U s=1;s<=70;++s){auto take=[&](auto&rec,unsigned i,unsigned mask)->void{if(i==n){candidates.insert(mask);return;}for(unsigned j=0;j<m;++j)if(9*s*r[i]<=10*packs[i][j] && 10*packs[i][j]<=11*s*r[i])rec(rec,i+1,mask|(1u<<(i*m+j)));};take(take,0,0);}
        std::vector<unsigned> dp(1u<<(n*m));for(auto t:candidates)for(int s=int(dp.size())-1;s>=0;--s)if(!(unsigned(s)&t))dp[unsigned(s)|t]=std::max(dp[unsigned(s)|t],dp[s]+1);
        check(portion_kits(r,packs)==*std::max_element(dp.begin(),dp.end()));
    }
    auto full=std::numeric_limits<L>::max();auto z=distinct_unit_portions(full,1);check(z && z->first==6074000999ULL);
    std::vector<I> ext{std::numeric_limits<I>::min(),std::numeric_limits<I>::max()};check(widely_spaced_selection(ext,2).first==std::numeric_limits<U>::max());
    std::vector<I> neg{std::numeric_limits<I>::min(),-1,0};auto xp=max_product_indices(neg,2);check(xp.size()==2 && std::int64_t(neg[xp[0]])*neg[xp[1]]==2147483648LL);
    V extreme{0,std::numeric_limits<U>::max()};auto [num,den]=max_equal_liquid(extreme,100);check(num==std::numeric_limits<U>::max() && den==2);
    std::cout<<checks<<" independent checks passed\n";
}
