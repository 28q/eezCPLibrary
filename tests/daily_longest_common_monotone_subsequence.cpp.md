---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LongestCommonMonotoneSubsequence.hpp
    title: "\u6700\u9577\u5171\u901A\u5358\u8ABF\u90E8\u5206\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LongestCommonMonotoneSubsequence.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonMonotoneSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class CommonMonotoneOrder { strict,weak };\n\n\
    namespace common_monotone_detail {\ntemplate<class A,class B,class Less,class\
    \ State,class Combine,class Match>\nState solve(const A& a,const B& b,CommonMonotoneOrder\
    \ order,const Less& less,\n            State initial,Combine combine,Match match)\
    \ {\n    const auto n = std::size_t(a.size()), m = std::size_t(b.size());\n  \
    \  if (!n || !m) return initial;\n    std::vector<State> dp(m,initial);\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        State best = initial;\n        for\
    \ (std::size_t j = 0; j < m; ++j) {\n            if (less(b[j],a[i])) best = combine(best,dp[j]);\n\
    \            else if (!less(a[i],b[j])) {\n                auto previous = dp[j];\n\
    \                dp[j] = match(previous,best,i,j);\n                // Weak mode\
    \ may use b[j] for future columns, but only from the old row.\n              \
    \  if (order == CommonMonotoneOrder::weak) best = combine(best,previous);\n  \
    \          }\n        }\n    }\n    for (const auto& x : dp) initial = combine(initial,x);\n\
    \    return initial;\n}\n}  // namespace common_monotone_detail\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::size_t lcms_length(const A& a,const\
    \ B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,\n            \
    \            Less less = {}) {\n    return common_monotone_detail::solve(a,b,order,less,std::size_t{0},\n\
    \        [](auto x,auto y) { return std::max(x,y); },\n        [](auto x,auto\
    \ y,auto,auto) { return std::max(x,y+1); });\n}\n\ntemplate<class A,class B,class\
    \ Less = std::less<>>\nstd::vector<std::pair<std::size_t,std::size_t>> lcms_witness(\n\
    \    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    struct Trace { std::size_t a,b,prev; };\n    struct State\
    \ { std::size_t length = 0,end = 0; };\n    std::vector<Trace> nodes(1);\n   \
    \ const auto last = common_monotone_detail::solve(a,b,order,less,State{},\n  \
    \      [](State x,State y) { return y.length > x.length ? y : x; },\n        [&](State\
    \ old,State best,std::size_t i,std::size_t j) {\n            if (best.length <\
    \ old.length) return old;\n            const auto id = nodes.size();\n       \
    \     nodes.push_back({i,j,best.end});\n            return State{best.length+1,id};\n\
    \        });\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    out.reserve(last.length);\n\
    \    for (auto i = last.end; i; i = nodes[i].prev) out.emplace_back(nodes[i].a,nodes[i].b);\n\
    \    std::reverse(out.begin(),out.end());\n    return out;\n}\n\n// The count\
    \ is of pairs of index embeddings, not distinct value sequences.\ntemplate<class\
    \ A,class B,class Count,class Add,class Less = std::less<>>\nstd::pair<std::size_t,Count>\
    \ lcms_count_with(\n    const A& a,const B& b,Count one,Add add,CommonMonotoneOrder\
    \ order = CommonMonotoneOrder::strict,\n    Less less = {}) {\n    using State\
    \ = std::pair<std::size_t,Count>;\n    const auto combine = [&](const State& x,const\
    \ State& y) -> State {\n        if (x.first > y.first || y.first == 0) return\
    \ x;\n        if (y.first > x.first) return y;\n        return {x.first,add(x.second,y.second)};\n\
    \    };\n    return common_monotone_detail::solve(a,b,order,less,State{0,std::move(one)},combine,\n\
    \        [&](const State& old,const State& best,auto,auto) {\n            return\
    \ combine(old,State{best.first+1,best.second});\n        });\n}\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::pair<std::size_t,std::optional<std::uint64_t>>\
    \ lcms_count(\n    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    using C = std::optional<std::uint64_t>;\n    return lcms_count_with(a,b,C{1},[](C\
    \ x,C y) -> C {\n        if (!x || !y || *y > std::numeric_limits<std::uint64_t>::max()-*x)\
    \ return std::nullopt;\n        return *x+*y;\n    },order,std::move(less));\n\
    }\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_longest_common_monotone_subsequence.cpp\"\
    \n\n#include <cassert>\n#line 6 \"tests/daily_longest_common_monotone_subsequence.cpp\"\
    \n#include <map>\n#include <random>\n#line 10 \"tests/daily_longest_common_monotone_subsequence.cpp\"\
    \n\nusing namespace eez::daily;\nusing V = long long;\n\ntemplate<class Less>\n\
    static std::map<std::vector<V>,std::uint64_t> enumerate(const std::vector<V>&\
    \ a,\n                                                        CommonMonotoneOrder\
    \ order,Less less) {\n    std::map<std::vector<V>,std::uint64_t> ans;\n    for\
    \ (unsigned mask = 0; mask < (1U<<a.size()); ++mask) {\n        std::vector<V>\
    \ out;\n        bool ok = true;\n        for (unsigned i = 0; i < a.size(); ++i)\
    \ if ((mask>>i)&1) {\n            if (!out.empty()) {\n                ok &= order\
    \ == CommonMonotoneOrder::strict\n                    ? less(out.back(),a[i])\
    \ : !less(a[i],out.back());\n            }\n\n            out.push_back(a[i]);\n\
    \        }\n        if (ok) ++ans[std::move(out)];\n    }\n    return ans;\n}\n\
    template<class Less>\nstatic void check(const std::vector<V>& a,const std::vector<V>&\
    \ b,CommonMonotoneOrder order,Less less) {\n    const auto ax = enumerate(a,order,less),\
    \ bx = enumerate(b,order,less);\n    std::size_t len = 0;\n    std::uint64_t count\
    \ = 0;\n    for (const auto& [values,n] : ax) {\n        const auto it = bx.find(values);\n\
    \        if (it == bx.end()) continue;\n        if (values.size() > len) { len\
    \ = values.size(); count = 0; }\n        if (values.size() == len) count += n*it->second;\n\
    \    }\n    assert(lcms_length(a,b,order,less) == len);\n    assert(lcms_count(a,b,order,less).first\
    \ == len &&\n           lcms_count(a,b,order,less).second == count);\n    const\
    \ auto mod = lcms_count_with(a,b,1,[](int x,int y){return (x+y)%17;},order,less);\n\
    \    assert(mod.first == len && mod.second == int(count%17));\n    const auto\
    \ w = lcms_witness(a,b,order,less);\n    assert(w.size() == len);\n    for (std::size_t\
    \ k = 0; k < w.size(); ++k) {\n        const auto [i,j] = w[k];\n        assert(i\
    \ < a.size() && j < b.size() && a[i] == b[j]);\n        if (k) {\n           \
    \ const auto [p,q] = w[k-1];\n            assert(p < i && q < j);\n          \
    \  if (order == CommonMonotoneOrder::strict) assert(less(a[p],a[i]));\n      \
    \      else assert(!less(a[i],a[p]));\n        }\n    }\n}\nint main() {\n   \
    \ std::vector<std::vector<V>> arrays;\n    for (int n = 0,cases = 1; n <= 4; ++n,cases\
    \ *= 3) for (int code = 0; code < cases; ++code) {\n        auto x = code;\n \
    \       std::vector<V> a(n);\n        for (auto& v : a) { v = x%3-1; x /= 3; }\n\
    \        arrays.push_back(std::move(a));\n    }\n    for (const auto& a : arrays)\
    \ for (const auto& b : arrays) {\n        check(a,b,CommonMonotoneOrder::strict,std::less<>{});\n\
    \        check(a,b,CommonMonotoneOrder::weak,std::less<>{});\n    }\n\n    std::mt19937\
    \ rng(120767);\n    const V extremes[] = {std::numeric_limits<V>::min(),-1,0,0,1,std::numeric_limits<V>::max()};\n\
    \    for (int t = 0; t < 4400; ++t) {\n        std::vector<V> a(rng()%11),b(rng()%11);\n\
    \        for (auto& v : a) v = extremes[rng()%6];\n        for (auto& v : b) v\
    \ = extremes[rng()%6];\n        if (t%4 == 0) check(a,b,CommonMonotoneOrder::strict,std::less<>{});\n\
    \        if (t%4 == 1) check(a,b,CommonMonotoneOrder::weak,std::less<>{});\n \
    \       if (t%4 == 2) check(a,b,CommonMonotoneOrder::strict,std::greater<>{});\n\
    \        if (t%4 == 3) check(a,b,CommonMonotoneOrder::weak,std::greater<>{});\n\
    \    }\n    const auto sample = [](const std::vector<int>& a,const std::vector<long\
    \ long>& b,\n                           std::size_t expected) {\n        std::vector<int>\
    \ out;\n        std::size_t next_i = 0,next_j = 0;\n        for (auto [i,j] :\
    \ lcms_witness(a,b)) {\n            assert(i >= next_i && j >= next_j);\n    \
    \        next_i = i+1; next_j = j+1;\n            assert(a[i] == b[j]);\n    \
    \        assert(out.empty() || out.back() < a[i]);\n            out.push_back(a[i]);\n\
    \        }\n        assert(out.size() == expected);\n    };\n    sample({2,3,1,6,5,4,6},{1,3,5,6},3);\n\
    \    sample({1,2,0,2,1},{1,0,1},2);\n\n    const std::vector<V> a(100,5),b(50,5);\n\
    \    const auto [len,over] = lcms_count(a,b,CommonMonotoneOrder::weak);\n    assert(len\
    \ == 50 && !over);\n    assert(lcms_count(a,b).second == 5000);\n    const auto\
    \ [len2,ways] = lcms_count_with(a,b,1,\n        [](int x,int y){return (x+y)%97;},CommonMonotoneOrder::weak);\n\
    \    std::vector<int> choose(51);\n    choose[0] = 1;\n    for (int i = 0; i <\
    \ 100; ++i)\n        for (int j = 50; j; --j) choose[j] = (choose[j]+choose[j-1])%97;\n\
    \    assert(len2 == 50 && ways == choose[50]);\n    assert(lcms_witness(a,b,CommonMonotoneOrder::weak).size()\
    \ == 50);\n    const std::vector<int> far(3000,0),other(4000,1);\n    assert(lcms_length(far,other)\
    \ == 0 && lcms_witness(far,other).empty());\n    const auto equiv = [](int x,int\
    \ y){return (x>0)<(y>0);};\n    assert(lcms_length(std::vector<int>{-1,1},std::vector<int>{-2,3},\n\
    \                       CommonMonotoneOrder::strict,equiv) == 2);\n}\n"
  code: "#include \"../daily/algorithm/LongestCommonMonotoneSubsequence.hpp\"\n\n\
    #include <cassert>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <random>\n#include <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using V = long long;\n\ntemplate<class Less>\nstatic std::map<std::vector<V>,std::uint64_t>\
    \ enumerate(const std::vector<V>& a,\n                                       \
    \                 CommonMonotoneOrder order,Less less) {\n    std::map<std::vector<V>,std::uint64_t>\
    \ ans;\n    for (unsigned mask = 0; mask < (1U<<a.size()); ++mask) {\n       \
    \ std::vector<V> out;\n        bool ok = true;\n        for (unsigned i = 0; i\
    \ < a.size(); ++i) if ((mask>>i)&1) {\n            if (!out.empty()) {\n     \
    \           ok &= order == CommonMonotoneOrder::strict\n                    ?\
    \ less(out.back(),a[i]) : !less(a[i],out.back());\n            }\n\n         \
    \   out.push_back(a[i]);\n        }\n        if (ok) ++ans[std::move(out)];\n\
    \    }\n    return ans;\n}\ntemplate<class Less>\nstatic void check(const std::vector<V>&\
    \ a,const std::vector<V>& b,CommonMonotoneOrder order,Less less) {\n    const\
    \ auto ax = enumerate(a,order,less), bx = enumerate(b,order,less);\n    std::size_t\
    \ len = 0;\n    std::uint64_t count = 0;\n    for (const auto& [values,n] : ax)\
    \ {\n        const auto it = bx.find(values);\n        if (it == bx.end()) continue;\n\
    \        if (values.size() > len) { len = values.size(); count = 0; }\n      \
    \  if (values.size() == len) count += n*it->second;\n    }\n    assert(lcms_length(a,b,order,less)\
    \ == len);\n    assert(lcms_count(a,b,order,less).first == len &&\n          \
    \ lcms_count(a,b,order,less).second == count);\n    const auto mod = lcms_count_with(a,b,1,[](int\
    \ x,int y){return (x+y)%17;},order,less);\n    assert(mod.first == len && mod.second\
    \ == int(count%17));\n    const auto w = lcms_witness(a,b,order,less);\n    assert(w.size()\
    \ == len);\n    for (std::size_t k = 0; k < w.size(); ++k) {\n        const auto\
    \ [i,j] = w[k];\n        assert(i < a.size() && j < b.size() && a[i] == b[j]);\n\
    \        if (k) {\n            const auto [p,q] = w[k-1];\n            assert(p\
    \ < i && q < j);\n            if (order == CommonMonotoneOrder::strict) assert(less(a[p],a[i]));\n\
    \            else assert(!less(a[i],a[p]));\n        }\n    }\n}\nint main() {\n\
    \    std::vector<std::vector<V>> arrays;\n    for (int n = 0,cases = 1; n <= 4;\
    \ ++n,cases *= 3) for (int code = 0; code < cases; ++code) {\n        auto x =\
    \ code;\n        std::vector<V> a(n);\n        for (auto& v : a) { v = x%3-1;\
    \ x /= 3; }\n        arrays.push_back(std::move(a));\n    }\n    for (const auto&\
    \ a : arrays) for (const auto& b : arrays) {\n        check(a,b,CommonMonotoneOrder::strict,std::less<>{});\n\
    \        check(a,b,CommonMonotoneOrder::weak,std::less<>{});\n    }\n\n    std::mt19937\
    \ rng(120767);\n    const V extremes[] = {std::numeric_limits<V>::min(),-1,0,0,1,std::numeric_limits<V>::max()};\n\
    \    for (int t = 0; t < 4400; ++t) {\n        std::vector<V> a(rng()%11),b(rng()%11);\n\
    \        for (auto& v : a) v = extremes[rng()%6];\n        for (auto& v : b) v\
    \ = extremes[rng()%6];\n        if (t%4 == 0) check(a,b,CommonMonotoneOrder::strict,std::less<>{});\n\
    \        if (t%4 == 1) check(a,b,CommonMonotoneOrder::weak,std::less<>{});\n \
    \       if (t%4 == 2) check(a,b,CommonMonotoneOrder::strict,std::greater<>{});\n\
    \        if (t%4 == 3) check(a,b,CommonMonotoneOrder::weak,std::greater<>{});\n\
    \    }\n    const auto sample = [](const std::vector<int>& a,const std::vector<long\
    \ long>& b,\n                           std::size_t expected) {\n        std::vector<int>\
    \ out;\n        std::size_t next_i = 0,next_j = 0;\n        for (auto [i,j] :\
    \ lcms_witness(a,b)) {\n            assert(i >= next_i && j >= next_j);\n    \
    \        next_i = i+1; next_j = j+1;\n            assert(a[i] == b[j]);\n    \
    \        assert(out.empty() || out.back() < a[i]);\n            out.push_back(a[i]);\n\
    \        }\n        assert(out.size() == expected);\n    };\n    sample({2,3,1,6,5,4,6},{1,3,5,6},3);\n\
    \    sample({1,2,0,2,1},{1,0,1},2);\n\n    const std::vector<V> a(100,5),b(50,5);\n\
    \    const auto [len,over] = lcms_count(a,b,CommonMonotoneOrder::weak);\n    assert(len\
    \ == 50 && !over);\n    assert(lcms_count(a,b).second == 5000);\n    const auto\
    \ [len2,ways] = lcms_count_with(a,b,1,\n        [](int x,int y){return (x+y)%97;},CommonMonotoneOrder::weak);\n\
    \    std::vector<int> choose(51);\n    choose[0] = 1;\n    for (int i = 0; i <\
    \ 100; ++i)\n        for (int j = 50; j; --j) choose[j] = (choose[j]+choose[j-1])%97;\n\
    \    assert(len2 == 50 && ways == choose[50]);\n    assert(lcms_witness(a,b,CommonMonotoneOrder::weak).size()\
    \ == 50);\n    const std::vector<int> far(3000,0),other(4000,1);\n    assert(lcms_length(far,other)\
    \ == 0 && lcms_witness(far,other).empty());\n    const auto equiv = [](int x,int\
    \ y){return (x>0)<(y>0);};\n    assert(lcms_length(std::vector<int>{-1,1},std::vector<int>{-2,3},\n\
    \                       CommonMonotoneOrder::strict,equiv) == 2);\n}\n"
  dependsOn:
  - daily/algorithm/LongestCommonMonotoneSubsequence.hpp
  isVerificationFile: false
  path: tests/daily_longest_common_monotone_subsequence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_longest_common_monotone_subsequence.cpp
layout: document
redirect_from:
- /library/tests/daily_longest_common_monotone_subsequence.cpp
- /library/tests/daily_longest_common_monotone_subsequence.cpp.html
title: tests/daily_longest_common_monotone_subsequence.cpp
---
