---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/ProximityKnapsack.hpp
    title: "\u5C0F\u3055\u3044\u6700\u5927\u91CD\u3055\u306E\u6709\u754C\u30CA\u30C3\
      \u30D7\u30B5\u30C3\u30AF\uFF08\u8FD1\u63A5\u6027\u5B9A\u7406\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/ProximityKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ProximityKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_knapsack {\n\nstruct Item {\
    \ int weight; long long value,limit; };\nstruct Solution { __int128_t value; std::vector<long\
    \ long> take; };\n\nnamespace detail {\nusing Wide = __int128_t;\nconstexpr Wide\
    \ absent = -(Wide(1)<<126);\nstruct Piece { int id; long long count; Wide gain;\
    \ };\nstruct Group { int weight; std::vector<Piece> pieces; };\nusing Groups =\
    \ std::vector<Group>;\n\ninline std::vector<Wide> costs(const Groups& g,int l,int\
    \ r,int cap) {\n    std::vector<Wide> a(cap+1,absent), b(cap+1);\n    a[0] = 0;\n\
    \    for (int j = l; j < r; ++j) {\n        int w = g[j].weight;\n        if (w\
    \ > cap) continue;\n        // In a fixed weight group the best k copies are the\
    \ first k.\n        std::vector<Wide> gain{0};\n        int remaining = cap/w;\n\
    \        for (const auto& t : g[j].pieces) {\n            int num = int(std::min<long\
    \ long>(remaining,t.count));\n            remaining -= num;\n            for (int\
    \ i = 0; i < num; ++i) gain.push_back(gain.back()+t.gain);\n            if (!remaining)\
    \ break;\n        }\n        int k = int(gain.size())-1;\n        for (int s =\
    \ 0; s < w; ++s) {\n            // Within one residue: max_i a[i] + gain[x-i].\
    \ Concavity\n            // makes the first maximizing i monotone in x. An unreachable\n\
    \            // row uses its first legal column as the tie-breaking argmax.\n\
    \            auto rec = [&](auto&& self,int p,int q,int lo,int hi)->void {\n \
    \               if (p > q) return;\n                int x = p+(q-p)/2;\n     \
    \           int best = std::max(lo,x-k);\n                Wide score = absent;\n\
    \                for (int i = best; i <= std::min(hi,x); ++i) {\n            \
    \        Wide prev = a[s+i*w];\n                    if (prev == absent) continue;\n\
    \                    Wide z = prev+gain[x-i];\n                    if (z > score)\
    \ { score = z; best = i; }\n                }\n                b[s+x*w] = score;\n\
    \                self(self,p,x-1,lo,best);\n                self(self,x+1,q,best,hi);\n\
    \            };\n            int end = (cap-s)/w;\n            rec(rec,0,end,0,end);\n\
    \        }\n        a.swap(b);\n    }\n    return a;\n}\n\n// Recompute left/right\
    \ tables only to the required exact subtotal.\n// Parent workspaces are released\
    \ before recursing on either half.\ninline void recover(const Groups& g,int l,int\
    \ r,int target,int sign,\n                    std::vector<long long>& take) {\n\
    \    if (!target) return;\n    if (r-l == 1) {\n        int left = target/g[l].weight;\n\
    \        for (const auto& t : g[l].pieces) {\n            int n = int(std::min<long\
    \ long>(left,t.count));\n            take[t.id] += sign*n;\n            left -=\
    \ n;\n            if (!left) break;\n        }\n        return;\n    }\n    int\
    \ m = l+(r-l)/2, split = 0;\n    {\n        auto a = costs(g,l,m,target), b =\
    \ costs(g,m,r,target);\n        Wide best = absent;\n        for (int i = 0; i\
    \ <= target; ++i) {\n            if (a[i] == absent || b[target-i] == absent)\
    \ continue;\n            Wide z = a[i]+b[target-i];\n            if (z > best)\
    \ { best = z; split = i; }\n        }\n    }\n    recover(g,l,m,split,sign,take);\n\
    \    recover(g,m,r,target-split,sign,take);\n}\n} // namespace detail\n\n// Maximize\
    \ sum(value * count) subject to total weight <= capacity (or ==\n// when exact).\
    \ The state limit caps the number of entries in ONE DP row.\ninline std::optional<Solution>\
    \ solve(long long capacity,const std::vector<Item>& items,\n                 \
    \                    bool exact = false,int state_limit = 2000001) {\n    using\
    \ detail::Wide;\n    if (capacity < 0 || state_limit <= 0) throw std::invalid_argument(\"\
    capacity or budget\");\n    if (items.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many items\");\n    std::vector<Item> all\
    \ = items;\n    if (!exact) all.push_back({1,0,capacity});\n    std::vector<int>\
    \ ids;\n    int w = 1;\n    for (int i = 0; i < int(all.size()); ++i) {\n    \
    \    if (all[i].weight <= 0 || all[i].limit < 0)\n            throw std::invalid_argument(\"\
    weight or limit\");\n        if (all[i].weight <= capacity && all[i].limit) {\n\
    \            ids.push_back(i);\n            w = std::max(w,all[i].weight);\n \
    \       }\n    }\n    std::sort(ids.begin(),ids.end(),[&](int i,int j) {\n   \
    \     Wide a = Wide(all[i].value)*all[j].weight;\n        Wide b = Wide(all[j].value)*all[i].weight;\n\
    \        return a != b ? a > b : i < j;\n    });\n    std::vector<long long> take(all.size());\n\
    \    long long slack = capacity;\n    bool split = false;\n    for (int i : ids)\
    \ {\n        take[i] = std::min(all[i].limit,slack/all[i].weight);\n        slack\
    \ -= take[i]*all[i].weight;\n        if (take[i] < all[i].limit) { split = true;\
    \ break; }\n    }\n    if (slack && !split) return std::nullopt;\n    if (slack)\
    \ {\n        // Nearest optimum exchanges <=2w-1 copies with the prefix, and\n\
    \        // added weight minus removed weight is slack < w. Each side <=w\xB2\
    .\n        long long bound = std::min(capacity,1LL*w*w);\n        if (bound >=\
    \ state_limit) throw std::length_error(\"proximity table budget\");\n        int\
    \ cap = int(bound), gap = int(slack);\n        auto groups = [&](bool add) {\n\
    \            std::map<int,std::vector<detail::Piece>> by_weight;\n           \
    \ for (int j = 0; j < int(ids.size()); ++j) {\n                int i = add ? ids[j]\
    \ : ids[ids.size()-1-j];\n                auto [weight,value,limit] = all[i];\n\
    \                long long count = add ? limit-take[i] : take[i];\n          \
    \      if (count && weight <= cap)\n                    by_weight[weight].push_back({i,count,add\
    \ ? Wide(value) : -Wide(value)});\n            }\n            detail::Groups result;\n\
    \            for (auto& [weight,v] : by_weight) result.push_back({weight,std::move(v)});\n\
    \            return result;\n        };\n        auto minus = groups(false), plus\
    \ = groups(true);\n        int a = int(minus.size()), b = int(plus.size()), choice\
    \ = -1;\n        {\n            auto x = detail::costs(minus,0,a,cap);\n     \
    \       auto y = detail::costs(plus,0,b,cap);\n            Wide best = detail::absent;\n\
    \            for (int i = 0; i <= cap-gap; ++i) {\n                if (x[i] ==\
    \ detail::absent || y[i+gap] == detail::absent) continue;\n                Wide\
    \ z = x[i]+y[i+gap];\n                if (z > best) { best = z; choice = i; }\n\
    \            }\n        }\n        if (choice < 0) return std::nullopt;\n    \
    \    detail::recover(minus,0,a,choice,-1,take);\n        detail::recover(plus,0,b,choice+gap,1,take);\n\
    \    }\n    take.resize(items.size());\n    Wide value = 0;\n    for (std::size_t\
    \ i = 0; i < items.size(); ++i) value += Wide(take[i])*items[i].value;\n    return\
    \ Solution{value,std::move(take)};\n}\n} // namespace eez::fast::bounded_knapsack\n\
    #line 2 \"tests/proximity_knapsack.cpp\"\n#include <cassert>\n#include <climits>\n\
    #include <random>\n\nnamespace K = eez::fast::bounded_knapsack;\nusing I = long\
    \ long;\nusing Wide = __int128_t;\nstatic std::optional<Wide> brute(I cap,const\
    \ std::vector<K::Item>& a,bool exact) {\n    std::optional<Wide> best;\n    auto\
    \ dfs = [&](auto&& self,std::size_t i,I w,Wide v)->void {\n        if (i == a.size())\
    \ { if ((!exact || w == cap) && (!best || v > *best)) best = v; return; }\n  \
    \      const auto [weight,value,limit] = a[i];\n        for (I k = 0; k <= limit\
    \ && k <= (cap-w)/weight; ++k)\n            self(self,i+1,w+k*weight,v+Wide(k)*value);\n\
    \    };\n    dfs(dfs,0,0,0);\n    return best;\n}\nstatic void witness(I cap,const\
    \ std::vector<K::Item>& a,bool exact,const K::Solution& z,Wide expect) {\n   \
    \ assert(a.size() == z.take.size() && z.value == expect);\n    Wide w = 0, v =\
    \ 0;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        assert(z.take[i]\
    \ >= 0 && z.take[i] <= a[i].limit);\n        w += Wide(a[i].weight)*z.take[i];\n\
    \        v += Wide(a[i].value)*z.take[i];\n    }\n    assert(w <= cap && (!exact\
    \ || w == cap) && v == expect);\n}\ntemplate<class E,class F> static void rejects(F\
    \ f) {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\
    int main() {\n    std::mt19937 rng(77725);\n    for (int t = 0; t < 3500; ++t)\
    \ {\n        I cap = rng()%37;\n        std::vector<K::Item> a;\n        int n\
    \ = int(rng()%8);\n        for (int i = 0; i < n; ++i)\n            a.push_back({1+int(rng()%13),int(rng()%37)-18,I(rng()%4)});\n\
    \        for (bool exact : {false,true}) {\n            auto best = brute(cap,a,exact);\n\
    \            auto found = K::solve(cap,a,exact);\n            assert(found.has_value()\
    \ == best.has_value());\n            if (found) witness(cap,a,exact,*found,*best);\n\
    \        }\n    }\n    {\n        std::vector<K::Item> a{{1,LLONG_MAX,LLONG_MAX},{1,LLONG_MIN,LLONG_MAX}};\n\
    \        auto b = K::solve(LLONG_MAX,a,true,1);\n        assert(b);\n        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MAX);\n\
    \        a = {{1,LLONG_MIN,LLONG_MAX}};\n        b = K::solve(LLONG_MAX,a,true);\n\
    \        assert(b);\n        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MIN);\n\
    \        b = K::solve(LLONG_MAX,a);\n        assert(b);\n        witness(LLONG_MAX,a,false,*b,0);\n\
    \    }\n    {\n        constexpr I cap = 9223372036854775703LL; // 2+100*k+1\n\
    \        std::vector<K::Item> a{{2,208,1},{100,10000,LLONG_MAX},{3,288,LLONG_MAX}};\n\
    \        for (bool exact : {false,true}) {\n            auto z = K::solve(cap,a,exact);\n\
    \            assert(z);\n            witness(cap,a,exact,*z,Wide(100)*cap-12);\n\
    \            assert(z->take[0] == 0 && z->take[2] == 1);\n        }\n    }\n \
    \   assert(K::solve(0,{},true,1)->value == 0);\n    assert(K::solve(7,{},false,1)->value\
    \ == 0);\n    assert(!K::solve(7,{},true));\n    assert(!K::solve(11,{{4,9,100},{6,0,100}},true));\n\
    \    rejects<std::length_error>([]{K::solve(23,{{7,90,100},{1,1,100}},true,23);});\n\
    \    rejects<std::invalid_argument>([]{K::solve(-1,{});});\n    rejects<std::invalid_argument>([]{K::solve(2,{{0,1,1}});});\n\
    \    rejects<std::invalid_argument>([]{K::solve(2,{{3,1,-1}});});\n    rejects<std::invalid_argument>([]{K::solve(2,{},true,0);});\n\
    }\n"
  code: "#include \"../fast/optimization/ProximityKnapsack.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nnamespace K = eez::fast::bounded_knapsack;\n\
    using I = long long;\nusing Wide = __int128_t;\nstatic std::optional<Wide> brute(I\
    \ cap,const std::vector<K::Item>& a,bool exact) {\n    std::optional<Wide> best;\n\
    \    auto dfs = [&](auto&& self,std::size_t i,I w,Wide v)->void {\n        if\
    \ (i == a.size()) { if ((!exact || w == cap) && (!best || v > *best)) best = v;\
    \ return; }\n        const auto [weight,value,limit] = a[i];\n        for (I k\
    \ = 0; k <= limit && k <= (cap-w)/weight; ++k)\n            self(self,i+1,w+k*weight,v+Wide(k)*value);\n\
    \    };\n    dfs(dfs,0,0,0);\n    return best;\n}\nstatic void witness(I cap,const\
    \ std::vector<K::Item>& a,bool exact,const K::Solution& z,Wide expect) {\n   \
    \ assert(a.size() == z.take.size() && z.value == expect);\n    Wide w = 0, v =\
    \ 0;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        assert(z.take[i]\
    \ >= 0 && z.take[i] <= a[i].limit);\n        w += Wide(a[i].weight)*z.take[i];\n\
    \        v += Wide(a[i].value)*z.take[i];\n    }\n    assert(w <= cap && (!exact\
    \ || w == cap) && v == expect);\n}\ntemplate<class E,class F> static void rejects(F\
    \ f) {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\
    int main() {\n    std::mt19937 rng(77725);\n    for (int t = 0; t < 3500; ++t)\
    \ {\n        I cap = rng()%37;\n        std::vector<K::Item> a;\n        int n\
    \ = int(rng()%8);\n        for (int i = 0; i < n; ++i)\n            a.push_back({1+int(rng()%13),int(rng()%37)-18,I(rng()%4)});\n\
    \        for (bool exact : {false,true}) {\n            auto best = brute(cap,a,exact);\n\
    \            auto found = K::solve(cap,a,exact);\n            assert(found.has_value()\
    \ == best.has_value());\n            if (found) witness(cap,a,exact,*found,*best);\n\
    \        }\n    }\n    {\n        std::vector<K::Item> a{{1,LLONG_MAX,LLONG_MAX},{1,LLONG_MIN,LLONG_MAX}};\n\
    \        auto b = K::solve(LLONG_MAX,a,true,1);\n        assert(b);\n        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MAX);\n\
    \        a = {{1,LLONG_MIN,LLONG_MAX}};\n        b = K::solve(LLONG_MAX,a,true);\n\
    \        assert(b);\n        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MIN);\n\
    \        b = K::solve(LLONG_MAX,a);\n        assert(b);\n        witness(LLONG_MAX,a,false,*b,0);\n\
    \    }\n    {\n        constexpr I cap = 9223372036854775703LL; // 2+100*k+1\n\
    \        std::vector<K::Item> a{{2,208,1},{100,10000,LLONG_MAX},{3,288,LLONG_MAX}};\n\
    \        for (bool exact : {false,true}) {\n            auto z = K::solve(cap,a,exact);\n\
    \            assert(z);\n            witness(cap,a,exact,*z,Wide(100)*cap-12);\n\
    \            assert(z->take[0] == 0 && z->take[2] == 1);\n        }\n    }\n \
    \   assert(K::solve(0,{},true,1)->value == 0);\n    assert(K::solve(7,{},false,1)->value\
    \ == 0);\n    assert(!K::solve(7,{},true));\n    assert(!K::solve(11,{{4,9,100},{6,0,100}},true));\n\
    \    rejects<std::length_error>([]{K::solve(23,{{7,90,100},{1,1,100}},true,23);});\n\
    \    rejects<std::invalid_argument>([]{K::solve(-1,{});});\n    rejects<std::invalid_argument>([]{K::solve(2,{{0,1,1}});});\n\
    \    rejects<std::invalid_argument>([]{K::solve(2,{{3,1,-1}});});\n    rejects<std::invalid_argument>([]{K::solve(2,{},true,0);});\n\
    }\n"
  dependsOn:
  - fast/optimization/ProximityKnapsack.hpp
  isVerificationFile: false
  path: tests/proximity_knapsack.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/proximity_knapsack.cpp
layout: document
redirect_from:
- /library/tests/proximity_knapsack.cpp
- /library/tests/proximity_knapsack.cpp.html
title: tests/proximity_knapsack.cpp
---
