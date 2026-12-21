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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/range_extremum_index.cpp\"\n#include <cassert>\n#include\
    \ <functional>\n#include <iostream>\n#include <limits>\n#include <random>\n#include\
    \ <string>\n#include <utility>\n#include <vector>\n#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#line 10 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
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
    \    }\n};\n} // namespace eez::daily\n#line 10 \"tests/range_extremum_index.cpp\"\
    \n\nusing namespace eez::daily;\n\ntemplate<class T,class Cmp,ExtremumTie Tie>\n\
    void trial(const std::vector<T>& a, Cmp cmp, std::mt19937& rng, int q) {\n   \
    \ auto copy=a;\n    const RangeExtremumIndex<T,Cmp,Tie> idx(std::move(copy),cmp);\n\
    \    assert(idx.size()==int(a.size()));\n    for(int j=0;j<q;++j) {\n        int\
    \ l=rng()%(a.size()+1),r=rng()%(a.size()+1);\n        if (l>r) std::swap(l,r);\n\
    \        const auto actual=idx.arg_extremum(l,r);\n        if (l==r) { assert(!actual\
    \ && idx.extremum(l,r)==nullptr); continue; }\n        int best=l;\n        for\
    \ (int i=l+1;i<r;++i) {\n            if (cmp(a[i],a[best]) || (Tie==ExtremumTie::latest\
    \ && !cmp(a[best],a[i])))\n                best=i;\n        }\n        assert(actual==best\
    \ && idx.extremum(l,r)==&idx.values()[best] && idx.values()[best]==a[best]);\n\
    \    }\n}\n\nint main() {\n    std::mt19937 rng(10155347);\n    for (int i=0;i<400;++i)\
    \ {\n        const int n=rng()%620;\n        std::vector<int> a(n);\n        for\
    \ (int& x:a) x=rng()%25;\n        if (i%3==0 && n>1) {\n            a[0]=std::numeric_limits<int>::min();\n\
    \            a[n-1]=std::numeric_limits<int>::max();\n        }\n        using\
    \ E=ExtremumTie;\n        trial<int,std::less<int>,E::earliest>(a,{},rng,350);\n\
    \        trial<int,std::less<int>,E::latest>(a,{},rng,350);\n        trial<int,std::greater<int>,E::earliest>(a,{},rng,350);\n\
    \        trial<int,std::greater<int>,E::latest>(a,{},rng,350);\n    }\n    const\
    \ auto cmp=[](const std::string& a,const std::string& b){return a.size()<b.size();};\n\
    \    const std::vector<std::string> words(321,\"xy\");\n    trial<std::string,decltype(cmp),ExtremumTie::earliest>(words,cmp,rng,3000);\n\
    \    trial<std::string,decltype(cmp),ExtremumTie::latest>(words,cmp,rng,3000);\n\
    \    const RangeExtremumIndex<int> idx;\n    try { (void)idx.arg_extremum(0,1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)idx.arg_extremum(1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)idx.arg_extremum(-1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n\n    std::cout<<\"\
    566000 arg-extrema\\n\";\n}\n"
  code: "#include <cassert>\n#include <functional>\n#include <iostream>\n#include\
    \ <limits>\n#include <random>\n#include <string>\n#include <utility>\n#include\
    \ <vector>\n#include \"../daily/data-structure/RangeExtremumIndex.hpp\"\n\nusing\
    \ namespace eez::daily;\n\ntemplate<class T,class Cmp,ExtremumTie Tie>\nvoid trial(const\
    \ std::vector<T>& a, Cmp cmp, std::mt19937& rng, int q) {\n    auto copy=a;\n\
    \    const RangeExtremumIndex<T,Cmp,Tie> idx(std::move(copy),cmp);\n    assert(idx.size()==int(a.size()));\n\
    \    for(int j=0;j<q;++j) {\n        int l=rng()%(a.size()+1),r=rng()%(a.size()+1);\n\
    \        if (l>r) std::swap(l,r);\n        const auto actual=idx.arg_extremum(l,r);\n\
    \        if (l==r) { assert(!actual && idx.extremum(l,r)==nullptr); continue;\
    \ }\n        int best=l;\n        for (int i=l+1;i<r;++i) {\n            if (cmp(a[i],a[best])\
    \ || (Tie==ExtremumTie::latest && !cmp(a[best],a[i])))\n                best=i;\n\
    \        }\n        assert(actual==best && idx.extremum(l,r)==&idx.values()[best]\
    \ && idx.values()[best]==a[best]);\n    }\n}\n\nint main() {\n    std::mt19937\
    \ rng(10155347);\n    for (int i=0;i<400;++i) {\n        const int n=rng()%620;\n\
    \        std::vector<int> a(n);\n        for (int& x:a) x=rng()%25;\n        if\
    \ (i%3==0 && n>1) {\n            a[0]=std::numeric_limits<int>::min();\n     \
    \       a[n-1]=std::numeric_limits<int>::max();\n        }\n        using E=ExtremumTie;\n\
    \        trial<int,std::less<int>,E::earliest>(a,{},rng,350);\n        trial<int,std::less<int>,E::latest>(a,{},rng,350);\n\
    \        trial<int,std::greater<int>,E::earliest>(a,{},rng,350);\n        trial<int,std::greater<int>,E::latest>(a,{},rng,350);\n\
    \    }\n    const auto cmp=[](const std::string& a,const std::string& b){return\
    \ a.size()<b.size();};\n    const std::vector<std::string> words(321,\"xy\");\n\
    \    trial<std::string,decltype(cmp),ExtremumTie::earliest>(words,cmp,rng,3000);\n\
    \    trial<std::string,decltype(cmp),ExtremumTie::latest>(words,cmp,rng,3000);\n\
    \    const RangeExtremumIndex<int> idx;\n    try { (void)idx.arg_extremum(0,1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)idx.arg_extremum(1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)idx.arg_extremum(-1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n\n    std::cout<<\"\
    566000 arg-extrema\\n\";\n}\n"
  dependsOn:
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: tests/range_extremum_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/range_extremum_index.cpp
layout: document
redirect_from:
- /library/tests/range_extremum_index.cpp
- /library/tests/range_extremum_index.cpp.html
title: tests/range_extremum_index.cpp
---
