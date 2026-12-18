#include "../daily/dp/StockTradePlan.hpp"
#include "../daily/optimization/BottleneckAssignment.hpp"
#include "../daily/optimization/MaxCoverageByIntervals.hpp"
#include "../daily/optimization/MaximumDensitySegment.hpp"
#include "../daily/optimization/PreemptiveDeadlineSchedule.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main(){
    std::mt19937 rng(23198543);
    for(int z=0;z<1850;++z) {
        const std::size_t n=rng()%25,L=1+rng()%26;
        std::vector<I> a(n);
        for(auto& x:a)x=I(rng()%65)-32;
        std::optional<DensitySegment> best;
        for(std::size_t l=0;l<n;++l) {
            I x=0;
            for(std::size_t r=l+1;r<=n;++r) {
                x+=a[r-1];
                const I d=r-l;
                if(r-l>=L && (!best || x*best->denominator>best->numerator*d))
                    best=DensitySegment{x,d,l,r};
            }
        }
        const auto got=maximum_density_segment(a,L);
        assert(bool(got)==bool(best));
        if(got) assert(std::tie(got->numerator,got->denominator,got->left,got->right)==
                       std::tie(best->numerator,best->denominator,best->left,best->right));
    }
    for(int z=0;z<950;++z){
        const std::size_t n=rng()%15,m=rng()%11;
        const unsigned k=rng()%12;
        std::vector<U> weights(n);
        for(auto& w:weights)w=rng()%14;
        std::vector<std::pair<std::size_t,std::size_t>> a;
        for(std::size_t i=0;i<m;++i){
            const auto l=rng()%(n+1),r=rng()%(n+1);
            a.emplace_back(std::min(l,r),std::max(l,r));
        }
        const auto calc=[&](unsigned mask){
            U sum=0;
            for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<m;++j)
                if((mask&(1U<<j))&&a[j].first<=i&&i<a[j].second){sum+=weights[i];break;}
            return sum;
        };
        U want=0;
        for(unsigned mask=0;mask<(1U<<m);++mask)
            if(unsigned(std::popcount(mask))<=k)want=std::max(want,calc(mask));
        const auto r=max_coverage_by_intervals(weights,a,k);
        unsigned mask=0;
        for(auto i:r.indices){assert(i<m&&!(mask&(1U<<i)));mask|=1U<<i;}
        assert(r.indices.size()<=k&&r.weight==want&&calc(mask)==want);
    }
    for(int z=0;z<1300;++z){
        const int n=rng()%6,m=rng()%7;
        std::vector<BottleneckAssignmentEdge> a;
        for(int i=0;i<n;++i)for(int j=0;j<m;++j) for(unsigned t=0,e=rng()%3;t<e;++t)
            a.push_back({i,j,I(rng()%25)-12});
        std::optional<I> best;
        const auto rec=[&](auto&& self,int r,int mask,I mx)->void{
            if(r==n){if(!best||mx<*best)best=mx;return;}
            for(auto e:a)if(e.row==r&&!(mask&(1<<e.column)))
                self(self,r+1,mask|(1<<e.column),std::max(mx,e.cost));
        };
        rec(rec,0,0,std::numeric_limits<I>::min());
        const auto ans=bottleneck_assignment(n,m,a);
        assert(bool(ans)==bool(best));
        if(!ans)continue;
        if(!n){assert(!ans->maximum_cost);continue;}
        assert(ans->maximum_cost==best&&ans->edge.size()==std::size_t(n));
        std::set<int> cols;
        for(int i=0;i<n;++i){
            const auto e=a[ans->edge[i]];
            assert(e.row==i&&e.cost<=*best&&cols.insert(e.column).second);
        }
    }
    for(int z=0;z<370;++z){
        const auto n=rng()%5;
        std::vector<PreemptiveDeadlineJob> jobs;
        std::vector<I> rem,completion(n);
        for(std::size_t i=0;i<n;++i){
            jobs.push_back({I(rng()%6),I(rng()%3),I(rng()%10)});
            rem.push_back(jobs.back().duration);
            completion[i]=jobs[i].release;
        }
        std::optional<I> best;
        const auto rec=[&](auto&& self,I now)->void{
            bool work=false,unfinished=false;
            for(std::size_t i=0;i<n;++i)if(rem[i]){
                unfinished=true;
                if(jobs[i].release<=now){
                    work=true;
                    const auto old=completion[i];
                    if(!--rem[i])completion[i]=now+1;
                    self(self,now+1);
                    ++rem[i];completion[i]=old;
                }
            }
            if(!unfinished){
                I x=std::numeric_limits<I>::min();
                for(std::size_t i=0;i<n;++i)x=std::max(x,completion[i]-jobs[i].deadline);
                if(n&&(!best||x<*best))best=x;
            }else if(!work)self(self,now+1);
        };
        rec(rec,0);
        const auto got=preemptive_deadline_schedule(jobs);
        assert(got.max_lateness==best);
        I prev=0;
        std::vector<I> elapsed(n),finish(n);
        for(std::size_t i=0;i<n;++i)finish[i]=jobs[i].release;
        for(auto p:got.pieces){
            assert(p.job<n&&p.start>=prev&&p.start>=jobs[p.job].release&&p.end>p.start);
            prev=p.end;elapsed[p.job]+=p.end-p.start;finish[p.job]=p.end;
        }
        assert(elapsed==rem&&finish==got.completion);
    }
    for(int z=0;z<1350;++z){
        const std::size_t n=rng()%11,k=rng()%10,c=rng()%8;
        const I fee=rng()%12;
        std::vector<I> a(n);
        for(auto& x:a)x=rng()%21;
        const auto rec=[&](auto&& self,std::size_t start,std::size_t remaining)->I{
            I best=0;
            if(!remaining)return best;
            for(auto i=start;i<n;++i)for(auto j=i+1;j<n;++j)
                best=std::max(best,a[j]-a[i]-fee+self(self,j+c+1,remaining-1));
            return best;
        };
        const auto want=rec(rec,0,k);
        const auto got=stock_trade_plan(a,k,fee,c);
        assert(got.profit==want&&got.trades.size()<=k);
        I sum=0;
        std::size_t next=0;
        for(auto [i,j]:got.trades){
            assert(next<=i&&i<j&&j<n);sum+=a[j]-a[i]-fee;next=j+c+1;
        }
        assert(sum==want);
    }
    constexpr auto mx=std::numeric_limits<I>::max();
    const std::vector<I> big{0,mx,0,mx};
    assert(stock_trade_plan(big,2,mx).profit==0);
    assert(stock_trade_plan(big,2,0,std::numeric_limits<std::size_t>::max()).profit==mx);
    bool hit=false;
    try{(void)stock_trade_plan(big,2,0);}catch(const std::overflow_error&){hit=true;}
    assert(hit);
    const std::vector<I> ties(100000, -1'000'000);
    const auto avg=maximum_density_segment(ties,13);
    assert(avg && avg->left==0 && avg->right==13);
    const PreemptiveDeadlineJob late[]{{mx-1,1,0},{0,0,mx}};
    assert(preemptive_deadline_schedule(late).max_lateness==mx);
    const U full[]{std::numeric_limits<U>::max(),0,0};
    const std::pair<std::size_t,std::size_t> iv[]{{0,2},{1,3}};
    assert(max_coverage_by_intervals(full,iv,2).weight==std::numeric_limits<U>::max());
}
