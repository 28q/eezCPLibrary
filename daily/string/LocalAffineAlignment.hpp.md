---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AffineGapAlignment.hpp
    title: "\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\u30D7\u8CBB\u7528\u3067\u306E\
      \u5927\u57DF\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_local_affine_alignment.cpp
    title: tests/daily_local_affine_alignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAffineAlignment.hpp
  bundledCode: "#line 2 \"daily/string/LocalAffineAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html\n\
    #line 2 \"daily/string/AffineGapAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class AlignmentColumn { pair, first_only, second_only\
    \ };\nstruct AffineGapCosts {\n    std::uint64_t mismatch, open, extend;\n};\n\
    struct AffineGapAlignment {\n    std::uint64_t cost;\n    std::vector<AlignmentColumn>\
    \ columns;\n};\n\n// A consecutive gap of length l costs open+(l-1)*extend.\n\
    inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view\
    \ b,\n                                               AffineGapCosts c, bool traceback\
    \ = true) {\n    using U = std::uint64_t;\n    using Row = std::array<U, 3>;\n\
    \    constexpr U inf = std::numeric_limits<U>::max();\n    const std::size_t n\
    \ = a.size(), m = b.size();\n    const U max_cost = std::max({c.mismatch, c.open,\
    \ c.extend});\n    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max()\
    \ ||\n        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost\
    \ - n)))\n        throw std::length_error(\"affine alignment length/cost overflow\"\
    );\n    std::vector<unsigned char> table;\n    if (traceback) {\n        if (n\
    \ + 1 > table.max_size() / (m + 1))\n            throw std::length_error(\"affine\
    \ alignment trace too large\");\n        table.resize((n + 1) * (m + 1));\n  \
    \  }\n    const Row unreachable{inf, inf, inf};\n    std::vector<Row> prev(m +\
    \ 1, unreachable), cur = prev;\n    const auto add = [&](U v, U x) { return v\
    \ == inf ? inf : v + x; };\n    for (std::size_t i = 0; i <= n; ++i) {\n     \
    \   for (std::size_t j = 0; j <= m; ++j) {\n            if (!i && !j) {\n    \
    \            cur[0] = {0, inf, inf};\n                continue;\n            }\n\
    \            unsigned char code = 0;\n            for (unsigned state = 0; state\
    \ < 3; ++state) {\n                cur[j][state] = inf;\n                if ((state\
    \ != 2 && !i) || (state != 1 && !j)) continue;\n                const Row& src\
    \ = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];\n          \
    \      for (unsigned from = 0; from < 3; ++from) {\n                    const\
    \ U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)\n           \
    \                                    : from == state ? c.extend : c.open;\n  \
    \                  if (const U x = add(src[from], delta); x < cur[j][state]) {\n\
    \                        cur[j][state] = x;\n                        code = static_cast<unsigned\
    \ char>((code & ~(3u << (2 * state))) | (from << (2 * state)));\n            \
    \        }\n                }\n            }\n            if (traceback) table[i\
    \ * (m + 1) + j] = code;\n        }\n        cur.swap(prev);\n    }\n    const\
    \ auto best = std::min_element(prev[m].begin(), prev[m].end());\n    AffineGapAlignment\
    \ out{*best, {}};\n    if (traceback) {\n        unsigned state = unsigned(best\
    \ - prev[m].begin());\n        for (std::size_t i = n, j = m; i || j;) {\n   \
    \         const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;\n  \
    \          out.columns.push_back(static_cast<AlignmentColumn>(state));\n     \
    \       if (state != 2) --i;\n            if (state != 1) --j;\n            state\
    \ = from;\n        }\n        std::reverse(out.columns.begin(), out.columns.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 10 \"daily/string/LocalAffineAlignment.hpp\"\
    \n#include <utility>\n#line 12 \"daily/string/LocalAffineAlignment.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct LocalAffineScore {\n    std::int64_t match=2,mismatch=-1;\n\
    \    std::int64_t operator()(unsigned char a,unsigned char b) const {\n      \
    \  return a==b ? match : mismatch;\n    }\n};\nstruct LocalAffineGaps {\n    std::int64_t\
    \ first_open=2,first_extend=1,second_open=2,second_extend=1;\n};\nstruct LocalAffineAlignment\
    \ {\n    std::int64_t score=0;\n    std::pair<std::size_t,std::size_t> first_range{},second_range{};\n\
    \    std::vector<AlignmentColumn> columns;\n};\n\ntemplate<class PairScore=LocalAffineScore>\n\
    LocalAffineAlignment local_affine_alignment(std::string_view a,std::string_view\
    \ b,\n                                           PairScore pair_score={},LocalAffineGaps\
    \ gap={},\n                                           bool traceback=true) {\n\
    \    using Id=std::size_t;\n    using I=std::int64_t;\n    constexpr I max_value=1000000000000LL;\n\
    \    const Id n=a.size(),m=b.size();\n    if (n>9000000 || m>9000000-n)\n    \
    \    throw std::length_error(\"local affine alignment length limit\");\n    for\
    \ (I x:{gap.first_open,gap.first_extend,gap.second_open,gap.second_extend})\n\
    \        if (x<0 || x>max_value) throw std::invalid_argument(\"local affine gap\
    \ cost outside [0,1e12]\");\n    LocalAffineAlignment out;\n    if (n==0 || m==0)\
    \ return out;\n\n    struct Entry { I score=0; std::uint32_t first=0,second=0;\
    \ };\n    using Row=std::array<Entry,3>;\n    std::vector<Row> previous(m+1),current(m+1);\n\
    \    std::vector<unsigned char> trace;\n    if (traceback) {\n        if (n+1>trace.max_size()/(m+1))\
    \ throw std::length_error(\"local affine alignment trace too large\");\n     \
    \   trace.resize((n+1)*(m+1));\n    }\n    unsigned end=3;\n    for (Id i=1;i<=n;++i)\
    \ {\n        current[0]={};\n        for (Id j=1;j<=m;++j) {\n            const\
    \ auto raw=pair_score(static_cast<unsigned char>(a[i-1]),static_cast<unsigned\
    \ char>(b[j-1]));\n            if (!std::in_range<I>(raw))\n                throw\
    \ std::invalid_argument(\"local affine pair score outside [-1e12,1e12]\");\n \
    \           const I gain=raw;\n            if (gain < -max_value || gain > max_value)\n\
    \                throw std::invalid_argument(\"local affine pair score outside\
    \ [-1e12,1e12]\");\n            unsigned code=0;\n            for (unsigned type=0;type<3;++type)\
    \ {\n                const auto& from=type==0 ? previous[j-1] : type==1 ? previous[j]\
    \ : current[j-1];\n                Entry best{};\n                unsigned pred=3;\n\
    \                if (!type && gain>0)\n                    best={gain,static_cast<std::uint32_t>(i-1),static_cast<std::uint32_t>(j-1)};\n\
    \                for (unsigned k=0;k<3;++k) if (from[k].score>0) {\n         \
    \           const I change=type==0 ? gain :\n                        type==1 ?\
    \ -(k==type ? gap.first_extend : gap.first_open)\n                           \
    \     : -(k==type ? gap.second_extend : gap.second_open);\n                  \
    \  const I value=from[k].score+change;\n                    if (value>best.score)\
    \ {\n                        best={value,from[k].first,from[k].second};\n    \
    \                    pred=k;\n                    }\n                }\n     \
    \           current[j][type]=best;\n                code|=pred<<(2*type);\n  \
    \              if (best.score>out.score) {\n                    out.score=best.score;\n\
    \                    out.first_range={best.first,i};\n                    out.second_range={best.second,j};\n\
    \                    end=type;\n                }\n            }\n           \
    \ if (traceback) trace[i*(m+1)+j]=static_cast<unsigned char>(code);\n        }\n\
    \        current.swap(previous);\n    }\n\n    if (traceback && end!=3) {\n  \
    \      Id i=out.first_range.second,j=out.second_range.second;\n        for (unsigned\
    \ type=end;type!=3;) {\n            out.columns.push_back(static_cast<AlignmentColumn>(type));\n\
    \            const unsigned pred=(trace[i*(m+1)+j]>>(2*type))&3u;\n          \
    \  if (type!=2) --i;\n            if (type!=1) --j;\n            type=pred;\n\
    \        }\n        std::reverse(out.columns.begin(),out.columns.end());\n   \
    \ }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAffineAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html\n\
    #include \"AffineGapAlignment.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct LocalAffineScore\
    \ {\n    std::int64_t match=2,mismatch=-1;\n    std::int64_t operator()(unsigned\
    \ char a,unsigned char b) const {\n        return a==b ? match : mismatch;\n \
    \   }\n};\nstruct LocalAffineGaps {\n    std::int64_t first_open=2,first_extend=1,second_open=2,second_extend=1;\n\
    };\nstruct LocalAffineAlignment {\n    std::int64_t score=0;\n    std::pair<std::size_t,std::size_t>\
    \ first_range{},second_range{};\n    std::vector<AlignmentColumn> columns;\n};\n\
    \ntemplate<class PairScore=LocalAffineScore>\nLocalAffineAlignment local_affine_alignment(std::string_view\
    \ a,std::string_view b,\n                                           PairScore\
    \ pair_score={},LocalAffineGaps gap={},\n                                    \
    \       bool traceback=true) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n\
    \    constexpr I max_value=1000000000000LL;\n    const Id n=a.size(),m=b.size();\n\
    \    if (n>9000000 || m>9000000-n)\n        throw std::length_error(\"local affine\
    \ alignment length limit\");\n    for (I x:{gap.first_open,gap.first_extend,gap.second_open,gap.second_extend})\n\
    \        if (x<0 || x>max_value) throw std::invalid_argument(\"local affine gap\
    \ cost outside [0,1e12]\");\n    LocalAffineAlignment out;\n    if (n==0 || m==0)\
    \ return out;\n\n    struct Entry { I score=0; std::uint32_t first=0,second=0;\
    \ };\n    using Row=std::array<Entry,3>;\n    std::vector<Row> previous(m+1),current(m+1);\n\
    \    std::vector<unsigned char> trace;\n    if (traceback) {\n        if (n+1>trace.max_size()/(m+1))\
    \ throw std::length_error(\"local affine alignment trace too large\");\n     \
    \   trace.resize((n+1)*(m+1));\n    }\n    unsigned end=3;\n    for (Id i=1;i<=n;++i)\
    \ {\n        current[0]={};\n        for (Id j=1;j<=m;++j) {\n            const\
    \ auto raw=pair_score(static_cast<unsigned char>(a[i-1]),static_cast<unsigned\
    \ char>(b[j-1]));\n            if (!std::in_range<I>(raw))\n                throw\
    \ std::invalid_argument(\"local affine pair score outside [-1e12,1e12]\");\n \
    \           const I gain=raw;\n            if (gain < -max_value || gain > max_value)\n\
    \                throw std::invalid_argument(\"local affine pair score outside\
    \ [-1e12,1e12]\");\n            unsigned code=0;\n            for (unsigned type=0;type<3;++type)\
    \ {\n                const auto& from=type==0 ? previous[j-1] : type==1 ? previous[j]\
    \ : current[j-1];\n                Entry best{};\n                unsigned pred=3;\n\
    \                if (!type && gain>0)\n                    best={gain,static_cast<std::uint32_t>(i-1),static_cast<std::uint32_t>(j-1)};\n\
    \                for (unsigned k=0;k<3;++k) if (from[k].score>0) {\n         \
    \           const I change=type==0 ? gain :\n                        type==1 ?\
    \ -(k==type ? gap.first_extend : gap.first_open)\n                           \
    \     : -(k==type ? gap.second_extend : gap.second_open);\n                  \
    \  const I value=from[k].score+change;\n                    if (value>best.score)\
    \ {\n                        best={value,from[k].first,from[k].second};\n    \
    \                    pred=k;\n                    }\n                }\n     \
    \           current[j][type]=best;\n                code|=pred<<(2*type);\n  \
    \              if (best.score>out.score) {\n                    out.score=best.score;\n\
    \                    out.first_range={best.first,i};\n                    out.second_range={best.second,j};\n\
    \                    end=type;\n                }\n            }\n           \
    \ if (traceback) trace[i*(m+1)+j]=static_cast<unsigned char>(code);\n        }\n\
    \        current.swap(previous);\n    }\n\n    if (traceback && end!=3) {\n  \
    \      Id i=out.first_range.second,j=out.second_range.second;\n        for (unsigned\
    \ type=end;type!=3;) {\n            out.columns.push_back(static_cast<AlignmentColumn>(type));\n\
    \            const unsigned pred=(trace[i*(m+1)+j]>>(2*type))&3u;\n          \
    \  if (type!=2) --i;\n            if (type!=1) --j;\n            type=pred;\n\
    \        }\n        std::reverse(out.columns.begin(),out.columns.end());\n   \
    \ }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AffineGapAlignment.hpp
  isVerificationFile: false
  path: daily/string/LocalAffineAlignment.hpp
  requiredBy:
  - tests/daily_local_affine_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LocalAffineAlignment.hpp
