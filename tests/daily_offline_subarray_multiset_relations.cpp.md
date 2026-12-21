---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OfflineSubarrayMultisetRelations.hpp
    title: "\u4E8C\u3064\u306E\u533A\u9593\u306E\u96C6\u5408\u30FB\u591A\u91CD\u96C6\
      \u5408\u3092\u53B3\u5BC6\u306B\u6BD4\u8F03\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OfflineSubarrayMultisetRelations.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayMultisetRelations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct SubarrayMultisetQuery { std::size_t a_left,a_right,b_left,b_right; };\n\
    struct SubarrayMultisetMismatch {\n    std::int64_t key;\n    std::size_t a_count,b_count;\n\
    \    friend bool operator==(const SubarrayMultisetMismatch&,const SubarrayMultisetMismatch&)\
    \ = default;\n};\nstruct SubarrayMultisetRelation {\n    std::size_t a_size,b_size,a_distinct,b_distinct,multiset_intersection,set_intersection;\n\
    \    std::optional<SubarrayMultisetMismatch> first_multiplicity_difference,first_presence_difference;\n\
    \    std::size_t multiset_union() const { return a_size+b_size-multiset_intersection;\
    \ }\n    std::size_t set_union() const { return a_distinct+b_distinct-set_intersection;\
    \ }\n    bool a_submultiset() const { return a_size == multiset_intersection;\
    \ }\n    bool b_submultiset() const { return b_size == multiset_intersection;\
    \ }\n    bool a_subset() const { return a_distinct == set_intersection; }\n  \
    \  bool b_subset() const { return b_distinct == set_intersection; }\n    bool\
    \ same_multiset() const { return !first_multiplicity_difference; }\n    bool same_set()\
    \ const { return !first_presence_difference; }\n    friend bool operator==(const\
    \ SubarrayMultisetRelation&,const SubarrayMultisetRelation&) = default;\n};\n\n\
    namespace subarray_multiset_detail {\nclass MinBitset {\n    std::vector<std::vector<std::uint64_t>>\
    \ layers_;\npublic:\n    explicit MinBitset(std::size_t n) {\n        if (n ==\
    \ 0) return;\n        do {\n            n = n/64 + (n%64 != 0);\n            layers_.emplace_back(n);\n\
    \        } while (n > 1);\n    }\n    void set(std::size_t i,bool flag) {\n  \
    \      for (auto& a : layers_) {\n            const auto bit = std::uint64_t{1}<<(i%64);\n\
    \            i /= 64;\n            auto& word = a[i];\n            const bool\
    \ old = word != 0;\n            if (flag) word |= bit;\n            else word\
    \ &= ~bit;\n            flag = word != 0;\n            if (flag == old) return;\n\
    \        }\n    }\n    std::optional<std::size_t> first() const {\n        if\
    \ (layers_.empty() || layers_.back()[0] == 0) return std::nullopt;\n        std::size_t\
    \ i = 0;\n        for (auto t = layers_.size(); t--;) i = 64*i+std::countr_zero(layers_[t][i]);\n\
    \        return i;\n    }\n};\n}  // namespace subarray_multiset_detail\n\ninline\
    \ std::vector<SubarrayMultisetRelation> offline_subarray_multiset_relations(\n\
    \    std::span<const std::int64_t> a,std::span<const std::int64_t> b,\n    std::span<const\
    \ SubarrayMultisetQuery> queries,std::size_t block_width = 0) {\n    if (a.size()\
    \ > std::numeric_limits<std::uint32_t>::max() ||\n        b.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n        a.size() > std::numeric_limits<std::size_t>::max()-b.size())\n \
    \       throw std::length_error(\"subarray multiset size\");\n    for (auto [l,r,x,y]\
    \ : queries)\n        if (l > r || r > a.size() || x > y || y > b.size())\n  \
    \          throw std::out_of_range(\"subarray multiset range\");\n    if (queries.empty())\
    \ return {};\n    if (!block_width) {\n        const auto q = std::sqrt(std::sqrt(static_cast<long\
    \ double>(queries.size())));\n        block_width = std::max(std::size_t{1},std::size_t(std::max(a.size(),b.size())/q));\n\
    \    }\n\n    using Key = std::int64_t;\n    std::vector<Key> keys(a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    const auto\
    \ encode = [&](std::span<const Key> v) {\n        std::vector<std::size_t> out;\n\
    \        out.reserve(v.size());\n        for (const auto x : v)\n            out.push_back(std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin()));\n\
    \        return out;\n    };\n    const std::array<std::vector<std::size_t>,2>\
    \ codes{encode(a),encode(b)};\n    struct Event { std::array<std::size_t,4> order;\
    \ std::size_t id; };\n    std::vector<Event> order;\n    order.reserve(queries.size());\n\
    \    for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto [l,r,x,y]\
    \ = queries[i];\n        order.push_back({{l/block_width,r/block_width,x/block_width,y},i});\n\
    \    }\n    std::sort(order.begin(),order.end(),[](const Event& x,const Event&\
    \ y) {\n        bool reverse = false;\n        for (std::size_t d = 0; d < x.order.size();\
    \ ++d) {\n            if (x.order[d] != y.order[d]) return reverse ? x.order[d]\
    \ > y.order[d] : x.order[d] < y.order[d];\n            reverse ^= (x.order[d]%2\
    \ != 0);\n        }\n        return x.id < y.id;\n    });\n\n    std::vector<std::array<std::size_t,2>>\
    \ count(keys.size());\n    std::array<std::size_t,2> distinct{};\n    std::size_t\
    \ common = 0,shared = 0;\n    subarray_multiset_detail::MinBitset multiplicity(keys.size()),presence(keys.size());\n\
    \    const auto bump = [&](std::size_t side,std::size_t i,bool insert) {\n   \
    \     const auto code = codes[side][i];\n        auto& f = count[code];\n    \
    \    auto& own = f[side];\n        const auto old = own,other = f[1-side];\n \
    \       if (insert) ++own; else --own;\n        common += std::min(own,other)-std::min(old,other);\n\
    \        if (old == 0 || own == 0) {\n            const auto d = std::size_t(own\
    \ != 0)-std::size_t(old != 0);\n            distinct[side] += d;\n           \
    \ if (other) shared += d;\n            presence.set(code,(own != 0) != (other\
    \ != 0));\n        }\n        if ((old == other) != (own == other)) multiplicity.set(code,own\
    \ != other);\n    };\n    std::array<std::size_t,2> l{},r{};\n    const auto move\
    \ = [&](std::size_t side,std::size_t x,std::size_t y) {\n        while (l[side]\
    \ > x) bump(side,--l[side],true);\n        while (r[side] < y) bump(side,r[side]++,true);\n\
    \        while (l[side] < x) bump(side,l[side]++,false);\n        while (r[side]\
    \ > y) bump(side,--r[side],false);\n    };\n    const auto witness = [&](const\
    \ auto& bits) -> std::optional<SubarrayMultisetMismatch> {\n        if (const\
    \ auto i = bits.first()) return SubarrayMultisetMismatch{keys[*i],count[*i][0],count[*i][1]};\n\
    \        return std::nullopt;\n    };\n    std::vector<SubarrayMultisetRelation>\
    \ out(queries.size());\n    for (const auto& e : order) {\n        const auto\
    \ [x,y,z,w] = queries[e.id];\n        move(0,x,y);\n        move(1,z,w);\n   \
    \     out[e.id] = {y-x,w-z,distinct[0],distinct[1],common,shared,witness(multiplicity),witness(presence)};\n\
    \    }\n    return out;\n}\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_offline_subarray_multiset_relations.cpp\"\
    \n\n#line 4 \"tests/daily_offline_subarray_multiset_relations.cpp\"\n#include\
    \ <cassert>\n#line 6 \"tests/daily_offline_subarray_multiset_relations.cpp\"\n\
    #include <map>\n#include <numeric>\n#include <random>\n#line 11 \"tests/daily_offline_subarray_multiset_relations.cpp\"\
    \n\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<I>;\n\
    \nstatic SubarrayMultisetRelation flat(const V& a,const V& b,SubarrayMultisetQuery\
    \ q) {\n    std::map<I,std::pair<std::size_t,std::size_t>> f;\n    for (auto i\
    \ = q.a_left; i < q.a_right; ++i) ++f[a[i]].first;\n    for (auto i = q.b_left;\
    \ i < q.b_right; ++i) ++f[b[i]].second;\n    SubarrayMultisetRelation s{q.a_right-q.a_left,q.b_right-q.b_left,0,0,0,0,{},{}};\n\
    \    for (const auto& [x,c] : f) {\n        const auto [n,m] = c;\n        s.a_distinct\
    \ += n != 0;\n        s.b_distinct += m != 0;\n        s.multiset_intersection\
    \ += std::min(n,m);\n        s.set_intersection += n && m;\n        if (!s.first_multiplicity_difference\
    \ && n != m) s.first_multiplicity_difference = {x,n,m};\n        if (!s.first_presence_difference\
    \ && (!n || !m)) s.first_presence_difference = {x,n,m};\n    }\n    return s;\n\
    }\nstatic void check(const V& a,const V& b,const std::vector<SubarrayMultisetQuery>&\
    \ q,std::size_t width=0) {\n    const auto s = offline_subarray_multiset_relations(a,b,q,width);\n\
    \    assert(s.size() == q.size());\n    for (std::size_t i = 0; i < s.size();\
    \ ++i) {\n        const auto x = flat(a,b,q[i]);\n        assert(s[i] == x);\n\
    \        assert(s[i].same_set() == (!x.first_presence_difference));\n        assert(s[i].same_multiset()\
    \ == (!x.first_multiplicity_difference));\n        assert(s[i].multiset_union()\
    \ == x.a_size+x.b_size-x.multiset_intersection);\n        assert(s[i].set_union()\
    \ == x.a_distinct+x.b_distinct-x.set_intersection);\n        assert(s[i].a_subset()\
    \ == (x.set_intersection == x.a_distinct));\n        assert(s[i].b_subset() ==\
    \ (x.set_intersection == x.b_distinct));\n        assert(s[i].a_submultiset()\
    \ == (x.multiset_intersection == x.a_size));\n        assert(s[i].b_submultiset()\
    \ == (x.multiset_intersection == x.b_size));\n    }\n}\n\nint main() {\n    check({},\
    \ {}, {{0,0,0,0}});\n    bool bad = false;\n    try { (void)offline_subarray_multiset_relations({},\
    \ {}, std::vector<SubarrayMultisetQuery>{{0,1,0,0}}); }\n    catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    std::vector<SubarrayMultisetQuery> q;\n\
    \    for (std::size_t x = 0; x <= 3; ++x) for (auto y = x; y <= 3; ++y)\n    \
    \    for (std::size_t a = 0; a <= 3; ++a) for (auto b = a; b <= 3; ++b) q.push_back({x,y,a,b});\n\
    \    const auto get = [](int x) {\n        V a(3);\n        for (auto& v : a)\
    \ { v = x%3; x /= 3; }\n        return a;\n    };\n    for (int x = 0; x < 27;\
    \ ++x) for (int y = 0; y < 27; ++y)\n        check(get(x),get(y),q,(x+y)%5);\n\
    \n    constexpr auto max = std::numeric_limits<I>::max(), min = std::numeric_limits<I>::min();\n\
    \    const I vals[] = {min,min+1,-2,-1,0,0,1,2,max-1,max};\n    std::mt19937_64\
    \ rng(501144);\n    for (int t = 0; t < 740; ++t) {\n        V a(rng()%93),b(rng()%93);\n\
    \        for (auto& v : a) v = t%2 ? vals[rng()%10] : I(rng());\n        for (auto&\
    \ v : b) v = t%2 ? vals[rng()%10] : I(rng());\n        q.clear();\n        for\
    \ (int i = 0; i < 200; ++i) {\n            auto x = rng()%(a.size()+1),y = rng()%(a.size()+1);\n\
    \            auto l = rng()%(b.size()+1),r = rng()%(b.size()+1);\n           \
    \ if (x > y) std::swap(x,y);\n            if (l > r) std::swap(l,r);\n       \
    \     q.push_back({x,y,l,r});\n        }\n        check(a,b,q,t%3 ? 0 : 1+rng()%112);\n\
    \    }\n\n    const auto sample = [](const V& a,const V& b,const std::vector<SubarrayMultisetQuery>&\
    \ q,\n                           const std::vector<bool>& expect) {\n        const\
    \ auto ans = offline_subarray_multiset_relations(a,b,q);\n        for (std::size_t\
    \ i = 0; i < expect.size(); ++i) assert(ans[i].same_multiset() == expect[i]);\n\
    \    };\n    sample({1,2,3,2,4},{2,3,1,4,2},{{0,3,0,3},{0,2,2,5},{0,4,1,5},{0,5,0,5}},\n\
    \           {true,false,false,true});\n    sample({4,4,4,4},{4,4,4,4},{{0,2,1,3},{2,3,0,1},{0,3,0,4},{0,4,1,3}},\n\
    \           {true,true,false,false});\n\n    constexpr std::size_t n = 100000;\n\
    \    V a(n),b(n);\n    std::iota(a.begin(),a.end(),0);\n    std::iota(b.rbegin(),b.rend(),0);\n\
    \    q.clear();\n    for (std::size_t i = 0; i < 5100; ++i) q.push_back({i,60000,n-60000,n-i});\n\
    \    const auto s = offline_subarray_multiset_relations(a,b,q);\n    for (std::size_t\
    \ i = 0; i < s.size(); ++i) {\n        assert(s[i].same_multiset() && s[i].same_set()\
    \ && s[i].set_union() == 60000-i);\n    }\n    const auto diff = offline_subarray_multiset_relations(a,b,std::vector<SubarrayMultisetQuery>{{99999,n,100,100}});\n\
    \    assert((diff[0].first_presence_difference == SubarrayMultisetMismatch{99999,1,0}));\n\
    }\n"
  code: "#include \"../daily/algorithm/OfflineSubarrayMultisetRelations.hpp\"\n\n\
    #include <algorithm>\n#include <cassert>\n#include <limits>\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <stdexcept>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<I>;\n\
    \nstatic SubarrayMultisetRelation flat(const V& a,const V& b,SubarrayMultisetQuery\
    \ q) {\n    std::map<I,std::pair<std::size_t,std::size_t>> f;\n    for (auto i\
    \ = q.a_left; i < q.a_right; ++i) ++f[a[i]].first;\n    for (auto i = q.b_left;\
    \ i < q.b_right; ++i) ++f[b[i]].second;\n    SubarrayMultisetRelation s{q.a_right-q.a_left,q.b_right-q.b_left,0,0,0,0,{},{}};\n\
    \    for (const auto& [x,c] : f) {\n        const auto [n,m] = c;\n        s.a_distinct\
    \ += n != 0;\n        s.b_distinct += m != 0;\n        s.multiset_intersection\
    \ += std::min(n,m);\n        s.set_intersection += n && m;\n        if (!s.first_multiplicity_difference\
    \ && n != m) s.first_multiplicity_difference = {x,n,m};\n        if (!s.first_presence_difference\
    \ && (!n || !m)) s.first_presence_difference = {x,n,m};\n    }\n    return s;\n\
    }\nstatic void check(const V& a,const V& b,const std::vector<SubarrayMultisetQuery>&\
    \ q,std::size_t width=0) {\n    const auto s = offline_subarray_multiset_relations(a,b,q,width);\n\
    \    assert(s.size() == q.size());\n    for (std::size_t i = 0; i < s.size();\
    \ ++i) {\n        const auto x = flat(a,b,q[i]);\n        assert(s[i] == x);\n\
    \        assert(s[i].same_set() == (!x.first_presence_difference));\n        assert(s[i].same_multiset()\
    \ == (!x.first_multiplicity_difference));\n        assert(s[i].multiset_union()\
    \ == x.a_size+x.b_size-x.multiset_intersection);\n        assert(s[i].set_union()\
    \ == x.a_distinct+x.b_distinct-x.set_intersection);\n        assert(s[i].a_subset()\
    \ == (x.set_intersection == x.a_distinct));\n        assert(s[i].b_subset() ==\
    \ (x.set_intersection == x.b_distinct));\n        assert(s[i].a_submultiset()\
    \ == (x.multiset_intersection == x.a_size));\n        assert(s[i].b_submultiset()\
    \ == (x.multiset_intersection == x.b_size));\n    }\n}\n\nint main() {\n    check({},\
    \ {}, {{0,0,0,0}});\n    bool bad = false;\n    try { (void)offline_subarray_multiset_relations({},\
    \ {}, std::vector<SubarrayMultisetQuery>{{0,1,0,0}}); }\n    catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    std::vector<SubarrayMultisetQuery> q;\n\
    \    for (std::size_t x = 0; x <= 3; ++x) for (auto y = x; y <= 3; ++y)\n    \
    \    for (std::size_t a = 0; a <= 3; ++a) for (auto b = a; b <= 3; ++b) q.push_back({x,y,a,b});\n\
    \    const auto get = [](int x) {\n        V a(3);\n        for (auto& v : a)\
    \ { v = x%3; x /= 3; }\n        return a;\n    };\n    for (int x = 0; x < 27;\
    \ ++x) for (int y = 0; y < 27; ++y)\n        check(get(x),get(y),q,(x+y)%5);\n\
    \n    constexpr auto max = std::numeric_limits<I>::max(), min = std::numeric_limits<I>::min();\n\
    \    const I vals[] = {min,min+1,-2,-1,0,0,1,2,max-1,max};\n    std::mt19937_64\
    \ rng(501144);\n    for (int t = 0; t < 740; ++t) {\n        V a(rng()%93),b(rng()%93);\n\
    \        for (auto& v : a) v = t%2 ? vals[rng()%10] : I(rng());\n        for (auto&\
    \ v : b) v = t%2 ? vals[rng()%10] : I(rng());\n        q.clear();\n        for\
    \ (int i = 0; i < 200; ++i) {\n            auto x = rng()%(a.size()+1),y = rng()%(a.size()+1);\n\
    \            auto l = rng()%(b.size()+1),r = rng()%(b.size()+1);\n           \
    \ if (x > y) std::swap(x,y);\n            if (l > r) std::swap(l,r);\n       \
    \     q.push_back({x,y,l,r});\n        }\n        check(a,b,q,t%3 ? 0 : 1+rng()%112);\n\
    \    }\n\n    const auto sample = [](const V& a,const V& b,const std::vector<SubarrayMultisetQuery>&\
    \ q,\n                           const std::vector<bool>& expect) {\n        const\
    \ auto ans = offline_subarray_multiset_relations(a,b,q);\n        for (std::size_t\
    \ i = 0; i < expect.size(); ++i) assert(ans[i].same_multiset() == expect[i]);\n\
    \    };\n    sample({1,2,3,2,4},{2,3,1,4,2},{{0,3,0,3},{0,2,2,5},{0,4,1,5},{0,5,0,5}},\n\
    \           {true,false,false,true});\n    sample({4,4,4,4},{4,4,4,4},{{0,2,1,3},{2,3,0,1},{0,3,0,4},{0,4,1,3}},\n\
    \           {true,true,false,false});\n\n    constexpr std::size_t n = 100000;\n\
    \    V a(n),b(n);\n    std::iota(a.begin(),a.end(),0);\n    std::iota(b.rbegin(),b.rend(),0);\n\
    \    q.clear();\n    for (std::size_t i = 0; i < 5100; ++i) q.push_back({i,60000,n-60000,n-i});\n\
    \    const auto s = offline_subarray_multiset_relations(a,b,q);\n    for (std::size_t\
    \ i = 0; i < s.size(); ++i) {\n        assert(s[i].same_multiset() && s[i].same_set()\
    \ && s[i].set_union() == 60000-i);\n    }\n    const auto diff = offline_subarray_multiset_relations(a,b,std::vector<SubarrayMultisetQuery>{{99999,n,100,100}});\n\
    \    assert((diff[0].first_presence_difference == SubarrayMultisetMismatch{99999,1,0}));\n\
    }\n"
  dependsOn:
  - daily/algorithm/OfflineSubarrayMultisetRelations.hpp
  isVerificationFile: false
  path: tests/daily_offline_subarray_multiset_relations.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_subarray_multiset_relations.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_subarray_multiset_relations.cpp
- /library/tests/daily_offline_subarray_multiset_relations.cpp.html
title: tests/daily_offline_subarray_multiset_relations.cpp
---
