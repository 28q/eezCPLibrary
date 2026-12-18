#include "../daily/algorithm/LongestMonotoneSubsequenceCount.hpp"
#include "../daily/algorithm/MoWithUpdates.hpp"
#include "../daily/algorithm/SubarrayFoldRuns.hpp"
#include "../daily/algorithm/TopKSubarraySums.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
std::mt19937_64 rng(914592);
int pick(int n) { return static_cast<int>(rng()%n); }
struct MoTrace {
    std::deque<std::pair<int,int>> active;
    const std::vector<std::vector<std::pair<int,int>>>& reference;
    std::vector<int> seen;
    explicit MoTrace(const std::vector<std::vector<std::pair<int,int>>>& a):reference(a),seen(a.size()) {}
    void add_left(int i,int x) {
        if (!active.empty()) assert(active.front().first==i+1);
        active.emplace_front(i,x);
    }
    void add_right(int i,int x) {
        if (!active.empty()) assert(active.back().first==i-1);
        active.emplace_back(i,x);
    }
    void remove_left(int i,int x) {
        assert((active.front()==std::pair{i,x})); active.pop_front();
    }
    void remove_right(int i,int x) {
        assert((active.back()==std::pair{i,x})); active.pop_back();
    }
    void replace(int i,int from,int to) {
        auto k=i-active.front().first;
        assert(k>=0 && k<static_cast<int>(active.size()));
        assert((active[k]==std::pair{i,from}));
        active[k].second=to;
    }
    void answer(std::size_t i) {
        assert(!seen[i]++);
        assert(std::equal(active.begin(),active.end(),reference[i].begin(),reference[i].end()));
    }
};
void mo() {
    for(int trial=0;trial<380;++trial) {
        int n=pick(150),u=n?pick(180):0,q=pick(240);
        std::vector<int> a(n);
        for (int& x:a) x=pick(16)-8;
        std::vector<MoPointAssignment<int>> changes;
        std::vector<std::vector<int>> states{a};
        for(int j=0;j<u;++j) {
            int i=pick(n),x=pick(16)-8;
            changes.push_back({i,x});
            states.push_back(states.back());
            states.back()[i]=x;
        }
        std::vector<TimedRange> queries;
        std::vector<std::vector<std::pair<int,int>>> ref;
        for(int j=0;j<q;++j) {
            int l=pick(n+1),r=pick(n+1),t=pick(u+1);
            if (l>r) std::swap(l,r);
            queries.push_back({l,r,static_cast<std::size_t>(t)});
            ref.emplace_back();
            for(int i=l;i<r;++i) ref.back().emplace_back(i,states[t][i]);
        }
        MoTrace checker(ref);
        run_mo_with_updates<int>(a,changes,queries,checker,trial%4?0:1+pick(250));
        assert(checker.active.empty() && std::accumulate(checker.seen.begin(),checker.seen.end(),0)==q);
    }
}
void runs() {
    auto gcd=[](int a,int b) { return std::gcd(a,b); };
    auto bor=[](int a,int b) { return a|b; };
    auto check=[]<class F>(F f) {
        for(int t=0;t<330;++t) {
            SubarrayFoldRuns<int,F> ds(f);
            std::vector<int> a;
            for(int q=0;q<240;++q) {
                if (q%113==0) { ds.clear(); a.clear(); }
                a.push_back(pick(4096));
                ds.append(a.back());
                int n=static_cast<int>(a.size());
                assert(ds.size()==a.size());
                std::vector<int> ref(n);
                ref.back()=a.back();
                // GCD and OR are associative so reuse suffix values.
                for(int i=n-2;i>=0;--i) ref[i]=f(a[i],ref[i+1]);
                std::size_t boundary=0;
                int old=-1;
                for(const auto& [l,r,x]:ds.runs()) {
                    assert(l==boundary && l<r && r<=a.size() && old!=x);
                    for(auto i=l;i<r;++i) assert(x==ref[i]);
                    boundary=r; old=x;
                }
                assert(boundary==a.size());
            }
        }
    };
    check(gcd); check(bor);
    SubarrayFoldRuns<std::string,std::plus<std::string>> concat(std::plus<std::string>{});
    concat.append("left"); concat.append("-"); concat.append("right");
    assert(concat.runs()[0].value=="left-right" && concat.runs()[1].value=="-right");
}
void topk() {
    for(int trial=0;trial<3000;++trial) {
        int n=pick(45),lmin=1+pick(n+3),lmax=lmin+pick(n+3);
        std::vector<std::int64_t> a(n);
        for(auto& x:a) x=trial%5?pick(20)-10:0;
        std::vector<SubarraySumWitness> ref;
        for(int l=0;l<n;++l) {
            std::int64_t sum=0;
            for(int r=l+1;r<=n;++r) {
                sum+=a[r-1];
                if (lmin<=r-l && r-l<=lmax) ref.push_back({sum,l,r});
            }
        }
        std::sort(ref.begin(),ref.end(),[](auto a,auto b) {
            return a.sum!=b.sum?a.sum>b.sum:a.l!=b.l?a.l<b.l:a.r<b.r;
        });
        auto k=static_cast<std::size_t>(pick(800));
        ref.resize(std::min(k,ref.size()));
        assert(top_k_subarray_sums(a,k,lmin,lmax)==ref);
    }
    constexpr auto lo=std::numeric_limits<std::int64_t>::min();
    constexpr auto hi=std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> a{lo,hi,1};
    assert((top_k_subarray_sums(a,3,1,1)==std::vector<SubarraySumWitness>{{hi,1,2},{1,2,3},{lo,0,1}}));
    bool bad=false;
    try { (void)top_k_subarray_sums(a,3); } catch (const std::overflow_error&) { bad=true; }
    assert(bad);
    a={hi,1}; bad=false;
    try { (void)top_k_subarray_sums(a,1); } catch (const std::overflow_error&) { bad=true; }
    assert(bad);
    a.assign(200000,1);
    auto out=top_k_subarray_sums(a,10000,3,45);
    assert(out.size()==10000 && out.front().sum==45 && out.back().l==9999 && out.back().r==10044);
}
void counts() {
    using C=MonotoneLengthCount<std::uint64_t>;
    for(int trial=0;trial<1700;++trial) {
        int n=pick(14);
        std::vector<int> a(n);
        for(int& x:a) x=pick(11)-5;
        for(int m=0;m<4;++m) {
            const bool strict=m%2==0,desc=m>=2;
            auto less=[&](int x,int y) { return desc?x>y:x<y; };
            auto ds=count_longest_monotone_subsequences(a,strict?LisOrder::strict:LisOrder::nondecreasing,less);
            std::vector<C> ended(n);
            C total{};
            for(int s=1;s<(1<<n);++s) {
                int p=-1;
                bool good=true;
                std::size_t len=0;
                for(int i=0;i<n;++i) if ((s>>i)&1) {
                    if(p>=0 && (strict?!less(a[p],a[i]):less(a[i],a[p]))) { good=false; break; }
                    p=i; ++len;
                }
                if(!good) continue;
                auto add=[&](C& x) {
                    if(x.length<len) x={len,1};
                    else if(x.length==len) ++x.count;
                };
                add(ended[p]); add(total);
            }
            if(!n) total.count=1;
            assert(ds.ending==ended && ds.best==total);
        }
    }
    std::vector<int> a;
    for(int i=0;i<12;++i) for(int j=0;j<8;++j) a.push_back(i);
    auto wrapped=count_longest_monotone_subsequences<std::uint8_t>(a);
    assert(wrapped.best.length==12 && wrapped.best.count==0);
}
int main() { mo(); runs(); topk(); counts(); }
