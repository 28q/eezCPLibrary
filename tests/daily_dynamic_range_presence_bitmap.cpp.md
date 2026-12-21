---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicRangePresenceBitmap.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u533A\u9593\u306E\u5B58\u5728\u96C6\u5408\
      \u30FBmex\u30FB\u6B20\u756A\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangePresenceBitmap.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangePresenceBitmap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass DynamicRangePresenceBitmap {\npublic:\n    using Value = std::int64_t;\n\
    \nprivate:\n    using Word = std::uint64_t;\n    static Word mask(std::size_t\
    \ k) { return k == 64 ? ~Word{0} : (Word{1}<<k)-1; }\n    static Word bit(std::size_t\
    \ i) { return Word{1}<<(i%64); }\n\npublic:\n    class Snapshot {\n        friend\
    \ DynamicRangePresenceBitmap;\n        std::size_t universe_;\n        std::vector<Word>\
    \ words_;\n        std::vector<std::size_t> before_;\n        Snapshot(std::size_t\
    \ u,std::vector<Word> words)\n            : universe_(u),words_(std::move(words)),before_(words_.size()+1)\
    \ {\n            for (std::size_t i = 0; i < words_.size(); ++i)\n           \
    \     before_[i+1] = before_[i]+std::popcount(words_[i]);\n        }\n       \
    \ std::size_t edge(std::size_t w) const { return w >= words_.size() ? universe_\
    \ : 64*w; }\n        std::optional<std::size_t> select(std::size_t k,bool present)\
    \ const {\n            const auto prefix = [&](std::size_t w) {\n            \
    \    return present ? before_[w] : edge(w)-before_[w];\n            };\n     \
    \       if (k >= prefix(words_.size())) return std::nullopt;\n            std::size_t\
    \ l = 0,r = words_.size();\n            while (r-l > 1) {\n                const\
    \ auto m = l+(r-l)/2;\n                if (prefix(m) <= k) l = m;\n          \
    \      else r = m;\n            }\n            auto w = present ? words_[l] :\
    \ (~words_[l] & mask(edge(l+1)-edge(l)));\n            for (k -= prefix(l); k;\
    \ --k) w &= w-1;\n            return 64*l+std::countr_zero(w);\n        }\n\n\
    \    public:\n        std::size_t universe() const { return universe_; }\n   \
    \     bool contains(std::size_t x) const { return x < universe_ && (words_[x/64]&bit(x));\
    \ }\n        std::size_t rank_present(std::size_t r) const {\n            if (r\
    \ > universe_) throw std::out_of_range(\"presence value range\");\n          \
    \  const auto i = r/64;\n            return before_[i] + (r%64 ? std::popcount(words_[i]&mask(r%64))\
    \ : 0);\n        }\n        std::size_t count_present(std::size_t l,std::size_t\
    \ r) const {\n            if (l > r) throw std::out_of_range(\"presence value\
    \ range\");\n            return rank_present(r)-rank_present(l);\n        }\n\
    \        std::size_t count_missing(std::size_t l,std::size_t r) const {\n    \
    \        return (r-l)-count_present(l,r);\n        }\n        std::optional<std::size_t>\
    \ kth_present(std::size_t k) const { return select(k,true); }\n        std::optional<std::size_t>\
    \ kth_missing(std::size_t k) const { return select(k,false); }\n        std::size_t\
    \ mex() const { return kth_missing(0).value_or(universe_); }\n    };\n\nprivate:\n\
    \    std::vector<Value> a_;\n    std::size_t universe_,width_,blocks_,words_,base_\
    \ = 1;\n    std::vector<std::map<std::size_t,std::size_t>> counts_;\n    std::vector<Word>\
    \ tree_;\n\n    bool tracked(Value x) const { return x >= 0 && std::uint64_t(x)\
    \ < universe_; }\n    std::size_t end(std::size_t b) const {\n        const auto\
    \ l = b*width_;\n        return l+std::min(width_,size()-l);\n    }\n    void\
    \ write_word(std::size_t block,std::size_t x,bool on) {\n        auto p = base_+block;\n\
    \        const auto w = x/64;\n        if (on) tree_[p*words_+w] |= bit(x);\n\
    \        else tree_[p*words_+w] &= ~bit(x);\n        while ((p /= 2) != 0) {\n\
    \            const auto updated = tree_[(2*p)*words_+w] | tree_[(2*p+1)*words_+w];\n\
    \            if (updated == tree_[p*words_+w]) break;\n            tree_[p*words_+w]\
    \ = updated;\n        }\n    }\n    struct Pieces { std::vector<std::size_t> tree_nodes,fringe;\
    \ };\n    Pieces partition(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"presence position range\");\n \
    \       Pieces p;\n        const auto scan = [&](std::size_t x,std::size_t y)\
    \ {\n            for (; x < y; ++x) if (tracked(a_[x])) p.fringe.push_back(std::size_t(a_[x]));\n\
    \        };\n        const auto a = l/width_+(l%width_ != 0), b = r == size()\
    \ ? blocks_ : r/width_;\n        if (a >= b) scan(l,r);\n        else {\n    \
    \        scan(l,a*width_);\n            scan(end(b-1),r);\n            for (auto\
    \ x = base_+a,y = base_+b; x < y; x /= 2,y /= 2) {\n                if (x%2) p.tree_nodes.push_back(x++);\n\
    \                if (y%2) p.tree_nodes.push_back(--y);\n            }\n      \
    \  }\n        return p;\n    }\n\npublic:\n    explicit DynamicRangePresenceBitmap(std::vector<Value>\
    \ values,std::size_t universe,\n                                        std::size_t\
    \ block_width = 256)\n        : a_(std::move(values)),universe_(universe),width_(block_width)\
    \ {\n        if (!width_) throw std::invalid_argument(\"presence block width\"\
    );\n        if (size() > std::numeric_limits<std::uint32_t>::max() ||\n      \
    \      universe_ > std::numeric_limits<std::uint32_t>::max())\n            throw\
    \ std::length_error(\"presence bitmap size\");\n        blocks_ = size()/width_\
    \ + (size()%width_ != 0);\n        words_ = universe_/64 + (universe_%64 != 0);\n\
    \        while (base_ < blocks_) {\n            if (base_ > std::numeric_limits<std::size_t>::max()/4)\n\
    \                throw std::length_error(\"presence bitmap tree\");\n        \
    \    base_ *= 2;\n        }\n        if (words_ && 2*base_ > tree_.max_size()/words_)\n\
    \            throw std::length_error(\"presence bitmap tree\");\n        tree_.resize(2*base_*words_);\n\
    \        counts_.resize(blocks_);\n        for (std::size_t i = 0; i < size();\
    \ ++i) if (tracked(a_[i])) {\n            const auto b=i/width_,x=std::size_t(a_[i]);\n\
    \            ++counts_[b][x];\n            tree_[(base_+b)*words_+x/64] |= bit(x);\n\
    \        }\n        for (auto i = base_; i > 1;) {\n            --i;\n       \
    \     for (std::size_t w = 0; w < words_; ++w)\n                tree_[i*words_+w]\
    \ = tree_[2*i*words_+w] | tree_[(2*i+1)*words_+w];\n        }\n    }\n\n    std::size_t\
    \ size() const { return a_.size(); }\n    std::size_t universe() const { return\
    \ universe_; }\n    Value get(std::size_t i) const { return a_.at(i); }\n    void\
    \ set(std::size_t i,Value value) {\n        auto& old = a_.at(i);\n        if\
    \ (old == value) return;\n        const auto b = i/width_;\n        auto& counts\
    \ = counts_[b];\n        if (tracked(value)) {\n            const auto x = std::size_t(value);\n\
    \            if (++counts[x] == 1) write_word(b,x,true);\n        }\n        if\
    \ (tracked(old)) {\n            const auto x = std::size_t(old);\n           \
    \ const auto it = counts.find(x);\n            if (--it->second == 0) { counts.erase(it);\
    \ write_word(b,x,false); }\n        }\n        old = value;\n    }\n\n    bool\
    \ contains(std::size_t l,std::size_t r,std::size_t x) const {\n        const auto\
    \ p = partition(l,r);\n        if (x >= universe_) return false;\n        for\
    \ (auto n : p.tree_nodes) if (tree_[n*words_+x/64]&bit(x)) return true;\n    \
    \    return std::find(p.fringe.begin(),p.fringe.end(),x) != p.fringe.end();\n\
    \    }\n    Snapshot snapshot(std::size_t l,std::size_t r) const {\n        const\
    \ auto p = partition(l,r);\n        std::vector<Word> w(words_);\n        for\
    \ (auto n : p.tree_nodes)\n            for (std::size_t j = 0; j < words_; ++j)\
    \ w[j] |= tree_[n*words_+j];\n        for (auto x : p.fringe) w[x/64] |= bit(x);\n\
    \        return Snapshot(universe_,std::move(w));\n    }\n    std::size_t mex(std::size_t\
    \ l,std::size_t r) const {\n        auto p = partition(l,r);\n        std::sort(p.fringe.begin(),p.fringe.end());\n\
    \        auto i = p.fringe.begin();\n        for (std::size_t w = 0; w < words_;\
    \ ++w) {\n            Word present = 0;\n            for (auto n : p.tree_nodes)\
    \ present |= tree_[n*words_+w];\n            while (i != p.fringe.end() && *i/64\
    \ == w) present |= bit(*i++);\n            const auto absent = ~present & mask(std::min(std::size_t{64},universe_-64*w));\n\
    \            if (absent) return 64*w+std::countr_zero(absent);\n        }\n  \
    \      return universe_;\n    }\n};\n\n}  // namespace eez::daily\n#line 2 \"\
    tests/daily_dynamic_range_presence_bitmap.cpp\"\n\n#line 4 \"tests/daily_dynamic_range_presence_bitmap.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_dynamic_range_presence_bitmap.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 9 \"tests/daily_dynamic_range_presence_bitmap.cpp\"\
    \n\nusing B = eez::daily::DynamicRangePresenceBitmap;\nusing V = B::Value;\n\n\
    static void check(const B& d,const std::vector<V>& a,std::size_t l,std::size_t\
    \ r,\n                  std::size_t from,std::size_t to,bool all) {\n    const\
    \ auto u = d.universe();\n    std::vector<bool> exists(u);\n    for (auto i =\
    \ l; i < r; ++i)\n        if (a[i] >= 0 && std::uint64_t(a[i]) < u) exists[a[i]]\
    \ = true;\n    std::vector<std::size_t> present,absent;\n    std::size_t expected\
    \ = 0;\n    for (std::size_t i = 0; i < u; ++i) {\n        if (exists[i]) {\n\
    \            present.push_back(i);\n            expected += from <= i && i < to;\n\
    \        } else absent.push_back(i);\n    }\n    const auto s = d.snapshot(l,r);\n\
    \    const auto mex = absent.empty() ? u : absent.front();\n    assert(d.mex(l,r)\
    \ == mex && s.mex() == mex);\n    assert(s.universe() == u && s.count_present(from,to)\
    \ == expected);\n    assert(s.count_missing(from,to) == to-from-expected);\n \
    \   if (all) {\n        for (std::size_t i = 0; i < u; ++i) assert(s.contains(i)\
    \ == exists[i] && d.contains(l,r,i) == exists[i]);\n        for (std::size_t i\
    \ = 0; i < present.size(); ++i) assert(s.kth_present(i) == present[i]);\n    \
    \    for (std::size_t i = 0; i < absent.size(); ++i) assert(s.kth_missing(i) ==\
    \ absent[i]);\n    } else {\n        if (!present.empty()) assert(s.kth_present(present.size()/2)\
    \ == present[present.size()/2]);\n        if (!absent.empty()) assert(s.kth_missing(absent.size()/2)\
    \ == absent[absent.size()/2]);\n    }\n    assert(!s.kth_present(present.size())\
    \ && !s.kth_missing(absent.size()));\n    assert(!d.contains(l,r,u) && !s.contains(u));\n\
    }\n\nint main() {\n    check(B({},0),{},0,0,0,0,true);\n    check(B({},65),{},0,0,0,65,true);\n\
    \    bool bad = false;\n    try { (void)B({},10,0); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    bad = false;\n    try { (void)B({},10).snapshot(0,1);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\n   \
    \ for (int code = 0; code < 243; ++code) {\n        int x = code;\n        std::vector<V>\
    \ a(5);\n        for (auto& k : a) { k = x%3 == 2 ? 64 : x%3; x /= 3; }\n    \
    \    for (std::size_t w = 1; w <= 6; ++w) {\n            B d(a,65,w);\n      \
    \      for (std::size_t l = 0; l <= a.size(); ++l)\n                for (auto\
    \ r = l; r <= a.size(); ++r) check(d,a,l,r,0,65,true);\n            for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n                const auto before = a[i];\n   \
    \             const auto snapshot = d.snapshot(0,a.size());\n                d.set(i,a[i]=-74);\n\
    \                for (std::size_t l = 0; l <= a.size(); ++l)\n               \
    \     for (auto r = l; r <= a.size(); ++r) check(d,a,l,r,1,65,true);\n       \
    \         assert(snapshot.contains(std::size_t(before)));\n                d.set(i,a[i]=before);\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(359203);\n    const\
    \ std::size_t universes[]{0,1,2,63,64,65,127,128,129,1000,4097};\n    for (int\
    \ t = 0; t < 330; ++t) {\n        const auto u = universes[t%11], n = 1+rng()%150;\n\
    \        const auto value = [&] { return rng()%7 == 0 ? std::numeric_limits<V>::max()\
    \ : V(rng()%(u+10))-5; };\n        std::vector<V> a(n);\n        for (auto& v\
    \ : a) v=value();\n        B d(a,u,t%5 ? 1+rng()%(n+9) : 256);\n        for (int\
    \ j = 0; j < 170; ++j) {\n            const auto i = rng()%n;\n            d.set(i,a[i]=value());\n\
    \            assert(d.get(i) == a[i]);\n            auto l = rng()%(n+1),r = rng()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            auto x = rng()%(u+1),y =\
    \ rng()%(u+1);\n            if (x > y) std::swap(x,y);\n            check(d,a,l,r,x,y,j%31==0);\n\
    \        }\n    }\n\n    B sample({2,0,2,2,1,1,2,5},9);\n    const std::vector<std::pair<std::size_t,V>>\
    \ edits{{3,3},{3,4},{5,3},{7,1000000000},{1,1}};\n    const std::vector<std::size_t>\
    \ expected{4,3,6,5,0};\n    for (std::size_t i = 0; i < edits.size(); ++i) {\n\
    \        sample.set(edits[i].first,edits[i].second);\n        assert(sample.mex(0,8)\
    \ == expected[i]);\n    }\n\n    constexpr std::size_t u=5001, n=150000;\n   \
    \ std::vector<V> a(n);\n    for (std::size_t i = 0; i < n; ++i) a[i] = i%u;\n\
    \    B b(a,u,127);\n    assert(b.mex(4000,4000+u) == u);\n    b.set(4001,-1);\n\
    \    assert(b.mex(4000,4000+u) == 4001);\n    const auto p = b.snapshot(4000,4000+u);\n\
    \    assert(p.count_missing(0,u) == 1 && p.kth_missing(0) == 4001 && p.kth_present(u-2)==u-1);\n\
    \    b.set(4001,4001);\n    assert(p.mex()==4001 && b.mex(4000,4000+u)==u);\n\
    }\n"
  code: "#include \"../daily/data-structure/DynamicRangePresenceBitmap.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n#include\
    \ <random>\n#include <vector>\n\nusing B = eez::daily::DynamicRangePresenceBitmap;\n\
    using V = B::Value;\n\nstatic void check(const B& d,const std::vector<V>& a,std::size_t\
    \ l,std::size_t r,\n                  std::size_t from,std::size_t to,bool all)\
    \ {\n    const auto u = d.universe();\n    std::vector<bool> exists(u);\n    for\
    \ (auto i = l; i < r; ++i)\n        if (a[i] >= 0 && std::uint64_t(a[i]) < u)\
    \ exists[a[i]] = true;\n    std::vector<std::size_t> present,absent;\n    std::size_t\
    \ expected = 0;\n    for (std::size_t i = 0; i < u; ++i) {\n        if (exists[i])\
    \ {\n            present.push_back(i);\n            expected += from <= i && i\
    \ < to;\n        } else absent.push_back(i);\n    }\n    const auto s = d.snapshot(l,r);\n\
    \    const auto mex = absent.empty() ? u : absent.front();\n    assert(d.mex(l,r)\
    \ == mex && s.mex() == mex);\n    assert(s.universe() == u && s.count_present(from,to)\
    \ == expected);\n    assert(s.count_missing(from,to) == to-from-expected);\n \
    \   if (all) {\n        for (std::size_t i = 0; i < u; ++i) assert(s.contains(i)\
    \ == exists[i] && d.contains(l,r,i) == exists[i]);\n        for (std::size_t i\
    \ = 0; i < present.size(); ++i) assert(s.kth_present(i) == present[i]);\n    \
    \    for (std::size_t i = 0; i < absent.size(); ++i) assert(s.kth_missing(i) ==\
    \ absent[i]);\n    } else {\n        if (!present.empty()) assert(s.kth_present(present.size()/2)\
    \ == present[present.size()/2]);\n        if (!absent.empty()) assert(s.kth_missing(absent.size()/2)\
    \ == absent[absent.size()/2]);\n    }\n    assert(!s.kth_present(present.size())\
    \ && !s.kth_missing(absent.size()));\n    assert(!d.contains(l,r,u) && !s.contains(u));\n\
    }\n\nint main() {\n    check(B({},0),{},0,0,0,0,true);\n    check(B({},65),{},0,0,0,65,true);\n\
    \    bool bad = false;\n    try { (void)B({},10,0); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    bad = false;\n    try { (void)B({},10).snapshot(0,1);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\n   \
    \ for (int code = 0; code < 243; ++code) {\n        int x = code;\n        std::vector<V>\
    \ a(5);\n        for (auto& k : a) { k = x%3 == 2 ? 64 : x%3; x /= 3; }\n    \
    \    for (std::size_t w = 1; w <= 6; ++w) {\n            B d(a,65,w);\n      \
    \      for (std::size_t l = 0; l <= a.size(); ++l)\n                for (auto\
    \ r = l; r <= a.size(); ++r) check(d,a,l,r,0,65,true);\n            for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n                const auto before = a[i];\n   \
    \             const auto snapshot = d.snapshot(0,a.size());\n                d.set(i,a[i]=-74);\n\
    \                for (std::size_t l = 0; l <= a.size(); ++l)\n               \
    \     for (auto r = l; r <= a.size(); ++r) check(d,a,l,r,1,65,true);\n       \
    \         assert(snapshot.contains(std::size_t(before)));\n                d.set(i,a[i]=before);\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(359203);\n    const\
    \ std::size_t universes[]{0,1,2,63,64,65,127,128,129,1000,4097};\n    for (int\
    \ t = 0; t < 330; ++t) {\n        const auto u = universes[t%11], n = 1+rng()%150;\n\
    \        const auto value = [&] { return rng()%7 == 0 ? std::numeric_limits<V>::max()\
    \ : V(rng()%(u+10))-5; };\n        std::vector<V> a(n);\n        for (auto& v\
    \ : a) v=value();\n        B d(a,u,t%5 ? 1+rng()%(n+9) : 256);\n        for (int\
    \ j = 0; j < 170; ++j) {\n            const auto i = rng()%n;\n            d.set(i,a[i]=value());\n\
    \            assert(d.get(i) == a[i]);\n            auto l = rng()%(n+1),r = rng()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            auto x = rng()%(u+1),y =\
    \ rng()%(u+1);\n            if (x > y) std::swap(x,y);\n            check(d,a,l,r,x,y,j%31==0);\n\
    \        }\n    }\n\n    B sample({2,0,2,2,1,1,2,5},9);\n    const std::vector<std::pair<std::size_t,V>>\
    \ edits{{3,3},{3,4},{5,3},{7,1000000000},{1,1}};\n    const std::vector<std::size_t>\
    \ expected{4,3,6,5,0};\n    for (std::size_t i = 0; i < edits.size(); ++i) {\n\
    \        sample.set(edits[i].first,edits[i].second);\n        assert(sample.mex(0,8)\
    \ == expected[i]);\n    }\n\n    constexpr std::size_t u=5001, n=150000;\n   \
    \ std::vector<V> a(n);\n    for (std::size_t i = 0; i < n; ++i) a[i] = i%u;\n\
    \    B b(a,u,127);\n    assert(b.mex(4000,4000+u) == u);\n    b.set(4001,-1);\n\
    \    assert(b.mex(4000,4000+u) == 4001);\n    const auto p = b.snapshot(4000,4000+u);\n\
    \    assert(p.count_missing(0,u) == 1 && p.kth_missing(0) == 4001 && p.kth_present(u-2)==u-1);\n\
    \    b.set(4001,4001);\n    assert(p.mex()==4001 && b.mex(4000,4000+u)==u);\n\
    }\n"
  dependsOn:
  - daily/data-structure/DynamicRangePresenceBitmap.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_range_presence_bitmap.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_range_presence_bitmap.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_range_presence_bitmap.cpp
- /library/tests/daily_dynamic_range_presence_bitmap.cpp.html
title: tests/daily_dynamic_range_presence_bitmap.cpp
---
