---
title: 転倒数と各位置の寄与
documentation_of: ../../daily/algorithm/InversionCount.hpp
---

数列 $a$ に対して、$i<j$ かつ $a_i>a_j$ となる添字対の総数と、各位置を左右の端とする対の個数を求める。

## API

名前空間は `eez::daily`。

- `inversion_count(a, less={})`：$i<j$ かつ `less(a[j],a[i])` を満たす対の総数を `std::uint64_t` で返す。同値の組は数えない。
- `inversion_profile(a, less={})`：`total` は同じ総数。
  `greater_before[i]` は $i$ より左で `less(a[i],a[j])` が真となる $j$ の数、
  `smaller_after[i]` は $i$ より右で `less(a[j],a[i])` が真となる $j$ の数。
- 入力は変更しない。降順を基準に数えるには `std::greater<>{}` を渡す。比較は狭義弱順序。正確な総数には `uint64_t` に収まることが必要です。範囲を超えても検査や例外はなく、`total` や `inversion_count` は $2^{64}$ を法とする値になります。
- 列全体を指定した比較順に整列する最小隣接交換回数は転倒数に等しい。多数の任意区間を照会する場合は `OfflineRangeInversions` を参照。

~~~cpp
#include "daily/algorithm/InversionCount.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{3,1,2,1};
    auto p=inversion_profile(a);
    assert(p.total==4 && inversion_count(a)==4);
    assert((p.greater_before==std::vector<std::size_t>{0,1,1,2}));
    assert((p.smaller_after==std::vector<std::size_t>{3,0,1,0}));
}
~~~

## 計算量

安定マージで右の要素を先に取ると、左に残った要素すべてと転倒する。左の要素を取ると、それまでに先に取った右の要素がその左端の寄与になる。どちらの API も時間 $O(N\log N)$、作業領域 $O(N)$。

## 検証

長さ 0〜8 の 3 値列を全列挙し、すべての添字対を直接数えた結果と一致。長さ 100,000 の逆順列でも総数 4,999,950,000 と両端の寄与を確認した。
