---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IndexedPriorityQueue.hpp
    title: "\u6DFB\u5B57\u4ED8\u304D\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  - icon: ':warning:'
    path: daily/data-structure/RadixHeap.hpp
    title: "\u5358\u8ABF\u6574\u6570\u30AD\u30FC\u306E\u512A\u5148\u5EA6\u4ED8\u304D\
      \u30AD\u30E5\u30FC\uFF08Radix Heap\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/RollbackFenwickTree.hpp
    title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u53EF\u80FD\u306A Fenwick \u6728"
  - icon: ':warning:'
    path: daily/data-structure/StampedArray.hpp
    title: "\u4E00\u62EC\u30EA\u30BB\u30C3\u30C8\u4ED8\u304D\u914D\u5217"
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/IndexedPriorityQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Compare = std::less<T>>\nclass IndexedPriorityQueue {\n    static constexpr\
    \ auto missing = std::size_t(-1);\n    std::vector<std::optional<T>> key_;\n \
    \   std::vector<std::size_t> heap_, pos_;\n    [[no_unique_address]] Compare less_;\n\
    \n    bool earlier(std::size_t a, std::size_t b) const {\n        a = heap_[a];\
    \ b = heap_[b];\n        if (less_(*key_[a], *key_[b])) return true;\n       \
    \ return !less_(*key_[b], *key_[a]) && a < b;\n    }\n\n    void swap_at(std::size_t\
    \ a, std::size_t b) {\n        std::swap(heap_[a], heap_[b]);\n        pos_[heap_[a]]\
    \ = a;\n        pos_[heap_[b]] = b;\n    }\n\n    void fix(std::size_t i) {\n\
    \        if (i && earlier(i, (i - 1) / 2)) {\n            do {\n             \
    \   auto p = (i - 1) / 2;\n                swap_at(p, i);\n                i =\
    \ p;\n            } while (i && earlier(i, (i - 1) / 2));\n        } else {\n\
    \            while (i < heap_.size() / 2) {\n                auto c = 2 * i +\
    \ 1;\n                if (c + 1 < heap_.size() && earlier(c + 1, c)) ++c;\n  \
    \              if (!earlier(c, i)) break;\n                swap_at(i, c);\n  \
    \              i = c;\n            }\n        }\n    }\n\npublic:\n    explicit\
    \ IndexedPriorityQueue(std::size_t n, Compare cmp = Compare{})\n        : key_(n),\
    \ pos_(n, missing), less_(std::move(cmp)) { heap_.reserve(n); }\n\n    std::size_t\
    \ size() const { return heap_.size(); }\n    bool empty() const { return heap_.empty();\
    \ }\n    const std::optional<T>& get(std::size_t id) const { return key_.at(id);\
    \ }\n    bool contains(std::size_t id) const { return get(id).has_value(); }\n\
    \n    void set(std::size_t id, T value) {\n        key_.at(id) = std::move(value);\n\
    \        if (pos_[id] == missing) {\n            pos_[id] = heap_.size();\n  \
    \          heap_.push_back(id);\n        }\n        fix(pos_[id]);\n    }\n\n\
    \    bool erase(std::size_t id) {\n        if (!contains(id)) return false;\n\
    \        auto i = pos_[id];\n        swap_at(i, heap_.size() - 1);\n        heap_.pop_back();\n\
    \        pos_[id] = missing;\n        key_[id].reset();\n        if (i < heap_.size())\
    \ fix(i);\n        return true;\n    }\n\n    std::size_t top_id() const {\n \
    \       assert(!empty());\n        return heap_.front();\n    }\n\n    std::pair<std::size_t,\
    \ T> pop() {\n        const auto id = top_id();\n        T value = std::move(*key_[id]);\n\
    \        erase(id);\n        return {id, std::move(value)};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/RadixHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RadixHeap.hpp.html\n\
    #include <array>\n#include <bit>\n#line 6 \"daily/data-structure/RadixHeap.hpp\"\
    \n#include <concepts>\n#line 8 \"daily/data-structure/RadixHeap.hpp\"\n#include\
    \ <limits>\n#include <type_traits>\n#line 12 \"daily/data-structure/RadixHeap.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral Key, class Value>\n\
    requires (!std::is_same_v<Key, bool> && std::is_same_v<Key, std::remove_cv_t<Key>>)\n\
    class RadixHeap {\n    using Entry = std::pair<Key, Value>;\n    static constexpr\
    \ auto bits = std::numeric_limits<Key>::digits;\n    std::array<std::vector<Entry>,\
    \ bits + 1> buckets_;\n    Key last_;\n    std::size_t size_ = 0;\n\n    std::size_t\
    \ bucket(Key k) const {\n        using Bits = std::make_unsigned_t<Key>;\n   \
    \     return std::bit_width(static_cast<Bits>(k ^ last_));\n    }\n\n    void\
    \ refill() {\n        if (!buckets_[0].empty()) return;\n        std::size_t i\
    \ = 1;\n        while (buckets_[i].empty()) ++i;\n        std::vector<Entry> src;\n\
    \        src.swap(buckets_[i]);\n        last_ = src.front().first;\n        for\
    \ (const auto& entry : src) if (entry.first < last_) last_ = entry.first;\n  \
    \      for (auto& entry : src) buckets_[bucket(entry.first)].push_back(std::move(entry));\n\
    \    }\n\npublic:\n    explicit RadixHeap(Key lower = 0) : last_(lower) {}\n \
    \   bool empty() const { return size_ == 0; }\n    std::size_t size() const {\
    \ return size_; }\n    Key lower_bound() const { return last_; }\n\n    void push(Key\
    \ k, Value value) {\n        assert(k >= last_);\n        buckets_[bucket(k)].emplace_back(k,\
    \ std::move(value));\n        ++size_;\n    }\n\n    Entry pop() {\n        assert(!empty());\n\
    \        refill();\n        auto& b = buckets_[0];\n        auto entry = std::move(b.back());\n\
    \        b.pop_back();\n        --size_;\n        return entry;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/RollbackFenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackFenwickTree.hpp.html\n\
    #line 7 \"daily/data-structure/RollbackFenwickTree.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass RollbackFenwickTree {\n    std::vector<T> tree_;\n\
    \    std::vector<std::pair<std::size_t, T>> history_;\n    std::vector<std::size_t>\
    \ starts_;\n\n    static std::size_t lowbit(std::size_t i) { return i & (std::size_t(0)\
    \ - i); }\n\npublic:\n    explicit RollbackFenwickTree(std::size_t n) : tree_(n,\
    \ T{}) {}\n    std::size_t size() const { return tree_.size(); }\n    std::size_t\
    \ snapshot() const { return starts_.size(); }\n\n    void add(std::size_t i, const\
    \ T& x) {\n        assert(i < size());\n        starts_.push_back(history_.size());\n\
    \        for (++i;;) {\n            auto& cell = tree_[i - 1];\n            history_.emplace_back(i\
    \ - 1, cell);\n            cell += x;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n\n    T prefix_sum(std::size_t r) const {\n        assert(r <= size());\n\
    \        T value{};\n        for (; r; r -= lowbit(r)) value += tree_[r - 1];\n\
    \        return value;\n    }\n\n    T sum(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= size());\n        return prefix_sum(r) - prefix_sum(l);\n\
    \    }\n\n    void rollback(std::size_t snapshot) {\n        assert(snapshot <=\
    \ starts_.size());\n        if (snapshot == starts_.size()) return;\n        const\
    \ auto limit = starts_[snapshot];\n        while (history_.size() > limit) {\n\
    \            auto& [i, value] = history_.back();\n            tree_[i] = std::move(value);\n\
    \            history_.pop_back();\n        }\n        starts_.resize(snapshot);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/StampedArray.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/StampedArray.hpp.html\n\
    #line 5 \"daily/data-structure/StampedArray.hpp\"\n#include <span>\n#line 8 \"\
    daily/data-structure/StampedArray.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass StampedArray {\n    T initial_;\n    std::vector<T> values_;\n   \
    \ std::vector<std::size_t> index_, order_;\n    std::size_t used_ = 0;\n\npublic:\n\
    \    explicit StampedArray(std::size_t n, T value = T{})\n        : initial_(std::move(value)),\
    \ values_(n, initial_), index_(n), order_(n) {}\n\n    std::size_t size() const\
    \ { return values_.size(); }\n    bool touched(std::size_t i) const {\n      \
    \  assert(i < size());\n        const auto p = index_[i];\n        return p <\
    \ used_ && order_[p] == i;\n    }\n    T get(std::size_t i) const { return touched(i)\
    \ ? values_[i] : initial_; }\n\n    void set(std::size_t i, T value) {\n     \
    \   assert(i < size());\n        values_[i] = std::move(value);\n        if (!touched(i))\
    \ {\n            index_[i] = used_;\n            order_[used_++] = i;\n      \
    \  }\n    }\n\n    std::span<const std::size_t> touched_indices() const { return\
    \ {order_.data(), used_}; }\n    void reset() { used_ = 0; }\n    void reset(T\
    \ value) {\n        initial_ = std::move(value);\n        reset();\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/StaticBitVector.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#line 7 \"daily/data-structure/StaticBitVector.hpp\"\n#include\
    \ <cstdint>\n#line 9 \"daily/data-structure/StaticBitVector.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass StaticBitVector {\n    std::size_t n_;\n    std::vector<std::uint64_t>\
    \ words_;\n    std::vector<std::size_t> prefix_;\n\n    static std::uint64_t mask(std::size_t\
    \ n) {\n        return n == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) -\
    \ 1;\n    }\n\npublic:\n    explicit StaticBitVector(const std::vector<bool>&\
    \ bits)\n        : n_(bits.size()), words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size()\
    \ + 1) {\n        for (std::size_t i = 0; i < n_; ++i)\n            if (bits[i])\
    \ words_[i / 64] |= std::uint64_t(1) << (i % 64);\n        for (std::size_t i\
    \ = 0; i < words_.size(); ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 6 \"tests/daily_rollback_queues_and_rank.cpp\"\n\
    \n#line 13 \"tests/daily_rollback_queues_and_rank.cpp\"\n#include <map>\n#include\
    \ <numeric>\n#line 16 \"tests/daily_rollback_queues_and_rank.cpp\"\n#include <random>\n\
    #include <string>\n#line 20 \"tests/daily_rollback_queues_and_rank.cpp\"\n\nusing\
    \ namespace eez::daily;\n\nstatic void reset_and_rollback(std::mt19937_64& g)\
    \ {\n    for (std::size_t n : {0, 1, 2, 7, 30, 65, 129}) {\n        StampedArray<int>\
    \ s(n, 10);\n        std::vector<int> plain(n, 10);\n        std::vector<std::size_t>\
    \ writes;\n        std::vector<bool> seen(n);\n        int reset_value = 10;\n\
    \        RollbackFenwickTree<long long> fw(n);\n        std::vector<std::vector<long\
    \ long>> versions(1, std::vector<long long>(n));\n        for (unsigned z = 0;\
    \ z < 2000; ++z) {\n            if (n && g()%3) {\n                auto i = g()%n;\n\
    \                auto v = int(g()%2001)-1000;\n                s.set(i, v);\n\
    \                plain[i]=v;\n                if (!seen[i]) { writes.push_back(i);\
    \ seen[i] = true; }\n                fw.add(i, v);\n                auto a = versions.back();\n\
    \                a[i] += v;\n                versions.push_back(std::move(a));\n\
    \            } else {\n                if (g()%2) { reset_value = int(g()%100)-50;\
    \ s.reset(reset_value); }\n                else s.reset();\n                std::fill(plain.begin(),\
    \ plain.end(), reset_value);\n                std::fill(seen.begin(), seen.end(),\
    \ false);\n                writes.clear();\n                auto snap = g()%versions.size();\n\
    \                fw.rollback(snap);\n                versions.resize(snap+1);\n\
    \            }\n            assert(std::ranges::equal(writes, s.touched_indices()));\n\
    \            for (std::size_t i=0;i<n;++i) {\n                assert(s.get(i)==plain[i]\
    \ && s.touched(i)==seen[i]);\n                assert(fw.sum(i,i+1)==versions.back()[i]);\n\
    \            }\n            auto l=g()%(n+1),r=g()%(n+1);\n            if (l>r)\
    \ std::swap(l,r);\n            assert(fw.sum(l,r)==std::accumulate(versions.back().begin()+l,\
    \ versions.back().begin()+r, 0LL));\n            assert(fw.snapshot()+1==versions.size());\n\
    \        }\n    }\n    RollbackFenwickTree<long long> v(1);\n    v.add(0, std::numeric_limits<long\
    \ long>::min());\n    assert(v.sum(0,1)==std::numeric_limits<long long>::min());\n\
    \    v.rollback(0); // No signed negation of LLONG_MIN.\n    assert(v.sum(0,1)==0);\n\
    \    StampedArray<std::string> s(5, \"abc\");\n    s.set(2,\"old\");\n    s.reset(\"\
    new\");\n    assert(s.get(2)==\"new\" && !s.touched(2));\n}\n\ntemplate<class\
    \ Cmp>\nstatic void indexed(std::mt19937_64& g, Cmp cmp) {\n    IndexedPriorityQueue<int,\
    \ Cmp> q(113, cmp);\n    std::vector<std::optional<int>> plain(113);\n    for\
    \ (unsigned z=0;z<35000;++z) {\n        std::size_t id=g()%plain.size();\n   \
    \     std::optional<std::pair<std::size_t,int>> best;\n        std::size_t n=0;\n\
    \        for (std::size_t i=0;i<plain.size();++i) if (plain[i]) {\n          \
    \  ++n;\n            if (!best || cmp(*plain[i],best->second)) best=std::pair{i,*plain[i]};\n\
    \        }\n        assert(q.size()==n && q.empty()==!best && q.get(id)==plain[id]);\n\
    \        if (best) assert(q.top_id()==best->first);\n        switch(g()%5) {\n\
    \        case 0:\n            if (best) {\n                assert(q.pop()==*best);\n\
    \                plain[best->first].reset();\n            }\n            break;\n\
    \        case 1:\n            assert(q.erase(id)==plain[id].has_value());\n  \
    \          plain[id].reset();\n            break;\n        default:\n        \
    \    plain[id]=int(g()%25)-12;\n            q.set(id,*plain[id]);\n        }\n\
    \    }\n}\n\ntemplate<class T>\nconcept HasRadixKey = requires { typename RadixHeap<T,\
    \ int>; };\nstatic_assert(!HasRadixKey<bool> && !HasRadixKey<const unsigned> &&\
    \ !HasRadixKey<volatile unsigned>);\n\ntemplate<class Key>\nstatic void radix_character_key()\
    \ {\n    RadixHeap<Key, int> q;\n    const auto max = std::numeric_limits<Key>::max();\n\
    \    q.push(max, 10);\n    q.push(Key(1), 20);\n    assert(q.pop() == (std::pair{Key(1),\
    \ 20}));\n    q.push(Key(1), 30);\n    assert(q.pop() == (std::pair{Key(1), 30}));\n\
    \    assert(q.pop() == (std::pair{max, 10}));\n}\n\nstatic void radix(std::mt19937_64&\
    \ g) {\n    using U=std::uint64_t;\n    for (U lower : {U{0}, U{1}<<63, ~U{0}-512})\
    \ {\n        RadixHeap<U,int> q(lower);\n        std::multimap<U,int> want;\n\
    \        for (int i=0;i<20000;++i) {\n            assert(q.size()==want.size()\
    \ && q.empty()==want.empty());\n            if (want.empty() || g()%5<3) {\n \
    \               auto l=q.lower_bound();\n                auto k=std::max(l, U(g()));\n\
    \                if (i%5==0) k=l;\n                if (i%5==1) k=~U{0};\n    \
    \            q.push(k,i);\n                want.emplace(k,i);\n            } else\
    \ {\n                auto [k,v]=q.pop();\n                assert(k==want.begin()->first\
    \ && q.lower_bound()==k);\n                auto [l,r]=want.equal_range(k);\n \
    \               auto it=std::find_if(l,r,[v](const auto& x){return x.second==v;});\n\
    \                assert(it!=r);\n                want.erase(it);\n           \
    \ }\n        }\n        while (!want.empty()) {\n            auto [k,v]=q.pop();\n\
    \            (void)v;\n            assert(k==want.begin()->first);\n         \
    \   want.erase(want.begin());\n        }\n    }\n    RadixHeap<std::uint8_t,std::string>\
    \ small;\n    small.push(255,\"big\"); small.push(1,\"small\");\n    assert(small.pop().second==\"\
    small\" && small.pop().second==\"big\");\n}\n\nstatic void bitvector(std::mt19937_64&\
    \ g) {\n    for (std::size_t n=0;n<=400;++n) for (auto mode:{0,1,2,3,4}) {\n \
    \       std::vector<bool> a(n);\n        for (std::size_t i=0;i<n;++i)\n     \
    \       a[i] = mode==0 ? false : mode==1 ? true : mode==2 ? (i%64==63) : mode==3\
    \ ? (i%64!=0) : g()%2;\n        StaticBitVector b(a);\n        assert(b.size()==n);\n\
    \        for (bool bit:{false,true}) {\n            std::vector<std::size_t> want;\n\
    \            for (std::size_t i=0;i<=n;++i) {\n                assert(b.rank(i,bit)==want.size());\n\
    \                if (i<n) {\n                    assert(b.get(i)==a[i]);\n   \
    \                 if (a[i]==bit) want.push_back(i);\n                }\n     \
    \       }\n            for (std::size_t k=0;k<want.size();++k) assert(b.select(k,bit)==want[k]);\n\
    \            assert(b.select(want.size(),bit)==n);\n            for (std::size_t\
    \ i=0;i<=n;++i) {\n                auto it=std::lower_bound(want.begin(),want.end(),i);\n\
    \                assert(b.next(i,bit)==(it==want.end()?n:*it));\n            }\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937_64 g(69541552);\n    reset_and_rollback(g);\n\
    \    indexed(g,std::less<int>{});\n    indexed(g,std::greater<int>{});\n    radix(g);\n\
    \    radix_character_key<char8_t>();\n    radix_character_key<char16_t>();\n \
    \   radix_character_key<char32_t>();\n    bitvector(g);\n}\n"
  code: "#include \"../daily/data-structure/IndexedPriorityQueue.hpp\"\n#include \"\
    ../daily/data-structure/RadixHeap.hpp\"\n#include \"../daily/data-structure/RollbackFenwickTree.hpp\"\
    \n#include \"../daily/data-structure/StampedArray.hpp\"\n#include \"../daily/data-structure/StaticBitVector.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <random>\n#include <string>\n#include <utility>\n\
    #include <vector>\n\nusing namespace eez::daily;\n\nstatic void reset_and_rollback(std::mt19937_64&\
    \ g) {\n    for (std::size_t n : {0, 1, 2, 7, 30, 65, 129}) {\n        StampedArray<int>\
    \ s(n, 10);\n        std::vector<int> plain(n, 10);\n        std::vector<std::size_t>\
    \ writes;\n        std::vector<bool> seen(n);\n        int reset_value = 10;\n\
    \        RollbackFenwickTree<long long> fw(n);\n        std::vector<std::vector<long\
    \ long>> versions(1, std::vector<long long>(n));\n        for (unsigned z = 0;\
    \ z < 2000; ++z) {\n            if (n && g()%3) {\n                auto i = g()%n;\n\
    \                auto v = int(g()%2001)-1000;\n                s.set(i, v);\n\
    \                plain[i]=v;\n                if (!seen[i]) { writes.push_back(i);\
    \ seen[i] = true; }\n                fw.add(i, v);\n                auto a = versions.back();\n\
    \                a[i] += v;\n                versions.push_back(std::move(a));\n\
    \            } else {\n                if (g()%2) { reset_value = int(g()%100)-50;\
    \ s.reset(reset_value); }\n                else s.reset();\n                std::fill(plain.begin(),\
    \ plain.end(), reset_value);\n                std::fill(seen.begin(), seen.end(),\
    \ false);\n                writes.clear();\n                auto snap = g()%versions.size();\n\
    \                fw.rollback(snap);\n                versions.resize(snap+1);\n\
    \            }\n            assert(std::ranges::equal(writes, s.touched_indices()));\n\
    \            for (std::size_t i=0;i<n;++i) {\n                assert(s.get(i)==plain[i]\
    \ && s.touched(i)==seen[i]);\n                assert(fw.sum(i,i+1)==versions.back()[i]);\n\
    \            }\n            auto l=g()%(n+1),r=g()%(n+1);\n            if (l>r)\
    \ std::swap(l,r);\n            assert(fw.sum(l,r)==std::accumulate(versions.back().begin()+l,\
    \ versions.back().begin()+r, 0LL));\n            assert(fw.snapshot()+1==versions.size());\n\
    \        }\n    }\n    RollbackFenwickTree<long long> v(1);\n    v.add(0, std::numeric_limits<long\
    \ long>::min());\n    assert(v.sum(0,1)==std::numeric_limits<long long>::min());\n\
    \    v.rollback(0); // No signed negation of LLONG_MIN.\n    assert(v.sum(0,1)==0);\n\
    \    StampedArray<std::string> s(5, \"abc\");\n    s.set(2,\"old\");\n    s.reset(\"\
    new\");\n    assert(s.get(2)==\"new\" && !s.touched(2));\n}\n\ntemplate<class\
    \ Cmp>\nstatic void indexed(std::mt19937_64& g, Cmp cmp) {\n    IndexedPriorityQueue<int,\
    \ Cmp> q(113, cmp);\n    std::vector<std::optional<int>> plain(113);\n    for\
    \ (unsigned z=0;z<35000;++z) {\n        std::size_t id=g()%plain.size();\n   \
    \     std::optional<std::pair<std::size_t,int>> best;\n        std::size_t n=0;\n\
    \        for (std::size_t i=0;i<plain.size();++i) if (plain[i]) {\n          \
    \  ++n;\n            if (!best || cmp(*plain[i],best->second)) best=std::pair{i,*plain[i]};\n\
    \        }\n        assert(q.size()==n && q.empty()==!best && q.get(id)==plain[id]);\n\
    \        if (best) assert(q.top_id()==best->first);\n        switch(g()%5) {\n\
    \        case 0:\n            if (best) {\n                assert(q.pop()==*best);\n\
    \                plain[best->first].reset();\n            }\n            break;\n\
    \        case 1:\n            assert(q.erase(id)==plain[id].has_value());\n  \
    \          plain[id].reset();\n            break;\n        default:\n        \
    \    plain[id]=int(g()%25)-12;\n            q.set(id,*plain[id]);\n        }\n\
    \    }\n}\n\ntemplate<class T>\nconcept HasRadixKey = requires { typename RadixHeap<T,\
    \ int>; };\nstatic_assert(!HasRadixKey<bool> && !HasRadixKey<const unsigned> &&\
    \ !HasRadixKey<volatile unsigned>);\n\ntemplate<class Key>\nstatic void radix_character_key()\
    \ {\n    RadixHeap<Key, int> q;\n    const auto max = std::numeric_limits<Key>::max();\n\
    \    q.push(max, 10);\n    q.push(Key(1), 20);\n    assert(q.pop() == (std::pair{Key(1),\
    \ 20}));\n    q.push(Key(1), 30);\n    assert(q.pop() == (std::pair{Key(1), 30}));\n\
    \    assert(q.pop() == (std::pair{max, 10}));\n}\n\nstatic void radix(std::mt19937_64&\
    \ g) {\n    using U=std::uint64_t;\n    for (U lower : {U{0}, U{1}<<63, ~U{0}-512})\
    \ {\n        RadixHeap<U,int> q(lower);\n        std::multimap<U,int> want;\n\
    \        for (int i=0;i<20000;++i) {\n            assert(q.size()==want.size()\
    \ && q.empty()==want.empty());\n            if (want.empty() || g()%5<3) {\n \
    \               auto l=q.lower_bound();\n                auto k=std::max(l, U(g()));\n\
    \                if (i%5==0) k=l;\n                if (i%5==1) k=~U{0};\n    \
    \            q.push(k,i);\n                want.emplace(k,i);\n            } else\
    \ {\n                auto [k,v]=q.pop();\n                assert(k==want.begin()->first\
    \ && q.lower_bound()==k);\n                auto [l,r]=want.equal_range(k);\n \
    \               auto it=std::find_if(l,r,[v](const auto& x){return x.second==v;});\n\
    \                assert(it!=r);\n                want.erase(it);\n           \
    \ }\n        }\n        while (!want.empty()) {\n            auto [k,v]=q.pop();\n\
    \            (void)v;\n            assert(k==want.begin()->first);\n         \
    \   want.erase(want.begin());\n        }\n    }\n    RadixHeap<std::uint8_t,std::string>\
    \ small;\n    small.push(255,\"big\"); small.push(1,\"small\");\n    assert(small.pop().second==\"\
    small\" && small.pop().second==\"big\");\n}\n\nstatic void bitvector(std::mt19937_64&\
    \ g) {\n    for (std::size_t n=0;n<=400;++n) for (auto mode:{0,1,2,3,4}) {\n \
    \       std::vector<bool> a(n);\n        for (std::size_t i=0;i<n;++i)\n     \
    \       a[i] = mode==0 ? false : mode==1 ? true : mode==2 ? (i%64==63) : mode==3\
    \ ? (i%64!=0) : g()%2;\n        StaticBitVector b(a);\n        assert(b.size()==n);\n\
    \        for (bool bit:{false,true}) {\n            std::vector<std::size_t> want;\n\
    \            for (std::size_t i=0;i<=n;++i) {\n                assert(b.rank(i,bit)==want.size());\n\
    \                if (i<n) {\n                    assert(b.get(i)==a[i]);\n   \
    \                 if (a[i]==bit) want.push_back(i);\n                }\n     \
    \       }\n            for (std::size_t k=0;k<want.size();++k) assert(b.select(k,bit)==want[k]);\n\
    \            assert(b.select(want.size(),bit)==n);\n            for (std::size_t\
    \ i=0;i<=n;++i) {\n                auto it=std::lower_bound(want.begin(),want.end(),i);\n\
    \                assert(b.next(i,bit)==(it==want.end()?n:*it));\n            }\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937_64 g(69541552);\n    reset_and_rollback(g);\n\
    \    indexed(g,std::less<int>{});\n    indexed(g,std::greater<int>{});\n    radix(g);\n\
    \    radix_character_key<char8_t>();\n    radix_character_key<char16_t>();\n \
    \   radix_character_key<char32_t>();\n    bitvector(g);\n}\n"
  dependsOn:
  - daily/data-structure/IndexedPriorityQueue.hpp
  - daily/data-structure/RadixHeap.hpp
  - daily/data-structure/RollbackFenwickTree.hpp
  - daily/data-structure/StampedArray.hpp
  - daily/data-structure/StaticBitVector.hpp
  isVerificationFile: false
  path: tests/daily_rollback_queues_and_rank.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rollback_queues_and_rank.cpp
layout: document
redirect_from:
- /library/tests/daily_rollback_queues_and_rank.cpp
- /library/tests/daily_rollback_queues_and_rank.cpp.html
title: tests/daily_rollback_queues_and_rank.cpp
---
