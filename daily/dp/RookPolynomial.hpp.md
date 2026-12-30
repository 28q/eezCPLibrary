---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rook_polynomial.cpp
    title: tests/daily_rook_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/RookPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RookPolynomial.hpp
  bundledCode: "#line 2 \"daily/dp/RookPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/RookPolynomial.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient k is the total product of weights over placements of k nonattacking\
    \ rooks.\n// Semiring multiplication must be commutative (the board may be transposed).\n\
    template<class Weight>\nstd::vector<Weight> rook_polynomial(std::span<const Weight>\
    \ board,std::size_t rows,\n                                    std::size_t cols,std::size_t\
    \ max_states=1048576) {\n    if (cols&&rows>std::numeric_limits<std::size_t>::max()/cols)\n\
    \        throw std::length_error(\"rook board size\");\n    if (board.size()!=rows*cols)\
    \ throw std::invalid_argument(\"rook board shape\");\n    const auto width=std::min(rows,cols),height=std::max(rows,cols);\n\
    \    if (!width) return {Weight{1}};\n    if (width>=std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::length_error(\"rook board mask width\");\n    const auto states=std::size_t{1}<<width,full=states-1;\n\
    \    if (states>max_states) throw std::length_error(\"rook state budget\");\n\
    \    const bool transpose=rows<cols;\n    std::vector<Weight> dp(states),row(width);\n\
    \    dp[0]=Weight{1};\n    for (std::size_t r=0;r<height;++r) {\n        for (std::size_t\
    \ c=0;c<width;++c)\n            row[c]=transpose?board[c*cols+r]:board[r*cols+c];\n\
    \        for (std::size_t mask=states;mask-->0;) {\n            for (auto free=full^mask;free;free&=free-1)\
    \ {\n                const auto c=std::countr_zero(free);\n                const\
    \ auto next=mask|(std::size_t{1}<<c);\n                dp[next]=dp[next]+dp[mask]*row[c];\n\
    \            }\n        }\n    }\n    std::vector<Weight> out(width+1);\n    for\
    \ (std::size_t mask=0;mask<states;++mask) {\n        const auto k=std::popcount(mask);\n\
    \        out[k]=out[k]+dp[mask];\n    }\n    return out;\n}\n\n// Unweighted Ferrers\
    \ board: row i contains the prefix [0,row_lengths[i]).\ntemplate<class Count>\n\
    std::vector<Count> ferrers_rook_polynomial(std::vector<std::size_t> row_lengths)\
    \ {\n    std::sort(row_lengths.begin(),row_lengths.end());\n    const auto cap=row_lengths.empty()?0:std::min(row_lengths.size(),row_lengths.back());\n\
    \    std::vector<Count> dp(cap+1);\n    dp[0]=Count{1};\n    for (std::size_t\
    \ i=0;i<row_lengths.size();++i)\n        for (auto k=std::min({i+1,cap,row_lengths[i]});k>0;--k)\n\
    \            dp[k]=dp[k]+dp[k-1]*Count(row_lengths[i]-(k-1));\n    return dp;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RookPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/RookPolynomial.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    // Coefficient k is the total product of weights over placements of k nonattacking\
    \ rooks.\n// Semiring multiplication must be commutative (the board may be transposed).\n\
    template<class Weight>\nstd::vector<Weight> rook_polynomial(std::span<const Weight>\
    \ board,std::size_t rows,\n                                    std::size_t cols,std::size_t\
    \ max_states=1048576) {\n    if (cols&&rows>std::numeric_limits<std::size_t>::max()/cols)\n\
    \        throw std::length_error(\"rook board size\");\n    if (board.size()!=rows*cols)\
    \ throw std::invalid_argument(\"rook board shape\");\n    const auto width=std::min(rows,cols),height=std::max(rows,cols);\n\
    \    if (!width) return {Weight{1}};\n    if (width>=std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::length_error(\"rook board mask width\");\n    const auto states=std::size_t{1}<<width,full=states-1;\n\
    \    if (states>max_states) throw std::length_error(\"rook state budget\");\n\
    \    const bool transpose=rows<cols;\n    std::vector<Weight> dp(states),row(width);\n\
    \    dp[0]=Weight{1};\n    for (std::size_t r=0;r<height;++r) {\n        for (std::size_t\
    \ c=0;c<width;++c)\n            row[c]=transpose?board[c*cols+r]:board[r*cols+c];\n\
    \        for (std::size_t mask=states;mask-->0;) {\n            for (auto free=full^mask;free;free&=free-1)\
    \ {\n                const auto c=std::countr_zero(free);\n                const\
    \ auto next=mask|(std::size_t{1}<<c);\n                dp[next]=dp[next]+dp[mask]*row[c];\n\
    \            }\n        }\n    }\n    std::vector<Weight> out(width+1);\n    for\
    \ (std::size_t mask=0;mask<states;++mask) {\n        const auto k=std::popcount(mask);\n\
    \        out[k]=out[k]+dp[mask];\n    }\n    return out;\n}\n\n// Unweighted Ferrers\
    \ board: row i contains the prefix [0,row_lengths[i]).\ntemplate<class Count>\n\
    std::vector<Count> ferrers_rook_polynomial(std::vector<std::size_t> row_lengths)\
    \ {\n    std::sort(row_lengths.begin(),row_lengths.end());\n    const auto cap=row_lengths.empty()?0:std::min(row_lengths.size(),row_lengths.back());\n\
    \    std::vector<Count> dp(cap+1);\n    dp[0]=Count{1};\n    for (std::size_t\
    \ i=0;i<row_lengths.size();++i)\n        for (auto k=std::min({i+1,cap,row_lengths[i]});k>0;--k)\n\
    \            dp[k]=dp[k]+dp[k-1]*Count(row_lengths[i]-(k-1));\n    return dp;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/RookPolynomial.hpp
  requiredBy:
  - tests/daily_rook_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/RookPolynomial.hpp