layout: document
title: "\u30D0\u30A4\u30C8\u5217\u306E\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\u30D7\
  \u5C40\u6240\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
---

## 問題

2つのバイト列と、文字を対応させる得点およびギャップの費用に対して、両列から連続区間を1つずつ選ぶ。
区間内の文字を順番に対応させ、得点からギャップの費用を引いた値が最大になる整列と対象区間を求める。
両区間を空にする得点0の解も許す。

## API

- `eez::daily::local_affine_alignment(a,b,pair_score={},gap={},traceback=true)`。`pair_score(x,y)` は2つの `unsigned char` を受け取り、`int` や `int64_t` などの整数得点を返す。既定の一致は2、不一致は−1。
- `LocalAffineGaps{first_open,first_extend,second_open,second_extend}` は`first_*` は第1列だけ、`second_*` は第2列だけの文字を消費する列の費用。長さ $L$ の連続ギャップには `open` と $(L-1)$ 回の `extend` を課す。ギャップの側が変わると開き直す。
- 返値は `score`、0始まり半開区間の `first_range,second_range` と `columns`。列は `AlignmentColumn::pair`、`first_only`、`second_only`。`traceback=false` では `columns` が空になるが、区間と得点は返る。同点の最適解ではいずれか1つを選ぶ。
- 最大得点が0なら空区間2つを返す。得点は $[-10^{12},10^{12}]$、ギャップ費用は $[0,10^{12}]$。得点・ギャップ費用の範囲外は `std::invalid_argument`。合計長が $9\times10^6$ を超える場合は `std::length_error`。

~~~cpp
#include "daily/string/LocalAffineAlignment.hpp"
#include <cassert>
int main() {
    const auto v=eez::daily::local_affine_alignment("xxABC","ABCyy");
    assert(v.score==6 && v.first_range.first==2 && v.second_range.second==3);
}
~~~

## 計算量

任意の位置から整列を開始できる動的計画法。最後の列が文字対か、どちらの側のギャップかを状態とする。
両列の長さを $N,M$ として、非空の場合、得点関数をちょうど $NM$ 回呼ぶ。1回にかかる時間を最低1単位として $T$ とすると時間 $O(NMT)$。空間は復元ありで $O(NM)$、なしで $O(M)$。一方が空なら、得点関数を使わず定数時間・領域で返る。

参考：[Smith–Waterman の局所整列](https://doi.org/10.1016/0022-2836(81)90087-5)、[Gotoh のアフィンギャップ](https://doi.org/10.1016/0022-2836(82)90398-9)。
