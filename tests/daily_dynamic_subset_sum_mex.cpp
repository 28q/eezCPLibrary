#include "../daily/data-structure/DynamicSubsetSumMex.hpp"
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>

using eez::daily::DynamicSubsetSumMex;
using U=std::uint64_t;
std::mt19937_64 rng(282937);
int pick(int n) { return static_cast<int>(rng()%n); }

void small() {
    for(int t=0;t<340;++t) {
        DynamicSubsetSumMex ds;
        std::array<int,22> count{};
        for(int q=0;q<800;++q) {
            int key=1+pick(21),n=pick(5);
            if (q%4==0) {
                ds.set_count(key,n); count[key]=n;
            } else if (q%4==1) {
                const bool ok=count[key]>=n;
                assert(ds.erase(key,n)==ok);
                if(ok) count[key]-=n;
            } else if (q%4==2) {
                n=std::min(n,20-count[key]);
                ds.insert(key,n); count[key]+=n;
            } else {
                const U original=1+pick(34);
                U seed=original,need=1,total=0,distinct=0;
                for(int k=1;k<=21;++k) if(count[k]) {
                    ++distinct;
                    if(U(k)>total) need=std::max(need,U(k)-total);
                    total+=k*count[k];
                }
                assert(ds.minimum_seed()==need && ds.distinct()==distinct);
                std::bitset<8192> sums;
                assert(total+seed<sums.size());
                for(U x=0;x<seed;++x) sums.set(x);
                for(int k=1;k<=21;++k) {
                    assert(ds.count(k)==U(count[k]));
                    for(int j=0;j<count[k];++j) sums|=sums<<k;
                }
                U answer=1;
                while(sums[answer]) ++answer;
                assert(ds.mex(seed)==answer);
                std::optional<U> block;
                for(int k=1;k<=21;++k) if (count[k]) {
                    if(U(k)>seed) { block=k; break; }
                    seed+=k*count[k];
                }
                // The independent subset DP checks the exact mex; the
                // direct sorted walk checks the optional blocking key.
                assert(seed==answer && ds.frontier(original).blocking_key==block);
            }
        }
    }
}
void all_small() {
    DynamicSubsetSumMex ds;
    for(unsigned mask=0;mask<(1u<<12);++mask) {
        std::bitset<128> dp(1);
        for(int b=0;b<12;++b) {
            int k=1+b/2;
            if (b%2==0) ds.set_count(k,0);
            if ((mask>>b)&1) { ds.insert(k); dp|=dp<<k; }
        }
        U i=1;
        while(dp[i]) ++i;
        assert(ds.mex()==i);
    }
}
void wide() {
    constexpr auto m=std::numeric_limits<U>::max();
    DynamicSubsetSumMex ds;
    for(int i=0;i<63;++i) ds.insert(U{1}<<i);
    assert(ds.mex()==U{1}<<63 && ds.minimum_seed()==1);
    ds.insert(U{1}<<63);
    assert(!ds.mex());
    assert(ds.erase(1) && ds.mex()==1 && ds.frontier().blocking_key==2 && ds.minimum_seed()==2);
    assert(!ds.mex(2));
    assert(ds.erase(U{1}<<63));
    assert(ds.mex(2)==U{1}<<63);
    DynamicSubsetSumMex large;
    large.set_count(1,m-1);
    assert(large.mex()==m && !large.frontier().blocking_key);
    large.insert(m,m);
    assert(!large.mex() && large.minimum_seed()==1);
    large.set_count(1,0);
    assert(large.mex()==1 && large.frontier().blocking_key==m && !large.mex(m));
    large.set_count(1,m);
    try { large.insert(1); assert(false); } catch (const std::overflow_error&) {}
    assert(large.count(1)==m);
    assert(large.erase(1,m) && !large.erase(1));
    try { large.insert(0); assert(false); } catch (const std::invalid_argument&) {}
    try { (void)large.mex(0); assert(false); } catch (const std::invalid_argument&) {}
    DynamicSubsetSumMex stress;
    for(U i=1;i<=200000;++i) stress.insert(i);
    assert(stress.mex()==U{200000}*200001/2+1);
    for(U i=2;i<=200000;i+=2) assert(stress.erase(i));
    assert(stress.mex()==2 && stress.distinct()==100000);
}
int main(){ small(); all_small(); wide(); }
