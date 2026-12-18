#include "../daily/optimization/DeadlineScheduling.hpp"
#include "../daily/optimization/HuffmanTree.hpp"
#include "../daily/optimization/KSmallestSubsetSums.hpp"
#include "../daily/optimization/WeightedIntervalScheduling.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(67942);
    auto rand = [&](int n) { return int(rng()%n); };
    for (int rep=0;rep<1700;++rep) {
        const int n=rand(13);
        std::vector<WeightedInterval> a(n);
        for (auto& x:a) { x.start=rand(37)-10; x.end=x.start+1+rand(11); x.value=rand(35)-10; }
        const auto got=weighted_interval_scheduling(a);
        long long best=0;
        for (unsigned m=0;m<(1u<<n);++m) {
            bool ok=true;
            long long val=0;
            for (int i=0;i<n;++i) if (m>>i&1) {
                val+=a[i].value;
                for (int j=0;j<i;++j) if (m>>j&1)
                    ok &= a[i].start>=a[j].end || a[j].start>=a[i].end;
            }
            if (ok) best=std::max(best,val);
        }
        long long sum=0, end=std::numeric_limits<long long>::min();
        for (auto i:got.indices) {
            assert(end<=a[i].start);
            end=a[i].end;
            sum+=a[i].value;
        }
        assert(got.value==best && got.value==sum);
    }
    for (int rep=0;rep<1600;++rep) {
        const int n=rand(13);
        std::vector<DeadlineJob> a(n);
        for (auto& x:a) x={rand(12),rand(46)};
        const auto res=deadline_scheduling(a);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int i,int j){return a[i].deadline<a[j].deadline;});
        int best=0;
        for (unsigned m=0;m<(1u<<n);++m) {
            if (std::popcount(m)<=best) continue;
            long long t=0;
            bool ok=true;
            for(int i:order) if (m>>i&1) {t+=a[i].duration;ok&=t<=a[i].deadline;}
            if(ok) best=std::popcount(m);
        }
        long long finish=0;
        for (auto i:res.indices) { finish+=a[i].duration; assert(finish<=a[i].deadline); }
        assert(res.finish==finish && res.indices.size()==static_cast<std::size_t>(best));
    }
    constexpr auto max=std::numeric_limits<long long>::max();
    bool wrong_value=false;
    try { (void)weighted_interval_scheduling({{0,1,max},{1,2,1}}); }
    catch (const std::overflow_error&) { wrong_value=true; }
    assert(wrong_value);
    auto deadline=deadline_scheduling({{max,max},{max,max},{1,max},{0,max}});
    assert(deadline.indices.size()==2 && deadline.finish==1);
    constexpr auto lo=std::numeric_limits<std::int64_t>::min(), hi=std::numeric_limits<std::int64_t>::max();
    assert((k_smallest_subset_sums({lo,hi},10)==std::vector<std::int64_t>{lo,-1,0,hi}));
    assert((k_smallest_subset_sums({lo,hi,0},8)==std::vector<std::int64_t>{lo,lo,-1,-1,0,0,hi,hi}));
    bool overflow_sums=false;
    try { (void)k_smallest_subset_sums({lo,-1},2); }
    catch (const std::overflow_error&) { overflow_sums=true; }
    assert(overflow_sums);
    for (int rep=0;rep<2000;++rep) {
        const int n=rand(14);
        const auto k=static_cast<std::size_t>(rand((1<<n)+3));
        std::vector<std::int64_t> a(n);
        for (auto& x:a) x=rand(29)-14;
        std::vector<std::int64_t> expected(1<<n);
        for (unsigned m=1;m<(1u<<n);++m) expected[m]=expected[m&(m-1)]+a[std::countr_zero(m)];
        std::sort(expected.begin(),expected.end());
        expected.resize(std::min(k,expected.size()));
        assert(k_smallest_subset_sums(a,k)==expected);
    }
    auto zeros=k_smallest_subset_sums(std::vector<std::int64_t>(180'000),180'000);
    assert(zeros.size()==180'000 && std::all_of(zeros.begin(),zeros.end(),[](auto x){return x==0;}));
    for (int rep=0;rep<800;++rep) {
        int n=rand(9);
        std::vector<std::uint64_t> weights(n);
        for (auto& x:weights) x=rand(31);
        const auto res=huffman_tree(weights);
        std::vector<std::uint64_t> dp(1<<n), sw(1<<n);
        for(unsigned m=1;m<(1u<<n);++m) {
            sw[m]=sw[m&(m-1)]+weights[std::countr_zero(m)];
            if(std::has_single_bit(m)) continue;
            auto best=std::numeric_limits<std::uint64_t>::max();
            for (auto s=(m-1)&m;s;s=(s-1)&m) best=std::min(best,dp[s]+dp[m^s]);
            dp[m]=best+sw[m];
        }
        assert(res.cost==dp.back());
        assert(res.length.size()==weights.size());
        if(n==0) { assert(res.root==HuffmanTree::none && res.nodes.empty()); continue; }
        assert(res.root==res.nodes.size()-1 && res.nodes.size()==static_cast<std::size_t>(2*n-1));
        std::vector<int> depth(res.nodes.size(),-1), q{static_cast<int>(res.root)};
        depth[q[0]]=0;
        for(std::size_t i=0;i<q.size();++i) {
            auto at=q[i];
            const auto p=res.nodes[at];
            if(at<n) { assert(p.left==HuffmanTree::none && p.right==HuffmanTree::none); continue; }
            assert(p.left<static_cast<std::size_t>(at) && p.right<static_cast<std::size_t>(at));
            assert(depth[p.left]==-1 && depth[p.right]==-1);
            depth[p.left]=depth[p.right]=depth[at]+1;
            q.push_back(static_cast<int>(p.left));
            q.push_back(static_cast<int>(p.right));
        }
        assert(q.size()==res.nodes.size());
        std::uint64_t got=0;
        for(int i=0;i<n;++i) { assert(res.length[i]==static_cast<std::size_t>(depth[i])); got+=weights[i]*res.length[i]; }
        assert(got==res.cost);
    }
    bool overflow=false;
    try { (void)huffman_tree({std::numeric_limits<std::uint64_t>::max(),1}); }
    catch (const std::overflow_error&) { overflow=true; }
    assert(overflow);
    auto huge=huffman_tree(std::vector<std::uint64_t>(200'000,1));
    assert(huge.nodes.size()==399'999 && huge.cost==3'537'856);
}