layout: document
title: "Rook \u591A\u9805\u5F0F\uFF08\u884C\u30FB\u5217\u3092\u5171\u6709\u3057\u306A\
  \u3044\u30BB\u30EB\u9078\u629E\u306E\u500B\u6570\u5225\u91CD\u307F\u548C\uFF09"
---

## 問題

各マスに重みが付いた長方形盤面に対して、
同じ行・列にルークを二つ置かない配置の重みの総和を、置く個数ごとに求める。
一つの配置の重みは選んだマスの重みの積。重みがゼロのマスは置けないマスとして使える。

## API

- `rook_polynomial<Weight>(board, rows, cols, max_states=1048576)`:
  `board` は行優先で長さ `rows*cols`。返り値の長さは $\min(\texttt{rows},\texttt{cols})+1$ で、末尾の係数が $0$ でも省略しない。結果の添字 \\(k\\) が \\(k\\) 個置く配置の重みの総和。
  幅を小さくするため、必要に応じて盤面を転置する。重みは積が可換な半環で、ゼロ初期化と単位元 1 を使う。
- `ferrers_rook_polynomial<Count>(row_lengths)`:
  各行で先頭 row_lengths[i] マスだけが使える、重み 1 の盤面。
  行長の配列を値で受け取り、内部で昇順にする。未ソートでよい。返り値の長さは $K+1$（$K$ は行数と最大行長の小さい方、行がなければ $0$）。
  Count には非負整数からの変換・加算・乗算が必要。

空配置の重みは $1$。短辺が $0$ なら `{1}` だけを返す（形状は検査するが、状態数予算は不要）。盤面の形状が不正なら `std::invalid_argument`。
マス数の積やビット幅が表現範囲を超える場合、または状態数が予算を超える場合は `std::length_error`。
固定幅の整数型で、途中の個数や積がオーバーフローしないことは呼び出し側で確認する。

## 計算量

短辺 \\(W\\)、長辺 \\(H\\) で、一般の盤面は時間 \\(O(HW2^W)\\)、補助空間 \\(O(2^W)\\)。
各行につき列のマスクを降順に更新するので、一つの行に同じ反復でルークを二つ置くことはない。

Ferrers 盤面は行数 \\(N\\)、$$K=\min(N,\max_i \mathrm{row\_lengths}[i])$$ として、
時間 \\(O(N\log N+NK)\\)、DP 領域 $O(K)$（$K=0$ は定数）。入力を左辺値で渡す場合は、行長配列のコピーに $O(N)$ の追加領域が必要。
行長の昇順では、すでに使った列はすべて次の行でも使える範囲に含まれる。
そのため列の集合ではなく、使用済み列数だけを状態にできる。

## 使用例

~~~cpp
#include "daily/dp/RookPolynomial.hpp"
#include <cassert>
int main() {
    const int board[]={1,1,0,1};
    const auto p=eez::daily::rook_polynomial<int>(board,2,2);
    assert((p==std::vector<int>{1,3,1}));
}
~~~
