---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayExtremaProfile.hpp
    title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\
      \u6700\u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubarrayExtremaProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayExtremaProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Assign each nonempty window\
    \ to its earliest minimum under Less.\ntemplate<class T, class Less = std::less<>>\n\
    class SubarrayExtremaProfile {\npublic:\n    struct Span { std::size_t left, right;\
    \ };\n    struct Window { std::size_t left, right, extremum; };\n\nprivate:\n\
    \    struct ValueOnly {\n        template<class U>\n        const U& operator()(std::size_t,\
    \ const U& x) const { return x; }\n    };\n    std::vector<T> a_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::vector<Span> spans_;\n\npublic:\n    explicit SubarrayExtremaProfile(std::vector<T>\
    \ a, Less less = {})\n        : a_(std::move(a)), less_(std::move(less)), spans_(a_.size())\
    \ {\n        std::vector<std::size_t> stack;\n        stack.reserve(size());\n\
    \        for (std::size_t i = 0; i < size(); ++i) {\n            while (!stack.empty()\
    \ && less_(a_[i],a_[stack.back()])) {\n                spans_[stack.back()].right\
    \ = i;\n                stack.pop_back();\n            }\n            spans_[i]\
    \ = {stack.empty() ? 0 : stack.back()+1, size()};\n            stack.push_back(i);\n\
    \        }\n    }\n\n    std::size_t size() const { return a_.size(); }\n    decltype(auto)\
    \ get(std::size_t i) const { return a_.at(i); }\n    Span span(std::size_t i)\
    \ const { return spans_.at(i); }\n    std::size_t owned_count(std::size_t i, std::size_t\
    \ k) const {\n        const auto [l,r] = span(i);\n        if (k == 0 || k > r-l)\
    \ return 0;\n        const auto a = i-l+1, b = r-i;\n        return k - (k > a\
    \ ? k-a : 0) - (k > b ? k-b : 0);\n    }\n\n    // Index k-1 answers for windows\
    \ of length k.\n    std::vector<Window> best_by_length() const {\n        const\
    \ auto n = size();\n        std::vector<std::size_t> top(n,n);\n        auto choose\
    \ = [&](std::size_t& best, std::size_t i) {\n            if (i < n && (best ==\
    \ n || less_(a_[best],a_[i]) ||\n                (i < best && !less_(a_[i],a_[best]))))\
    \ best = i;\n        };\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const auto [l,r] = spans_[i];\n            choose(top[r-l-1],i);\n   \
    \     }\n        std::vector<Window> ans(n);\n        auto best = n;\n       \
    \ for (std::size_t k = n; k != 0; --k) {\n            choose(best,top[k-1]);\n\
    \            // The earliest global minimum has span n, so best now exists.\n\
    \            const auto l = std::max(spans_[best].left, best+1 > k ? best+1-k\
    \ : 0);\n            ans[k-1] = {l,l+k,best};\n        }\n        return ans;\n\
    \    }\n\n    // Project(i,a[i]) is added for each window whose owner is i.\n\
    \    // Sum is an additive abelian group; intermediates must be representable.\n\
    \    template<class Sum, class Project = ValueOnly>\n    std::vector<Sum> sum_by_length(Project\
    \ project = {}, Sum zero = {}) const {\n        const auto n = size();\n     \
    \   std::vector<Sum> diff(n,zero);\n        for (std::size_t i = 0; i < n; ++i)\
    \ {\n            const auto [l,r] = spans_[i];\n            const auto a = i-l+1,\
    \ b = r-i;\n            const Sum w = static_cast<Sum>(std::invoke(project,i,a_[i]));\n\
    \            diff[0] += w;\n            if (a < n) diff[a] -= w;\n           \
    \ if (b < n) diff[b] -= w;\n            if (r-l < n-1) diff[r-l+1] += w;\n   \
    \     }\n        Sum slope = zero, sum = zero;\n        // Keep the arithmetic\
    \ on actual Sum objects, also for proxy containers.\n        for (std::size_t\
    \ k = 0; k < n; ++k) {\n            slope += static_cast<Sum>(diff[k]);\n    \
    \        sum += slope;\n            diff[k] = sum;\n        }\n        return\
    \ diff;\n    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_subarray_extrema_profile.cpp\"\
    \n\n#include <cassert>\n#include <cstdint>\n#line 6 \"tests/daily_subarray_extrema_profile.cpp\"\
    \n#include <limits>\n#include <random>\n#line 9 \"tests/daily_subarray_extrema_profile.cpp\"\
    \n\nusing I = std::int64_t;\nstruct Mod {\n    int x = 0;\n    explicit Mod(int\
    \ value = 0) : x((value%13+13)%13) {}\n    Mod& operator+=(Mod b) { x = (x+b.x)%13;\
    \ return *this; }\n    Mod& operator-=(Mod b) { x = (x+13-b.x)%13; return *this;\
    \ }\n};\ntemplate<class T, class Less, class Weight>\nstatic void check(const\
    \ std::vector<T>& a, Less less, Weight weight) {\n    eez::daily::SubarrayExtremaProfile<T,Less>\
    \ p(a,less);\n    const auto ans = p.best_by_length();\n    const auto sum = p.template\
    \ sum_by_length<I>(weight);\n    const auto modular = p.template sum_by_length<Mod>(\n\
    \        [&](std::size_t i, T item) { return Mod(static_cast<int>(weight(i,item)\
    \ % 13)); },Mod{});\n    const auto n = a.size();\n    assert(ans.size() == n\
    \ && p.size() == n && sum.size() == n);\n    for (std::size_t k = 1; k <= n; ++k)\
    \ {\n        std::size_t best = n, left = n;\n        I acc = 0;\n        std::vector<std::size_t>\
    \ counts(n);\n        for (std::size_t i = 0; i+k <= n; ++i) {\n            auto\
    \ owner = i;\n            for (std::size_t j = i+1; j < i+k; ++j)\n          \
    \      if (less(a[j],a[owner])) owner = j;\n            ++counts[owner];\n   \
    \         acc += weight(owner,a[owner]);\n            if (best == n || less(a[best],a[owner])\
    \ ||\n                (!less(a[owner],a[best]) && owner < best)) {\n         \
    \       best = owner;\n                left = i;\n            }\n        }\n \
    \       for (std::size_t i = 0; i < n; ++i)\n            assert(p.owned_count(i,k)\
    \ == counts[i]);\n        assert(sum[k-1] == acc && modular[k-1].x == (acc%13+13)%13);\n\
    \        assert(ans[k-1].extremum == best && ans[k-1].left == left && ans[k-1].right\
    \ == left+k);\n    }\n    for (std::size_t i = 0; i < n; ++i) {\n        const\
    \ auto [l,r] = p.span(i);\n        assert(l <= i && i < r && r <= n && p.owned_count(i,r-l)\
    \ == 1);\n        assert(p.owned_count(i,0) == 0 && p.owned_count(i,n+1) == 0);\n\
    \        assert(p.owned_count(i,r-l+1) == 0);\n    }\n}\nint main() {\n    const\
    \ auto weight = [](std::size_t i, I v) { return v%37 - 5*I(i); };\n    for (int\
    \ n = 0, cases = 1; n <= 8; ++n, cases *= 3) {\n        for (int code = 0; code\
    \ < cases; ++code) {\n            std::vector<I> a(n);\n            int x = code;\n\
    \            for (auto& y : a) { y = x%3-1; x /= 3; }\n            check(a,std::less<>{},weight);\n\
    \            check(a,std::greater<>{},weight);\n        }\n    }\n    std::mt19937_64\
    \ rng(591829);\n    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};\n\
    \    for (int t = 0; t < 2200; ++t) {\n        std::vector<I> a(rng()%41);\n \
    \       for (auto& x : a) x = vals[rng()%9];\n        check(a,std::less<>{},weight);\n\
    \        check(a,[](I x,I y) { return (x > 0) < (y > 0); },weight);\n    }\n \
    \   const auto sample = [](std::vector<I> a, const std::vector<I>& expected) {\n\
    \        eez::daily::SubarrayExtremaProfile p(a);\n        const auto ans = p.best_by_length();\n\
    \        for (std::size_t k = 0; k < a.size(); ++k) assert(a[ans[k].extremum]\
    \ == expected[k]);\n    };\n    sample({2,6,1,12},{12,2,1,1});\n    sample({1,2,3,5,1,13,3},{13,3,2,1,1,1,1});\n\
    \    sample({3,5,4,7,6,2},{7,6,4,4,3,2});\n\n    using eez::daily::SubarrayExtremaProfile;\n\
    \    const SubarrayExtremaProfile<bool> binary({true,true,false,false,true});\n\
    \    assert((binary.sum_by_length<int>() == std::vector<int>{3,1,0,0,0}));\n \
    \   constexpr std::size_t n = 300000;\n    std::vector<I> a(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) a[i] = i;\n    const SubarrayExtremaProfile p(a);\n    const\
    \ auto ans = p.best_by_length();\n    const auto sum = p.sum_by_length<I>();\n\
    \    for (std::size_t k = 1; k <= n; ++k) {\n        assert(ans[k-1].left == n-k\
    \ && ans[k-1].right == n && ans[k-1].extremum == n-k);\n        assert(sum[k-1]\
    \ == I(n-k)*I(n-k+1)/2);\n    }\n}\n"
  code: "#include \"../daily/algorithm/SubarrayExtremaProfile.hpp\"\n\n#include <cassert>\n\
    #include <cstdint>\n#include <functional>\n#include <limits>\n#include <random>\n\
    #include <vector>\n\nusing I = std::int64_t;\nstruct Mod {\n    int x = 0;\n \
    \   explicit Mod(int value = 0) : x((value%13+13)%13) {}\n    Mod& operator+=(Mod\
    \ b) { x = (x+b.x)%13; return *this; }\n    Mod& operator-=(Mod b) { x = (x+13-b.x)%13;\
    \ return *this; }\n};\ntemplate<class T, class Less, class Weight>\nstatic void\
    \ check(const std::vector<T>& a, Less less, Weight weight) {\n    eez::daily::SubarrayExtremaProfile<T,Less>\
    \ p(a,less);\n    const auto ans = p.best_by_length();\n    const auto sum = p.template\
    \ sum_by_length<I>(weight);\n    const auto modular = p.template sum_by_length<Mod>(\n\
    \        [&](std::size_t i, T item) { return Mod(static_cast<int>(weight(i,item)\
    \ % 13)); },Mod{});\n    const auto n = a.size();\n    assert(ans.size() == n\
    \ && p.size() == n && sum.size() == n);\n    for (std::size_t k = 1; k <= n; ++k)\
    \ {\n        std::size_t best = n, left = n;\n        I acc = 0;\n        std::vector<std::size_t>\
    \ counts(n);\n        for (std::size_t i = 0; i+k <= n; ++i) {\n            auto\
    \ owner = i;\n            for (std::size_t j = i+1; j < i+k; ++j)\n          \
    \      if (less(a[j],a[owner])) owner = j;\n            ++counts[owner];\n   \
    \         acc += weight(owner,a[owner]);\n            if (best == n || less(a[best],a[owner])\
    \ ||\n                (!less(a[owner],a[best]) && owner < best)) {\n         \
    \       best = owner;\n                left = i;\n            }\n        }\n \
    \       for (std::size_t i = 0; i < n; ++i)\n            assert(p.owned_count(i,k)\
    \ == counts[i]);\n        assert(sum[k-1] == acc && modular[k-1].x == (acc%13+13)%13);\n\
    \        assert(ans[k-1].extremum == best && ans[k-1].left == left && ans[k-1].right\
    \ == left+k);\n    }\n    for (std::size_t i = 0; i < n; ++i) {\n        const\
    \ auto [l,r] = p.span(i);\n        assert(l <= i && i < r && r <= n && p.owned_count(i,r-l)\
    \ == 1);\n        assert(p.owned_count(i,0) == 0 && p.owned_count(i,n+1) == 0);\n\
    \        assert(p.owned_count(i,r-l+1) == 0);\n    }\n}\nint main() {\n    const\
    \ auto weight = [](std::size_t i, I v) { return v%37 - 5*I(i); };\n    for (int\
    \ n = 0, cases = 1; n <= 8; ++n, cases *= 3) {\n        for (int code = 0; code\
    \ < cases; ++code) {\n            std::vector<I> a(n);\n            int x = code;\n\
    \            for (auto& y : a) { y = x%3-1; x /= 3; }\n            check(a,std::less<>{},weight);\n\
    \            check(a,std::greater<>{},weight);\n        }\n    }\n    std::mt19937_64\
    \ rng(591829);\n    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};\n\
    \    for (int t = 0; t < 2200; ++t) {\n        std::vector<I> a(rng()%41);\n \
    \       for (auto& x : a) x = vals[rng()%9];\n        check(a,std::less<>{},weight);\n\
    \        check(a,[](I x,I y) { return (x > 0) < (y > 0); },weight);\n    }\n \
    \   const auto sample = [](std::vector<I> a, const std::vector<I>& expected) {\n\
    \        eez::daily::SubarrayExtremaProfile p(a);\n        const auto ans = p.best_by_length();\n\
    \        for (std::size_t k = 0; k < a.size(); ++k) assert(a[ans[k].extremum]\
    \ == expected[k]);\n    };\n    sample({2,6,1,12},{12,2,1,1});\n    sample({1,2,3,5,1,13,3},{13,3,2,1,1,1,1});\n\
    \    sample({3,5,4,7,6,2},{7,6,4,4,3,2});\n\n    using eez::daily::SubarrayExtremaProfile;\n\
    \    const SubarrayExtremaProfile<bool> binary({true,true,false,false,true});\n\
    \    assert((binary.sum_by_length<int>() == std::vector<int>{3,1,0,0,0}));\n \
    \   constexpr std::size_t n = 300000;\n    std::vector<I> a(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) a[i] = i;\n    const SubarrayExtremaProfile p(a);\n    const\
    \ auto ans = p.best_by_length();\n    const auto sum = p.sum_by_length<I>();\n\
    \    for (std::size_t k = 1; k <= n; ++k) {\n        assert(ans[k-1].left == n-k\
    \ && ans[k-1].right == n && ans[k-1].extremum == n-k);\n        assert(sum[k-1]\
    \ == I(n-k)*I(n-k+1)/2);\n    }\n}\n"
  dependsOn:
  - daily/algorithm/SubarrayExtremaProfile.hpp
  isVerificationFile: false
  path: tests/daily_subarray_extrema_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_subarray_extrema_profile.cpp
layout: document
redirect_from:
- /library/tests/daily_subarray_extrema_profile.cpp
- /library/tests/daily_subarray_extrema_profile.cpp.html
title: tests/daily_subarray_extrema_profile.cpp
---
