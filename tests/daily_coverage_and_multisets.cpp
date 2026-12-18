#include "../daily/data-structure/BinaryXorMultiset.hpp"
#include "../daily/data-structure/IntervalCoverage.hpp"
#include "../daily/data-structure/RankedMultiset.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace eez::daily;

static void check_coverage(std::mt19937_64& gen) {
    for(int z=0;z<70;++z) {
        std::vector<int> bounds;
        for(int i=0;i<27;++i) bounds.push_back(int(gen()%211)-105);
        std::sort(bounds.begin(),bounds.end());
        bounds.erase(std::unique(bounds.begin(),bounds.end()),bounds.end());
        IntervalCoverage s(bounds);
        std::map<std::pair<int,int>,int> active;
        for(int q=0;q<700;++q) {
            auto a=bounds[gen()%bounds.size()],b=bounds[gen()%bounds.size()];
            if(a>b)std::swap(a,b);
            if(gen()%5<3) {
                s.insert(a,b);
                if(a!=b)++active[{a,b}];
            } else {
                auto it=active.find({a,b});
                assert(s.erase_one(a,b)==(it!=active.end()));
                if(it!=active.end()&&--it->second==0)active.erase(it);
            }
            auto total=0u, peak=0u;
            std::uint64_t length=0;
            for(const auto& [pair,k]:active) { (void)pair; total+=k; }
            for(std::size_t i=1;i<bounds.size();++i) {
                unsigned c=0;
                for(const auto& [p,k]:active) if(p.first<=bounds[i-1]&&bounds[i-1]<p.second)c+=k;
                peak=std::max(peak,c);
                if(c)length+=bounds[i]-bounds[i-1];
                assert(s.coverage(bounds[i-1])==c);
                assert(s.coverage(bounds[i]-1)==c);
            }
            assert(s.size()==total&&s.max_overlap()==peak&&s.union_length()==length);
            assert(s.coverage(bounds.back())==0&&s.coverage(bounds.front()-1)==0);
        }
    }
    IntervalCoverage<long long> full({LLONG_MIN,-1,0,LLONG_MAX});
    full.insert(LLONG_MIN,LLONG_MAX);
    full.insert(LLONG_MIN,0);
    full.insert(0,LLONG_MAX);
    assert(full.union_length()==std::numeric_limits<std::uint64_t>::max()&&full.max_overlap()==2);
    assert(full.coverage(LLONG_MIN)==2&&full.coverage(0)==2&&full.coverage(LLONG_MAX)==0);
    assert(full.erase_one(LLONG_MIN,LLONG_MAX)&&full.max_overlap()==1);
    assert(full.erase_one(0,LLONG_MAX)&&full.union_length()==(std::uint64_t{1}<<63));
    assert(full.erase_one(LLONG_MIN,0)&&full.union_length()==0);
    bool rejected=false;
    try { full.insert(-2,0); } catch(const std::out_of_range&) { rejected=true; }
    assert(rejected);
    IntervalCoverage<std::int8_t> tiny({-128,127});
    tiny.insert(-128,127);
    assert(tiny.union_length()==255);
    assert(IntervalCoverage<int>({}).coverage(0)==0);
}

static void xor_sets(std::mt19937_64& gen) {
    using U=std::uint64_t;
    for(int z=0;z<80;++z) {
        BinaryXorMultiset t;
        std::vector<U> pool(30);
        for(auto& x:pool)x=gen();
        pool[0]=0;pool[1]=~U{0};
        std::multiset<U> direct;
        for(int q=0;q<600;++q) {
            U x=pool[gen()%pool.size()];
            if(gen()%2) { direct.insert(x); t.insert(x); }
            else {
                auto it=direct.find(x);
                assert(t.erase_one(x)==(it!=direct.end()));
                if(it!=direct.end())direct.erase(it);
            }
            assert(t.size()==direct.size()&&t.count(x)==direct.count(x));
            x=gen();
            std::optional<U> mn,mx;
            for(auto v:direct) {
                if(!mn||(v^x)<(*mn^x))mn=v;
                if(!mx||(v^x)>(*mx^x))mx=v;
            }
            assert(t.min_xor_key(x)==mn&&t.max_xor_key(x)==mx);
        }
    }
    BinaryXorMultiset<> recycle;
    for(unsigned i=0;i<20000;++i) {
        auto x=gen();
        recycle.insert(x);
        assert(recycle.min_xor_key(5)==x&&recycle.erase_one(x));
        assert(!recycle.min_xor_key(0)&&recycle.storage_nodes()==65);
    }
    BinaryXorMultiset<1> small;
    small.insert(0);small.insert(1);small.insert(1);
    assert(small.max_xor_key(0)==1&&small.count(1)==2);
    bool rejected=false;
    try { small.insert(2); } catch(const std::out_of_range&) { rejected=true; }
    assert(rejected&&small.size()==3);
}

static void ranked(std::mt19937_64& gen) {
    for(int z=0;z<70;++z) {
        std::vector<int> base(90);
        for(auto& x:base)x=int(gen()%101)-50;
        RankedMultiset s(base);
        std::multiset<int> direct;
        for(int q=0;q<700;++q) {
            int x=base[gen()%base.size()];
            if(gen()%5<3) { direct.insert(x); s.insert(x); }
            else {
                auto it=direct.find(x);
                assert(s.erase_one(x)==(it!=direct.end()));
                if(it!=direct.end())direct.erase(it);
            }
            x=int(gen()%121)-60;
            auto l=direct.lower_bound(x);
            assert(s.order_of_key(x)==std::size_t(std::distance(direct.begin(),l)));
            assert(s.count(x)==direct.count(x)&&s.size()==direct.size());
            assert(s.predecessor(x)==(l==direct.begin()?std::nullopt:std::optional<int>(*std::prev(l))));
            assert(s.successor(x)==(l==direct.end()?std::nullopt:std::optional<int>(*l)));
            auto k=gen()%(direct.size()+1);
            assert(s.kth(k)==(k==direct.size()?std::nullopt:std::optional<int>(*std::next(direct.begin(),k))));
        }
    }
    RankedMultiset s(std::vector<std::string>{"b","","a","b"});
    s.insert("b");s.insert("b");s.insert("");
    assert(s.kth(0)=="");
    assert(s.order_of_key("a")==1&&s.successor("a")=="b"&&s.count("b")==2);
    bool rejected=false;
    try { s.insert("missing"); } catch(const std::out_of_range&) { rejected=true; }
    assert(rejected&&!s.erase_one("missing")&&s.size()==3);
}

int main() {
    std::mt19937_64 gen(7911597);
    check_coverage(gen);
    xor_sets(gen);
    ranked(gen);
}
