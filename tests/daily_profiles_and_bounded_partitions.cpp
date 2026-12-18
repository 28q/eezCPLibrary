#include "../daily/dp/GridIndependentSets.hpp"
#include "../daily/dp/MinSumOfSegmentMaxima.hpp"
#include "../daily/optimization/IdenticalMachineMakespan.hpp"
#include "../daily/optimization/ParallelUnitJobSchedule.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 rng(72345667);
    for (int z=0;z<1800;++z) {
        const unsigned n=rng()%13,k=rng()%14,L=1+rng()%14,R=L+rng()%14;
        std::vector<I> a(n);
        for (auto& x:a)x=I(rng()%25)-12;
        std::optional<I> want;
        if (!n&&!k) want=0;
        if (n&&k) for (unsigned mask=0;mask<(1U<<(n-1));++mask) {
            if (unsigned(std::popcount(mask))!=k-1) continue;
            I sum=0,max=std::numeric_limits<I>::min();
            bool valid=true;
            unsigned start=0;
            for(unsigned i=0;i<n;++i) {
                max=std::max(max,a[i]);
                if (i+1==n || (mask&(1U<<i))) {
                    const auto len=i-start+1;
                    if (len<L || R<len) {valid=false;break;}
                    sum+=max;
                    max=std::numeric_limits<I>::min();
                    start=i+1;
                }
            }
            if(valid&&(!want||sum<*want))want=sum;
        }
        const auto got=min_sum_of_segment_maxima(a,k,L,R);
        assert(bool(got)==bool(want));
        if (!got)continue;
        assert(got->cost==want && got->cuts.size()==k+1 && got->cuts.front()==0 && got->cuts.back()==n);
        I cost=0;
        for(unsigned i=0;i<k;++i) {
            const auto x=got->cuts[i],y=got->cuts[i+1];
            assert(x<y && L<=y-x && y-x<=R);
            cost+=*std::max_element(a.begin()+x,a.begin()+y);
        }
        assert(cost==*want);
    }
    for(int z=0;z<1200;++z){
        const unsigned n=rng()%11,m=rng()%6;
        std::vector<U> dur(n);
        for(auto& v:dur)v=rng()%20;
        std::vector<U> load(m);
        std::optional<U> want;
        const auto rec=[&](auto&& self,unsigned i,U upper)->void{
            if(want&&upper>=*want)return;
            if(i==n){want=upper;return;}
            std::set<U> seen;
            for(unsigned j=0;j<m;++j){
                if(!seen.insert(load[j]).second)continue;
                load[j]+=dur[i];
                self(self,i+1,std::max(upper,load[j]));
                load[j]-=dur[i];
            }
        };
        rec(rec,0,0);
        const auto a=identical_machine_makespan(dur,m);
        assert(bool(a)==bool(want));
        if(!a)continue;
        assert(a->makespan==want&&a->jobs.size()<=m);
        std::vector<bool> seen(n);
        U big=0;
        for(auto& q:a->jobs){
            U sum=0;
            for(auto j:q){assert(j<n&&!seen[j]);seen[j]=true;sum+=dur[j];}
            big=std::max(big,sum);
        }
        assert(big==want);
        for(bool s:seen)assert(s);
    }
    for(int z=0;z<1100;++z){
        const unsigned h=rng()%5,w=rng()%5;
        std::vector<std::vector<bool>> a(h,std::vector<bool>(w));
        for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)a[i][j]=rng()%4!=0;
        U want=0;
        for(unsigned b=0;b<(1U<<(h*w));++b){
            bool valid=true;
            for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)if(b&(1U<<(i*w+j))){
                if(!a[i][j] || (j+1<w && (b&(1U<<(i*w+j+1)))) ||
                   (i+1<h && (b&(1U<<((i+1)*w+j)))))valid=false;
            }
            want+=valid;
        }
        assert(grid_independent_sets(a,U(1))==want);
    }
    for(int z=0;z<1450;++z) {
        const unsigned n=rng()%9,m=rng()%4;
        std::vector<ParallelUnitJob> a;
        for(unsigned i=0;i<n;++i){
            const auto x=I(rng()%8)-4,y=I(rng()%8)-4;
            a.push_back({std::min(x,y),std::max(x,y)});
        }
        std::vector<unsigned> occur(8);
        unsigned best=0;
        const auto rec=[&](auto&& self,unsigned i,unsigned done)->void{
            if(done+n-i<=best)return;
            if(i==n){best=std::max(best,done);return;}
            self(self,i+1,done);
            for(I d=a[i].release;d<a[i].deadline;++d)if(occur[d+4]<m){
                ++occur[d+4];self(self,i+1,done+1);--occur[d+4];
            }
        };
        rec(rec,0,0);
        const auto plan=parallel_unit_job_schedule(a,m);
        assert(plan.size()==best);
        std::set<std::pair<I,std::size_t>> used;
        std::set<std::size_t> ids;
        for(auto s:plan){
            assert(s.id<n && s.machine<m && ids.insert(s.id).second && used.emplace(s.start,s.machine).second);
            assert(a[s.id].release<=s.start && s.start<a[s.id].deadline);
        }
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const ParallelUnitJob edges[]{{lo,lo+1},{lo,lo+1},{hi-1,hi},{hi,hi}};
    const auto plan=parallel_unit_job_schedule(edges,2);
    assert(plan.size()==3&&plan.front().start==lo&&plan.back().start==hi-1);
    const U wide[]{std::numeric_limits<U>::max(),std::numeric_limits<U>::max()};
    assert(identical_machine_makespan(wide,2)->makespan==wide[0]);
    const std::vector<I> flat(100000,-1'000'000'000);
    const auto large=min_sum_of_segment_maxima(flat,5,15000,25000);
    assert(large && large->cost==-5'000'000'000LL);
}
