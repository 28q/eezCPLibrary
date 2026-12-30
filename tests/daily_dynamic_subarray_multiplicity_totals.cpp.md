---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u5168\u9023\u7D9A\u533A\u9593\u306E\
      \u51FA\u73FE\u983B\u5EA6\u5225\u7A2E\u985E\u6570\u306E\u7DCF\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <initializer_list>\n#include <iterator>\n#include <limits>\n#include\
    \ <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayMultiplicityTotals {\npublic:\n\
    \    using Key = std::int64_t;\n    using Count = std::uint64_t;\n\nprivate:\n\
    \    using Positions = std::set<std::size_t>;\n    struct Group {\n        Positions\
    \ positions;\n        std::vector<Count> totals;\n        explicit Group(std::size_t\
    \ k) : totals(k) {}\n    };\n    std::vector<Key> values_;\n    std::size_t k_;\n\
    \    std::map<Key,Group> groups_;\n    std::vector<Count> totals_,before_,after_;\n\
    \n    static std::size_t check_size(std::size_t n,std::size_t k) {\n        if\
    \ (!k) throw std::invalid_argument(\"subarray multiplicity limit\");\n       \
    \ constexpr auto max = std::numeric_limits<Count>::max();\n        if (n > max-2\
    \ || n == std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    subarray multiplicity size\");\n        std::array<Count,3> factors{Count(n),Count(n)+1,Count(n)+2};\n\
    \        for (Count d : {Count{2},Count{3}}) {\n            for (auto& x : factors)\
    \ if (x%d == 0) { x /= d; break; }\n        }\n        Count size = 1;\n     \
    \   for (auto x : factors) {\n            if (x && size > max/x) throw std::length_error(\"\
    subarray multiplicity total\");\n            size *= x;\n        }\n        return\
    \ k;\n    }\n    void validate(std::size_t t,bool exact) const {\n        if (t\
    \ == 0 || t > k_ || (exact && t == k_))\n            throw std::out_of_range(\"\
    subarray multiplicity threshold\");\n    }\n    void anchor(const Positions& a,Positions::const_iterator\
    \ i,std::vector<Count>& sums) const {\n        const auto previous = i == a.begin()\
    \ ? 0 : *std::prev(i);\n        const Count left_choices = *i-previous;\n    \
    \    for (std::size_t t = 0; t < k_ && i != a.end(); ++t,++i)\n            sums[t]\
    \ += left_choices*(size()+1-*i);\n    }\n    void neighborhood(const Positions&\
    \ a,std::size_t p,std::vector<Count>& out) const {\n        std::fill(out.begin(),out.end(),0);\n\
    \        auto begin = a.lower_bound(p), end = a.upper_bound(p);\n        // The\
    \ first successor is affected because its preceding occurrence may change.\n \
    \       if (end != a.end()) ++end;\n        for (std::size_t t = 1; t < k_ &&\
    \ begin != a.begin(); ++t) --begin;\n        for (auto i = begin; i != end; ++i)\
    \ anchor(a,i,out);\n    }\n    void apply(Group& g) {\n        for (std::size_t\
    \ t = 0; t < k_; ++t) {\n            // Modulo arithmetic also permits the transient\
    \ state while moving an occurrence.\n            const auto d = after_[t]-before_[t];\n\
    \            g.totals[t] += d;\n            totals_[t] += d;\n        }\n    }\n\
    \    void insert(Key x,std::size_t p) {\n        auto [it,created] = groups_.try_emplace(x,k_);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        try { g.positions.insert(p); }\n        catch (...) { if (created) groups_.erase(it);\
    \ throw; }\n        neighborhood(g.positions,p,after_);\n        apply(g);\n \
    \   }\n    void remove(Key x,std::size_t p) {\n        const auto it = groups_.find(x);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        g.positions.erase(p);\n        neighborhood(g.positions,p,after_);\n\
    \        apply(g);\n        if (g.positions.empty()) groups_.erase(it);\n    }\n\
    \npublic:\n    explicit DynamicSubarrayMultiplicityTotals(std::vector<Key> values,std::size_t\
    \ max_threshold = 2)\n        : values_(std::move(values)),k_(check_size(values_.size(),max_threshold)),\n\
    \          totals_(k_),before_(k_),after_(k_) {\n        for (std::size_t i =\
    \ 0; i < size(); ++i)\n            groups_.try_emplace(values_[i],k_).first->second.positions.insert(i+1);\n\
    \        for (auto& [_,g] : groups_) {\n            for (auto i = g.positions.begin();\
    \ i != g.positions.end(); ++i) anchor(g.positions,i,g.totals);\n            for\
    \ (std::size_t t = 0; t < k_; ++t) totals_[t] += g.totals[t];\n        }\n   \
    \ }\n    std::size_t size() const { return values_.size(); }\n    std::size_t\
    \ max_threshold() const { return k_; }\n    Key get(std::size_t i) const { return\
    \ values_.at(i); }\n\n    void set(std::size_t i,Key key) {\n        auto& old\
    \ = values_.at(i);\n        if (old == key) return;\n        insert(key,i+1);\n\
    \        remove(old,i+1);\n        old = key;\n    }\n    Count at_least(std::size_t\
    \ t) const {\n        validate(t,false);\n        return totals_[t-1];\n    }\n\
    \    Count at_least(Key key,std::size_t t) const {\n        validate(t,false);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1];\n    }\n    Count exactly(std::size_t t) const\
    \ {\n        validate(t,true);\n        return totals_[t-1]-totals_[t];\n    }\n\
    \    Count exactly(Key key,std::size_t t) const {\n        validate(t,true);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1]-it->second.totals[t];\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 2 \"tests/daily_dynamic_subarray_multiplicity_totals.cpp\"\
    \n\n#line 4 \"tests/daily_dynamic_subarray_multiplicity_totals.cpp\"\n#include\
    \ <cassert>\n#line 7 \"tests/daily_dynamic_subarray_multiplicity_totals.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 11 \"tests/daily_dynamic_subarray_multiplicity_totals.cpp\"\
    \n\nusing T = eez::daily::DynamicSubarrayMultiplicityTotals;\nusing V = T::Key;\n\
    using U = T::Count;\nconstexpr auto low = std::numeric_limits<V>::min(), high\
    \ = std::numeric_limits<V>::max();\n\nstatic void check(const T& d,const std::vector<V>&\
    \ a) {\n    const auto k = d.max_threshold();\n    std::map<V,std::vector<U>>\
    \ counts;\n    std::vector<U> global(k);\n    assert(d.size() == a.size());\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) assert(d.get(i) == a[i]);\n  \
    \  for (std::size_t l = 0; l < a.size(); ++l) {\n        std::map<V,std::size_t>\
    \ f;\n        for (auto r = l; r < a.size(); ++r) {\n            ++f[a[r]];\n\
    \            for (auto [x,m] : f) {\n                auto& stats = counts.try_emplace(x,k).first->second;\n\
    \                ++stats[std::min(m,k)-1];\n                ++global[std::min(m,k)-1];\n\
    \            }\n        }\n    }\n    for (auto [x,v] : counts) {\n        for\
    \ (std::size_t t = 1; t <= k; ++t) {\n            const auto at_least = std::accumulate(v.begin()+t-1,v.end(),U{0});\n\
    \            assert(d.at_least(x,t) == at_least);\n            if (t < k) assert(d.exactly(x,t)\
    \ == v[t-1]);\n        }\n    }\n    for (std::size_t t = 1; t <= k; ++t) {\n\
    \        assert(d.at_least(t) == std::accumulate(global.begin()+t-1,global.end(),U{0}));\n\
    \        assert(d.at_least(811,t) == 0);  // excluded key\n        if (t < k)\
    \ assert(d.exactly(t) == global[t-1] && d.exactly(811,t) == 0);\n    }\n}\nint\
    \ main() {\n    check(T({}),{});\n    bool bad = false;\n    try { (void)T({}).exactly(2);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)T({},0); } catch (const std::invalid_argument&) {\
    \ bad = true; }\n    assert(bad);\n    const V all[] = {low,0,high};\n    for\
    \ (int code = 0; code < 729; ++code) {\n        int x = code;\n        std::vector<V>\
    \ a(6);\n        for (auto& v : a) { v = all[x%3]; x /= 3; }\n        for (std::size_t\
    \ k = 1; k <= 7; ++k) {\n            T t(a,k);\n            check(t,a);\n    \
    \        for (std::size_t i = 0; i < a.size(); ++i)\n                for (auto\
    \ x : all) {\n                    const auto old = a[i];\n                   \
    \ t.set(i,a[i]=x);\n                    check(t,a);\n                    t.set(i,a[i]=old);\n\
    \                }\n        }\n    }\n    std::mt19937 rng(45032);\n    const\
    \ V pool[] = {low,low+1,-2,-1,0,0,0,1,2,3,high-1,high};\n    for (int t = 0; t\
    \ < 330; ++t) {\n        const auto n = 1+rng()%27;\n        std::vector<V> a(n);\n\
    \        for (auto& v : a) v = pool[rng()%12];\n        T d(a,1+rng()%11);\n \
    \       for (int s = 0; s < 100; ++s) {\n            const auto i = rng()%n;\n\
    \            d.set(i,a[i]=pool[rng()%12]);\n            check(d,a);\n        }\n\
    \    }\n    assert(T({1,2,2}).at_least(1) == 8);\n    assert(T({5,4,2,2,3,2,4,4,1}).at_least(1)\
    \ == 111);\n    constexpr std::size_t n = 200000;\n    std::vector<V> a(n,0);\n\
    \    T z(a,12);\n    for (std::size_t t = 1; t <= 12; ++t) {\n        const U\
    \ m = n-t+1;\n        assert(z.at_least(t) == m*(m+1)/2);\n        if (t < 12)\
    \ assert(z.exactly(t) == m);\n    }\n    z.set(0,1);\n    z.set(n-1,1);\n    for\
    \ (std::size_t t = 1; t <= 12; ++t) {\n        const U m = n-t-1;\n        assert(z.at_least(0,t)\
    \ == m*(m+1)/2+2*m+1);\n        assert(z.at_least(1,t) == (t == 1 ? 2*n-1 : t\
    \ == 2 ? 1 : 0));\n    }\n}\n"
  code: "#include \"../daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <stdexcept>\n#include <vector>\n\
    \nusing T = eez::daily::DynamicSubarrayMultiplicityTotals;\nusing V = T::Key;\n\
    using U = T::Count;\nconstexpr auto low = std::numeric_limits<V>::min(), high\
    \ = std::numeric_limits<V>::max();\n\nstatic void check(const T& d,const std::vector<V>&\
    \ a) {\n    const auto k = d.max_threshold();\n    std::map<V,std::vector<U>>\
    \ counts;\n    std::vector<U> global(k);\n    assert(d.size() == a.size());\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) assert(d.get(i) == a[i]);\n  \
    \  for (std::size_t l = 0; l < a.size(); ++l) {\n        std::map<V,std::size_t>\
    \ f;\n        for (auto r = l; r < a.size(); ++r) {\n            ++f[a[r]];\n\
    \            for (auto [x,m] : f) {\n                auto& stats = counts.try_emplace(x,k).first->second;\n\
    \                ++stats[std::min(m,k)-1];\n                ++global[std::min(m,k)-1];\n\
    \            }\n        }\n    }\n    for (auto [x,v] : counts) {\n        for\
    \ (std::size_t t = 1; t <= k; ++t) {\n            const auto at_least = std::accumulate(v.begin()+t-1,v.end(),U{0});\n\
    \            assert(d.at_least(x,t) == at_least);\n            if (t < k) assert(d.exactly(x,t)\
    \ == v[t-1]);\n        }\n    }\n    for (std::size_t t = 1; t <= k; ++t) {\n\
    \        assert(d.at_least(t) == std::accumulate(global.begin()+t-1,global.end(),U{0}));\n\
    \        assert(d.at_least(811,t) == 0);  // excluded key\n        if (t < k)\
    \ assert(d.exactly(t) == global[t-1] && d.exactly(811,t) == 0);\n    }\n}\nint\
    \ main() {\n    check(T({}),{});\n    bool bad = false;\n    try { (void)T({}).exactly(2);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)T({},0); } catch (const std::invalid_argument&) {\
    \ bad = true; }\n    assert(bad);\n    const V all[] = {low,0,high};\n    for\
    \ (int code = 0; code < 729; ++code) {\n        int x = code;\n        std::vector<V>\
    \ a(6);\n        for (auto& v : a) { v = all[x%3]; x /= 3; }\n        for (std::size_t\
    \ k = 1; k <= 7; ++k) {\n            T t(a,k);\n            check(t,a);\n    \
    \        for (std::size_t i = 0; i < a.size(); ++i)\n                for (auto\
    \ x : all) {\n                    const auto old = a[i];\n                   \
    \ t.set(i,a[i]=x);\n                    check(t,a);\n                    t.set(i,a[i]=old);\n\
    \                }\n        }\n    }\n    std::mt19937 rng(45032);\n    const\
    \ V pool[] = {low,low+1,-2,-1,0,0,0,1,2,3,high-1,high};\n    for (int t = 0; t\
    \ < 330; ++t) {\n        const auto n = 1+rng()%27;\n        std::vector<V> a(n);\n\
    \        for (auto& v : a) v = pool[rng()%12];\n        T d(a,1+rng()%11);\n \
    \       for (int s = 0; s < 100; ++s) {\n            const auto i = rng()%n;\n\
    \            d.set(i,a[i]=pool[rng()%12]);\n            check(d,a);\n        }\n\
    \    }\n    assert(T({1,2,2}).at_least(1) == 8);\n    assert(T({5,4,2,2,3,2,4,4,1}).at_least(1)\
    \ == 111);\n    constexpr std::size_t n = 200000;\n    std::vector<V> a(n,0);\n\
    \    T z(a,12);\n    for (std::size_t t = 1; t <= 12; ++t) {\n        const U\
    \ m = n-t+1;\n        assert(z.at_least(t) == m*(m+1)/2);\n        if (t < 12)\
    \ assert(z.exactly(t) == m);\n    }\n    z.set(0,1);\n    z.set(n-1,1);\n    for\
    \ (std::size_t t = 1; t <= 12; ++t) {\n        const U m = n-t-1;\n        assert(z.at_least(0,t)\
    \ == m*(m+1)/2+2*m+1);\n        assert(z.at_least(1,t) == (t == 1 ? 2*n-1 : t\
    \ == 2 ? 1 : 0));\n    }\n}\n"
  dependsOn:
  - daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_subarray_multiplicity_totals.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_subarray_multiplicity_totals.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_subarray_multiplicity_totals.cpp
- /library/tests/daily_dynamic_subarray_multiplicity_totals.cpp.html
title: tests/daily_dynamic_subarray_multiplicity_totals.cpp
---
