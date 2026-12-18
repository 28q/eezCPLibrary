#include "../daily/dp/CircularCapacityPartition.hpp"
#include "../daily/dp/MinDistinctWeightPartition.hpp"
#include "../daily/optimization/IntervalPointQuotaCover.hpp"
#include "../daily/optimization/MaximumSubarrayModulo.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 rng(5903969);
    for(int z=0;z<1450;++z){
        const unsigned n=rng()%13,k=rng()%14,L=1+rng()%9,R=L+rng()%10;
        std::vector<std::size_t> a(n);
        std::vector<I>w(6);
        for(auto& x:a)x=rng()%w.size();
        for(auto& x:w)x=I(rng()%21)-10;
        std::optional<I> best;
        if(!k&&!n)best=0;
        if(n&&k)for(unsigned mask=0;mask<(1U<<(n-1));++mask){
            if(unsigned(std::popcount(mask))!=k-1)continue;
            unsigned used=0,l=0;I sum=0;
            bool ok=true;
            for(unsigned i=0;i<n;++i){
                if(!(used&(1U<<a[i])))sum+=w[a[i]];
                used|=1U<<a[i];
                if(i+1==n || (mask&(1U<<i))){
                    if(i-l+1<L||i-l+1>R){ok=false;break;}
                    l=i+1;used=0;
                }
            }
            if(ok&&(!best||sum<*best))best=sum;
        }
        const auto ans=min_distinct_weight_partition(a,w,k,L,R);
        assert(bool(ans)==bool(best));
        if(!ans)continue;
        assert(ans->cost==best&&ans->cuts.size()==k+1&&ans->cuts.front()==0&&ans->cuts.back()==n);
        I score=0;
        for(unsigned i=0;i<k;++i){
            const auto l=ans->cuts[i],r=ans->cuts[i+1];
            assert(l<r&&L<=r-l&&r-l<=R);
            unsigned used=0;
            for(auto j=l;j<r;++j){if(!(used&(1U<<a[j])))score+=w[a[j]];used|=1U<<a[j];}
        }
        assert(score==best);
    }
    for(int z=0;z<1550;++z){
        const I lo=-5,hi=5;
        std::vector<IntervalPointQuota> q;
        for(unsigned i=0,m=rng()%10;i<m;++i){
            const auto a=lo+I(rng()%11),b=lo+I(rng()%11);
            q.push_back({std::min(a,b),std::max(a,b),rng()%11});
        }
        std::optional<U> want;
        for(unsigned m=0;m<(1U<<(hi-lo));++m){
            bool ok=true;
            for(auto x:q){
                U sum=0;
                for(auto i=x.left;i<x.right;++i)sum+=(m>>(i-lo))&1;
                if(sum<x.minimum){ok=false;break;}
            }
            const U c=std::popcount(m);
            if(ok&&(!want||c<*want))want=c;
        }
        const auto got=interval_point_quota_cover(q);
        assert(bool(got)==bool(want));
        if(!got)continue;
        assert(got->count==*want);
        I prev=lo;
        U total=0;
        for(auto [a,b]:got->ranges){assert(prev<=a&&a<b&&b<=hi);prev=b;total+=U(b-a);}
        assert(total==*want);
        for(auto x:q){
            U present=0;
            for(auto [a,b]:got->ranges)if(std::min(x.right,b)>std::max(x.left,a))
                present+=U(std::min(x.right,b)-std::max(x.left,a));
            assert(present>=x.minimum);
        }
    }
    for(int z=0;z<1300;++z){
        const unsigned n=rng()%17;
        const U cap=rng()%29;
        std::vector<U> a(n);
        for(auto& x:a)x=rng()%19;
        CircularCapacityPartition idx(a,cap);
        std::optional<std::pair<std::size_t,std::size_t>> best;
        for(unsigned s=0;s<n;++s){
            const auto inf=n+1;
            std::vector<unsigned> dp(n+1,inf);
            dp[0]=0;
            for(unsigned i=0;i<n;++i)if(dp[i]!=inf){
                U sum=0;
                for(unsigned j=i;j<n;++j){
                    sum+=a[(s+j)%n];
                    if(sum>cap)break;
                    dp[j+1]=std::min(dp[j+1],dp[i]+1);
                }
            }
            const auto count=idx.minimum_parts(s);
            const auto lengths=idx.lengths(s);
            assert(bool(count)==(dp.back()!=inf)&&bool(lengths)==bool(count));
            if(!count)continue;
            assert(*count==dp.back()&&lengths->size()==*count);
            auto x=std::pair<std::size_t,std::size_t>{*count,s};
            if(!best||x<*best)best=x;
            unsigned p=0;
            for(auto len:*lengths){
                U sum=0;
                assert(len&&len<=n-p);
                for(auto j=0U;j<len;++j)sum+=a[(s+p++)%n];
                assert(sum<=cap);
            }
            assert(p==n);
        }
        assert(idx.best_start()==best);
    }
    for(int z=0;z<2500;++z){
        const unsigned n=rng()%48;
        const I modulus=I(rng()%150)+1;
        std::vector<I> a(n);
        for(auto& x:a)x=I(rng()%400)-200;
        std::optional<std::tuple<I,unsigned,unsigned>> want;
        for(unsigned l=0;l<n;++l){
            I sum=0;
            for(unsigned r=l+1;r<=n;++r){
                sum+=a[r-1];I v=sum%modulus;if(v<0)v+=modulus;
                const auto candidate=std::tuple{-v,l,r};
                if(!want||candidate<*want)want=candidate;
            }
        }
        const auto got=maximum_subarray_modulo(a,modulus);
        assert(bool(got)==bool(want));
        if(got)assert((std::tuple{-I(got->residue),got->left,got->right}==*want));
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    constexpr U max=std::numeric_limits<U>::max();
    const IntervalPointQuota full[]{{lo,hi,max}};
    const auto f=interval_point_quota_cover(full);
    assert(f&&f->count==max&&f->ranges.size()==1);
    assert((f->ranges.front()==std::pair{lo,hi}));
    const IntervalPointQuota near[]{{lo,lo+1,1},{lo,hi,2},{hi-1,hi,1}};
    const auto g=interval_point_quota_cover(near);
    assert(g&&g->count==2&&g->ranges.size()==2&&g->ranges.front().first==lo&&g->ranges.back().second==hi);
    const U huge[]{max,max,0,1};
    CircularCapacityPartition c(huge,max);
    assert(c.minimum_parts(0)==3 && c.minimum_parts(3)==3);
    const I extreme[]{lo,hi,lo,hi};
    const auto mod=maximum_subarray_modulo(extreme,max);
    assert(mod && mod->residue==max-1 && mod->left==0 && mod->right==2);
    const std::vector<U> all(200000,1);
    CircularCapacityPartition many(all,97);
    assert(many.minimum_parts(170002)==2062);
}
