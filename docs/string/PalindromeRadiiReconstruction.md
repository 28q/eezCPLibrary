---
title: 回文半径からの整数列の復元
documentation_of: ../../daily/string/PalindromeRadiiReconstruction.hpp
---

## 問題

各位置を中心とする奇数長・偶数長の最大回文の半径に対して、両方を満たす整数列を求める。
そのような列が存在しない場合は判定する。

## API

- `eez::daily::reconstruct_palindrome_radii(odd, even)`：同じ長さの `span<const size_t>` を2つ渡す。
  実現できなければ `nullopt`、できれば0始まりのラベル列 `vector<int32_t>` を返す。
  回文であることだけでなく、指定半径を超える回文がないことも要求する。
- `odd[i]` は位置 $i$ を中心とし、中心を含む半径。最大長は $$2\,odd[i]-1$$。
- `even[i]` は位置 $i-1$ と $i$ の間を中心とし、片側の長さ。最大長は $$2\,even[i]$$。`even` も長さ $N$ で、先頭の `even[0]` は $N>0$ なら必ず0。
  `Manacher::odd()` と `Manacher::even()` の結果はそのまま渡せる。
- 長さ不一致や不正な半径では `nullopt`。空配列2つは空の列を返す。ラベル数の最小化は行わない。長さが `INT32_MAX` を超えると `length_error`。

~~~cpp
#include "daily/string/PalindromeRadiiReconstruction.hpp"
#include <cassert>
int main() {
    const std::size_t odd[]{1, 2, 1}, even[]{0, 0, 0};
    const auto a = eez::daily::reconstruct_palindrome_radii(odd, even);
    assert(a && (*a)[0] == (*a)[2] && (*a)[0] != (*a)[1]);
}
~~~

## 計算量

既知の最右回文の内側は反射で処理する。そこから右端を延ばす文字一致を Union-Find でまとめる。
強制された同値類ごとに別のラベルを付け、Manacher で最大半径を照合する。

長さ $N$ に対して時間 $O(N\alpha(N))$、追加空間 $O(N)$。
