---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/staticrmq
    links:
    - https://judge.yosupo.jp/problem/staticrmq
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/static_rmq.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/staticrmq\"\n#include <iostream>\n#include\
    \ <utility>\n#include <vector>\n#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class ExtremumTie { earliest, latest };\n\ntemplate<class T, class\
    \ Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex\
    \ {\n    static_assert(!std::is_same_v<T, bool>, \"use a byte type instead of\
    \ vector<bool>\");\n    static constexpr int block = 64;\n    std::vector<T> values_;\n\
    \    [[no_unique_address]] Compare compare_;\n    std::vector<std::uint64_t> masks_;\n\
    \    std::vector<std::vector<int>> top_;\n\n    // If equivalent, wins from the\
    \ first/second range give the requested stable tie,\n    // even when two sparse\
    \ intervals overlap: the common part selects identically.\n    int pick(int a,\
    \ int b) const {\n        if constexpr (Tie == ExtremumTie::earliest)\n      \
    \      return compare_(values_[b],values_[a]) ? b : a;\n        else\n       \
    \     return compare_(values_[a],values_[b]) ? a : b;\n    }\n    int partial(int\
    \ l, int r) const {\n        const auto mask = masks_[r] & (~std::uint64_t(0)\
    \ << (l % block));\n        return r-r%block+std::countr_zero(mask);\n    }\n\n\
    public:\n    explicit RangeExtremumIndex(std::vector<T> values = {}, Compare compare\
    \ = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 6 \"verify/verify-yosupo-ds/static_rmq.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<int> a(n);\n\
    \    for (int& x:a) std::cin>>x;\n    const eez::daily::RangeExtremumIndex index(std::move(a));\n\
    \    while (q--) {\n        int l,r;\n        std::cin>>l>>r;\n        std::cout<<index.values()[*index.arg_extremum(l,r)]<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n#include <iostream>\n\
    #include <utility>\n#include <vector>\n#include \"../../daily/data-structure/RangeExtremumIndex.hpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<int> a(n);\n\
    \    for (int& x:a) std::cin>>x;\n    const eez::daily::RangeExtremumIndex index(std::move(a));\n\
    \    while (q--) {\n        int l,r;\n        std::cin>>l>>r;\n        std::cout<<index.values()[*index.arg_extremum(l,r)]<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/static_rmq.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/static_rmq.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/static_rmq.test.cpp
- /verify/verify/verify-yosupo-ds/static_rmq.test.cpp.html
title: verify/verify-yosupo-ds/static_rmq.test.cpp
---
