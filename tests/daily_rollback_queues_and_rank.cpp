#include "../daily/data-structure/IndexedPriorityQueue.hpp"
#include "../daily/data-structure/RadixHeap.hpp"
#include "../daily/data-structure/RollbackFenwickTree.hpp"
#include "../daily/data-structure/StampedArray.hpp"
#include "../daily/data-structure/StaticBitVector.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace eez::daily;

static void reset_and_rollback(std::mt19937_64& g) {
    for (std::size_t n : {0, 1, 2, 7, 30, 65, 129}) {
        StampedArray<int> s(n, 10);
        std::vector<int> plain(n, 10);
        std::vector<std::size_t> writes;
        std::vector<bool> seen(n);
        int reset_value = 10;
        RollbackFenwickTree<long long> fw(n);
        std::vector<std::vector<long long>> versions(1, std::vector<long long>(n));
        for (unsigned z = 0; z < 2000; ++z) {
            if (n && g()%3) {
                auto i = g()%n;
                auto v = int(g()%2001)-1000;
                s.set(i, v);
                plain[i]=v;
                if (!seen[i]) { writes.push_back(i); seen[i] = true; }
                fw.add(i, v);
                auto a = versions.back();
                a[i] += v;
                versions.push_back(std::move(a));
            } else {
                if (g()%2) { reset_value = int(g()%100)-50; s.reset(reset_value); }
                else s.reset();
                std::fill(plain.begin(), plain.end(), reset_value);
                std::fill(seen.begin(), seen.end(), false);
                writes.clear();
                auto snap = g()%versions.size();
                fw.rollback(snap);
                versions.resize(snap+1);
            }
            assert(std::ranges::equal(writes, s.touched_indices()));
            for (std::size_t i=0;i<n;++i) {
                assert(s.get(i)==plain[i] && s.touched(i)==seen[i]);
                assert(fw.sum(i,i+1)==versions.back()[i]);
            }
            auto l=g()%(n+1),r=g()%(n+1);
            if (l>r) std::swap(l,r);
            assert(fw.sum(l,r)==std::accumulate(versions.back().begin()+l, versions.back().begin()+r, 0LL));
            assert(fw.snapshot()+1==versions.size());
        }
    }
    RollbackFenwickTree<long long> v(1);
    v.add(0, std::numeric_limits<long long>::min());
    assert(v.sum(0,1)==std::numeric_limits<long long>::min());
    v.rollback(0); // No signed negation of LLONG_MIN.
    assert(v.sum(0,1)==0);
    StampedArray<std::string> s(5, "abc");
    s.set(2,"old");
    s.reset("new");
    assert(s.get(2)=="new" && !s.touched(2));
}

template<class Cmp>
static void indexed(std::mt19937_64& g, Cmp cmp) {
    IndexedPriorityQueue<int, Cmp> q(113, cmp);
    std::vector<std::optional<int>> plain(113);
    for (unsigned z=0;z<35000;++z) {
        std::size_t id=g()%plain.size();
        std::optional<std::pair<std::size_t,int>> best;
        std::size_t n=0;
        for (std::size_t i=0;i<plain.size();++i) if (plain[i]) {
            ++n;
            if (!best || cmp(*plain[i],best->second)) best=std::pair{i,*plain[i]};
        }
        assert(q.size()==n && q.empty()==!best && q.get(id)==plain[id]);
        if (best) assert(q.top_id()==best->first);
        switch(g()%5) {
        case 0:
            if (best) {
                assert(q.pop()==*best);
                plain[best->first].reset();
            }
            break;
        case 1:
            assert(q.erase(id)==plain[id].has_value());
            plain[id].reset();
            break;
        default:
            plain[id]=int(g()%25)-12;
            q.set(id,*plain[id]);
        }
    }
}

template<class T>
concept HasRadixKey = requires { typename RadixHeap<T, int>; };
static_assert(!HasRadixKey<bool> && !HasRadixKey<const unsigned> && !HasRadixKey<volatile unsigned>);

template<class Key>
static void radix_character_key() {
    RadixHeap<Key, int> q;
    const auto max = std::numeric_limits<Key>::max();
    q.push(max, 10);
    q.push(Key(1), 20);
    assert(q.pop() == (std::pair{Key(1), 20}));
    q.push(Key(1), 30);
    assert(q.pop() == (std::pair{Key(1), 30}));
    assert(q.pop() == (std::pair{max, 10}));
}

static void radix(std::mt19937_64& g) {
    using U=std::uint64_t;
    for (U lower : {U{0}, U{1}<<63, ~U{0}-512}) {
        RadixHeap<U,int> q(lower);
        std::multimap<U,int> want;
        for (int i=0;i<20000;++i) {
            assert(q.size()==want.size() && q.empty()==want.empty());
            if (want.empty() || g()%5<3) {
                auto l=q.lower_bound();
                auto k=std::max(l, U(g()));
                if (i%5==0) k=l;
                if (i%5==1) k=~U{0};
                q.push(k,i);
                want.emplace(k,i);
            } else {
                auto [k,v]=q.pop();
                assert(k==want.begin()->first && q.lower_bound()==k);
                auto [l,r]=want.equal_range(k);
                auto it=std::find_if(l,r,[v](const auto& x){return x.second==v;});
                assert(it!=r);
                want.erase(it);
            }
        }
        while (!want.empty()) {
            auto [k,v]=q.pop();
            (void)v;
            assert(k==want.begin()->first);
            want.erase(want.begin());
        }
    }
    RadixHeap<std::uint8_t,std::string> small;
    small.push(255,"big"); small.push(1,"small");
    assert(small.pop().second=="small" && small.pop().second=="big");
}

static void bitvector(std::mt19937_64& g) {
    for (std::size_t n=0;n<=400;++n) for (auto mode:{0,1,2,3,4}) {
        std::vector<bool> a(n);
        for (std::size_t i=0;i<n;++i)
            a[i] = mode==0 ? false : mode==1 ? true : mode==2 ? (i%64==63) : mode==3 ? (i%64!=0) : g()%2;
        StaticBitVector b(a);
        assert(b.size()==n);
        for (bool bit:{false,true}) {
            std::vector<std::size_t> want;
            for (std::size_t i=0;i<=n;++i) {
                assert(b.rank(i,bit)==want.size());
                if (i<n) {
                    assert(b.get(i)==a[i]);
                    if (a[i]==bit) want.push_back(i);
                }
            }
            for (std::size_t k=0;k<want.size();++k) assert(b.select(k,bit)==want[k]);
            assert(b.select(want.size(),bit)==n);
            for (std::size_t i=0;i<=n;++i) {
                auto it=std::lower_bound(want.begin(),want.end(),i);
                assert(b.next(i,bit)==(it==want.end()?n:*it));
            }
        }
    }
}

int main() {
    std::mt19937_64 g(69541552);
    reset_and_rollback(g);
    indexed(g,std::less<int>{});
    indexed(g,std::greater<int>{});
    radix(g);
    radix_character_key<char8_t>();
    radix_character_key<char16_t>();
    radix_character_key<char32_t>();
    bitvector(g);
}
