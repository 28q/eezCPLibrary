---
title: 最長増加部分列（LIS）の長さと復元
documentation_of: ../../daily/algorithm/LongestIncreasingSubsequence.hpp
---

数列に対して、最長増加部分列を一つと、各位置を末尾とする増加部分列の最長長を求める。
選ぶ添字は増加する必要がありますが、連続している必要はありません。

## API

名前空間は `eez::daily`。

- `lis_length(a, order=LisOrder::strict, less={})`：最長部分列の長さ $L$ を返す。
- `longest_increasing_subsequence(a, order, less)`：`indices` は有効な解一つの元の添字（昇順）。`ending_length[i]` は位置 $i$ を**最後に必ず使う**解の最長長。空列なら両方とも空。
- 既定は狭義増加（同値は伸ばさない）。`LisOrder::nondecreasing` は同値を許す。`std::greater<>{}` なら狭義減少・広義非増加。最適解が複数ある場合、辞書順最小などは保証しない。比較関数は狭義弱順序で、比較・長さの取得・添字アクセスは定数時間とします。

~~~cpp
#include "daily/algorithm/LongestIncreasingSubsequence.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{3,1,1,2};
    auto r=longest_increasing_subsequence(a,LisOrder::nondecreasing);
    assert(lis_length(a)==2);
    assert((r.indices==std::vector<std::size_t>{1,2,3}));
    assert((r.ending_length==std::vector<std::size_t>{1,1,2,3}));
}
~~~

## 計算量

各長さについて、指定された比較順で末尾が最小の候補を持ちます。狭義は lower bound、広義は upper bound で延長位置を探します。時間 $O(N\log L)$（$L=1$ なら線形、空列は定数時間）。長さのみは作業領域 $O(L)$、復元は直前の候補を記録するため $O(N)$。

## 検証

[Library Checker: Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) の公式生成 19 ケースをローカルの公式 checker で照合した（狭義・昇順の復元）。広義・降順や各位置で終わる長さは、全列挙と二次時間 DP による独立テストで検証した。
