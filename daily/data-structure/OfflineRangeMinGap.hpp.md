---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_allocation_and_retro.cpp
    title: tests/daily_allocation_and_retro.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMinGap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMinGap.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMinGap.hpp.html\n\
    #line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n#line 6 \"daily/data-structure/OfflineRangeMinGap.hpp\"\
    \n#include <cstdint>\n#include <iterator>\n#include <optional>\n#include <set>\n\
    #line 11 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n#include <stdexcept>\n\
    #include <tuple>\n#line 15 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n\n\
    namespace eez::daily {\n\nstruct RangeMinGapAnswer {\n    std::uint64_t gap;\n\
    \    int first,second;\n    bool operator==(const RangeMinGapAnswer&) const=default;\n\
    };\n\n// Minimum absolute difference of two distinct positions in each range.\n\
    // Among optimum pairs returns the lexicographically first sorted index pair.\n\
    inline std::vector<std::optional<RangeMinGapAnswer>> offline_range_min_gap(\n\
    \    std::span<const std::int64_t> a,std::span<const std::pair<int,int>> ranges)\
    \ {\n    if (!std::in_range<int>(a.size())) throw std::length_error(\"range min\
    \ gap length\");\n    const int n=static_cast<int>(a.size());\n    for (const\
    \ auto& [l,r]:ranges)\n        if (l<0 || l>r || r>n) throw std::out_of_range(\"\
    range min gap interval\");\n    using Entry=std::pair<std::int64_t,int>;\n   \
    \ using Gap=std::tuple<std::uint64_t,int,int>;\n    auto gap=[](Entry a,Entry\
    \ b) -> Gap {\n        return {std::uint64_t(b.first)-std::uint64_t(a.first),\n\
    \                std::min(a.second,b.second),std::max(a.second,b.second)};\n \
    \   };\n    std::set<Entry> entries;\n    std::set<Gap> gaps;\n    auto insert=[&](int\
    \ i) {\n        auto it=entries.emplace(a[i],i).first,succ=std::next(it);\n  \
    \      if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n    \
    \        if (succ!=entries.end()) gaps.erase(gap(*prev,*succ));\n            gaps.insert(gap(*prev,*it));\n\
    \        }\n        if (succ!=entries.end()) gaps.insert(gap(*it,*succ));\n  \
    \  };\n    auto erase=[&](int i) {\n        auto it=entries.find({a[i],i}),succ=std::next(it);\n\
    \        if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n  \
    \          gaps.erase(gap(*prev,*it));\n            if (succ!=entries.end()) gaps.insert(gap(*prev,*succ));\n\
    \        }\n        if (succ!=entries.end()) gaps.erase(gap(*it,*succ));\n   \
    \     entries.erase(it);\n    };\n    int l=0,r=0;\n    std::vector<std::optional<RangeMinGapAnswer>>\
    \ answers(ranges.size());\n    for (auto i:mo_order(n,ranges)) {\n        auto\
    \ [ql,qr]=ranges[i];\n        while (l>ql) insert(--l);\n        while (r<qr)\
    \ insert(r++);\n        while (l<ql) erase(l++);\n        while (r>qr) erase(--r);\n\
    \        if (!gaps.empty()) {\n            auto [d,x,y]=*gaps.begin();\n     \
    \       answers[i]=RangeMinGapAnswer{d,x,y};\n        }\n    }\n    return answers;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMinGap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMinGap.hpp.html\n\
    #include \"../algorithm/MoOrder.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <iterator>\n#include <optional>\n#include <set>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RangeMinGapAnswer {\n  \
    \  std::uint64_t gap;\n    int first,second;\n    bool operator==(const RangeMinGapAnswer&)\
    \ const=default;\n};\n\n// Minimum absolute difference of two distinct positions\
    \ in each range.\n// Among optimum pairs returns the lexicographically first sorted\
    \ index pair.\ninline std::vector<std::optional<RangeMinGapAnswer>> offline_range_min_gap(\n\
    \    std::span<const std::int64_t> a,std::span<const std::pair<int,int>> ranges)\
    \ {\n    if (!std::in_range<int>(a.size())) throw std::length_error(\"range min\
    \ gap length\");\n    const int n=static_cast<int>(a.size());\n    for (const\
    \ auto& [l,r]:ranges)\n        if (l<0 || l>r || r>n) throw std::out_of_range(\"\
    range min gap interval\");\n    using Entry=std::pair<std::int64_t,int>;\n   \
    \ using Gap=std::tuple<std::uint64_t,int,int>;\n    auto gap=[](Entry a,Entry\
    \ b) -> Gap {\n        return {std::uint64_t(b.first)-std::uint64_t(a.first),\n\
    \                std::min(a.second,b.second),std::max(a.second,b.second)};\n \
    \   };\n    std::set<Entry> entries;\n    std::set<Gap> gaps;\n    auto insert=[&](int\
    \ i) {\n        auto it=entries.emplace(a[i],i).first,succ=std::next(it);\n  \
    \      if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n    \
    \        if (succ!=entries.end()) gaps.erase(gap(*prev,*succ));\n            gaps.insert(gap(*prev,*it));\n\
    \        }\n        if (succ!=entries.end()) gaps.insert(gap(*it,*succ));\n  \
    \  };\n    auto erase=[&](int i) {\n        auto it=entries.find({a[i],i}),succ=std::next(it);\n\
    \        if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n  \
    \          gaps.erase(gap(*prev,*it));\n            if (succ!=entries.end()) gaps.insert(gap(*prev,*succ));\n\
    \        }\n        if (succ!=entries.end()) gaps.erase(gap(*it,*succ));\n   \
    \     entries.erase(it);\n    };\n    int l=0,r=0;\n    std::vector<std::optional<RangeMinGapAnswer>>\
    \ answers(ranges.size());\n    for (auto i:mo_order(n,ranges)) {\n        auto\
    \ [ql,qr]=ranges[i];\n        while (l>ql) insert(--l);\n        while (r<qr)\
    \ insert(r++);\n        while (l<ql) erase(l++);\n        while (r>qr) erase(--r);\n\
    \        if (!gaps.empty()) {\n            auto [d,x,y]=*gaps.begin();\n     \
    \       answers[i]=RangeMinGapAnswer{d,x,y};\n        }\n    }\n    return answers;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflineRangeMinGap.hpp
  requiredBy:
  - tests/daily_allocation_and_retro.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OfflineRangeMinGap.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u4E8C\u8981\u7D20\u306E\u6700\u5C0F\u5DEE\u3068\u4F4D\
  \u7F6E"
---

整数列 $a$ と複数の区間 $[l,r)$ が与えられる。
各区間から異なる二つの位置を選び、絶対差 $\lvert a_i-a_j\rvert$ の最小値と、
その差を達成する位置の組を求める。

## API

- `offline_range_min_gap(a,ranges)`：`std::int64_t` の列と、`pair<int,int>` の区間列を渡します。
  区間は $0\le l\le r\le N$ の半開区間です。
- 戻り値は照会順の `vector<optional<RangeMinGapAnswer>>`。各答えには差 `gap` と、元の列での昇順の位置 `first`、`second` が入ります。
- 最小差を達成する組が複数なら位置の組の辞書順最小。長さが $2$ 未満なら `nullopt`。

同じ値が異なる位置に現れれば差は $0$。
差には符号なし 64 ビットを用い、入力の最小値と最大値の差も表せる。
入力は静的。Mo の順序で区間を動かし、値順・位置順で隣り合う組だけを管理する。
差が $0$ のとき必要なのは各同値群の先頭二つ。
最小差が正のときは窓内に同値がないので、最適組は値順で隣り合います。

## 計算量

区間の端の追加・削除回数を $M$ とすると
時間 $O(Q\log Q+M\log N)$、領域 $O(N+Q)$。$N\le1$ なら窓の端の操作は1回あたり定数時間。
$Q\ge1$ なら、窓の端を動かす回数は $M=O(N\sqrt Q)$。照会が $1$ 件のとき整列は定数時間で、照会なしなら定数時間で終了する。
