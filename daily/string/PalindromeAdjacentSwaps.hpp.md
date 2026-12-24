---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_palindrome_adjacent_swaps.cpp
    title: tests/daily_palindrome_adjacent_swaps.cpp
  - icon: ':warning:'
    path: tests/daily_palindrome_swap_composition.cpp
    title: tests/daily_palindrome_swap_composition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAdjacentSwaps.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#line 8 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <limits>\n#line 10 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#line 16 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n\n\
    namespace eez::daily {\n\nstruct PalindromeAdjacentSwaps {\n    std::uint64_t\
    \ swaps;\n    std::vector<std::size_t> source_indices;\n};\n\nnamespace palindrome_swaps_detail\
    \ {\ntemplate<class Get>\nstd::optional<PalindromeAdjacentSwaps> solve(std::size_t\
    \ n,Get get) {\n    using U=std::uint64_t;\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if (n>1) {\n        const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n        if (a>std::numeric_limits<U>::max()/b)\n\
    \            throw std::length_error(\"possible adjacent swap count exceeds uint64\"\
    );\n    }\n    std::vector<std::size_t> mate(n),ids(n);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto a,auto b) {\n        const auto\
    \ x=get(a),y=get(b);\n        return x==y?a<b:x<y;\n    });\n    bool has_center=false;\n\
    \    for (std::size_t l=0;l<n;) {\n        auto r=l+1;\n        while (r<n &&\
    \ get(ids[l])==get(ids[r])) ++r;\n        if ((r-l)%2) {\n            if (has_center)\
    \ return std::nullopt;\n            has_center=true;\n        }\n        for (auto\
    \ k=l;k<r;++k) mate[ids[k]]=ids[r-1-(k-l)];\n        l=r;\n    }\n    std::size_t\
    \ left=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (i<mate[i]) {\n   \
    \         ids[left]=i;\n            ids[n-1-left]=mate[i];\n            ++left;\n\
    \        } else if (i==mate[i]) ids[n/2]=i;\n    }\n    return PalindromeAdjacentSwaps{inversion_count(ids),std::move(ids)};\n\
    }\n} // namespace palindrome_swaps_detail\n\ninline std::optional<PalindromeAdjacentSwaps>\
    \ palindrome_adjacent_swaps(std::string_view s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t\
    \ i) {\n        return static_cast<unsigned char>(s[i]);\n    });\n}\ntemplate<std::integral\
    \ T,std::size_t E>\nstd::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::span<T,E>\
    \ s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i)\
    \ { return s[i]; });\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAdjacentSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html\n\
    #include \"../algorithm/InversionCount.hpp\"\n#include <algorithm>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PalindromeAdjacentSwaps\
    \ {\n    std::uint64_t swaps;\n    std::vector<std::size_t> source_indices;\n\
    };\n\nnamespace palindrome_swaps_detail {\ntemplate<class Get>\nstd::optional<PalindromeAdjacentSwaps>\
    \ solve(std::size_t n,Get get) {\n    using U=std::uint64_t;\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if (n>1) {\n        const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n        if (a>std::numeric_limits<U>::max()/b)\n\
    \            throw std::length_error(\"possible adjacent swap count exceeds uint64\"\
    );\n    }\n    std::vector<std::size_t> mate(n),ids(n);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto a,auto b) {\n        const auto\
    \ x=get(a),y=get(b);\n        return x==y?a<b:x<y;\n    });\n    bool has_center=false;\n\
    \    for (std::size_t l=0;l<n;) {\n        auto r=l+1;\n        while (r<n &&\
    \ get(ids[l])==get(ids[r])) ++r;\n        if ((r-l)%2) {\n            if (has_center)\
    \ return std::nullopt;\n            has_center=true;\n        }\n        for (auto\
    \ k=l;k<r;++k) mate[ids[k]]=ids[r-1-(k-l)];\n        l=r;\n    }\n    std::size_t\
    \ left=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (i<mate[i]) {\n   \
    \         ids[left]=i;\n            ids[n-1-left]=mate[i];\n            ++left;\n\
    \        } else if (i==mate[i]) ids[n/2]=i;\n    }\n    return PalindromeAdjacentSwaps{inversion_count(ids),std::move(ids)};\n\
    }\n} // namespace palindrome_swaps_detail\n\ninline std::optional<PalindromeAdjacentSwaps>\
    \ palindrome_adjacent_swaps(std::string_view s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t\
    \ i) {\n        return static_cast<unsigned char>(s[i]);\n    });\n}\ntemplate<std::integral\
    \ T,std::size_t E>\nstd::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::span<T,E>\
    \ s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i)\
    \ { return s[i]; });\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/string/PalindromeAdjacentSwaps.hpp
  requiredBy:
  - tests/daily_palindrome_adjacent_swaps.cpp
  - tests/daily_palindrome_swap_composition.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeAdjacentSwaps.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u306B\u3088\u308B\u56DE\u6587\u306E\u6700\u5C0F\u69CB\
  \u7BC9"
---

## 問題

バイト列または整数列に対して、隣接する要素の交換で**いずれかの回文**にするための最小回数と、その回文を求める。[LeetCode 2193](https://leetcode.com/problems/minimum-number-of-moves-to-make-palindrome/) はこの最小回数を尋ねる例。既に目標列 $Q$ が指定されている場合は、回文を選び直さず [隣接交換距離](AdjacentSwapStringDistance.hpp.html) を使う。

## API

- `palindrome_adjacent_swaps(s)`：`std::string_view` のバイト列または整数型の `std::span` を渡す。回文にできない（出現数が奇数の値が2種類以上）ときは `std::nullopt`。NUL を含む列は長さ付きビューで渡せる。
- `swaps` は最小回数。`source_indices[j]` は回文の第 $j$ 要素に対応する入力の0始まり添字。この並びで回文を復元できる。返すのは最小交換回数を達成する一例で、個々の交換操作や辞書順最小の回文は保証しない。
- 空列では費用0、添字列も空。入力長から計算した上界 $N(N-1)/2$ が符号なし64ビットに収まらなければ、個別の答えによらず `std::length_error`。

### 現在位置での交換手順も必要なとき

`source_indices` は**元の添字**であり、そのまま交換位置には使えない。元の添字列 $0,1,\ldots,N-1$ をこの順列へ動かす [FixedStrideSwapPlan](../algorithm/FixedStrideSwapPlan.hpp.html) を、距離 1 で作るとよい。復元先は既に選んだ最適回文であり、元の添字を使うので同じ値があっても対応を取り違えない。

~~~cpp
#include "daily/string/PalindromeAdjacentSwaps.hpp"
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::string s="aabb";
    auto p=palindrome_adjacent_swaps(s);
    assert(p && p->swaps==2);
    std::vector<std::size_t> id(s.size());
    std::iota(id.begin(),id.end(),std::size_t{0});
    auto h=FixedStrideSwapPlan::build(id,p->source_indices,1);
    assert(h && h->count()==p->swaps);
    h->for_each_swap([&](auto i,auto j){ std::swap(s[i],s[j]); });
    assert(std::equal(s.begin(),s.end(),s.rbegin()));
}
~~~

この追加の計算も $O(N\log N)$ 時間・$O(N)$ 領域。圧縮手順は高々 $N$ 本の `runs()` で表せる。各交換を列挙するときだけ、最小交換数 $K$ に応じて $O(K)$ 時間が加わる。

## 計算量

列の長さを $N$ として時間 $O(N\log N)$、追加領域 $O(N)$。

同じ値の要素を元の順序のまま対応させれば、左右対称となる相手は値ごとの両端から決まる。2組を比べると、左の元添字が小さい組を外側に置いても、その2組に関する転倒数は増えない。この順序で回文を作り、元添字の転倒数を求める。
