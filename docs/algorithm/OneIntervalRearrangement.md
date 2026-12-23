---
title: 1 区間の反転・巡回シフトで 2 列を一致させる
documentation_of: ../../daily/algorithm/OneIntervalRearrangement.hpp
---

列 $P,Q$ が与えられる。$P$ の連続する部分だけを逆順にして $Q$ になる区間を求める。
区間が指定されている場合には、その区間を何個左に巡回シフトすれば $Q$ になるかをすべて求める。
値の重複を許す。区間 $[l,r)$ はすべて 0 始まりの半開区間。

**例**：`P = [7,1,2,1,2,8]`、`Q = [7,2,1,2,1,8]`。
最短の反転区間は $[1,5)$。同じ区間の左シフトでは $1$ 個と $3$ 個の両方が解になる。

## API

名前空間は `eez::daily`。入力には `std::vector`、`std::array`、`std::string` など、
`size()` と添字アクセスをもつ列を渡す。値の等値比較のみを使い、入力は変更しない。

| 関数 | 戻り値 |
| --- | --- |
| `one_reversal(p,q)` | 反転で一致する最短の $[l,r)$ を `optional<pair<size_t,size_t>>` で返す。一致済みなら $[0,0)$、不可能なら `nullopt`。 |
| `one_reversal_of_length(p,q,k)` | **ちょうど** $k$ 要素を反転する解のうち、最も左の区間。同じ列でも長さ $k$ の回文がなければ `nullopt`。$k>N$ も `nullopt`。 |
| `interval_rotation_shifts(p,q,l,r)` | 指定区間を左シフトして一致する量を `vector<size_t>` に昇順で返す。$m=r-l>0$ では $0\le s<m$。空区間で一致済みなら `{0}`。 |

長さが異なれば反転は `nullopt`、シフトは空ベクトル。シフトでは区間外も照合するため、
区間内が一致しても区間外に相違があれば解なし。
$[l,r)$ が $P$ 上の正しい区間でない場合は、長さ比較より先に `std::out_of_range`。

## 使用例

```cpp
#include "daily/algorithm/OneIntervalRearrangement.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{7,1,2,1,2,8}, q{7,2,1,2,1,8};
    const auto rev = one_reversal(p, q);
    assert(rev && rev->first == 1 && rev->second == 5);
    auto copy = p;
    std::reverse(copy.begin() + rev->first, copy.begin() + rev->second);
    assert(copy == q);
    assert(!one_reversal_of_length(p, q, 3));
    auto shifts = interval_rotation_shifts(p, q, 1, 5);
    assert((shifts == std::vector<std::size_t>{1, 3}));
}
```

## 判定の根拠と計算量

- **反転**：一致しない最初と最後の要素を覆う最小区間を $[a,b)$ とする。
  反転で一致する区間の端が $a$ より左なら、その位置と対になる右端の値は等しく、両端とも変わらない。
  この対を順に除くと、どの解も $[a,b)$ に縮む。ここを逆向きに照合すれば必要十分で、時間 $O(N)$、補助領域 $O(1)$。
- **長さを指定した反転**：$P\ne Q$ なら $[a,b)$ の両端を同数だけ広げる候補しかない。
  $P=Q$ では反転区間が回文であることが必要十分なので、[Manacher](../string/Manacher.hpp.html) で長さ $k$ の回文を探す。
  時間 $O(N)$。補助領域は通常 $O(1)$、一致済みで $k\ge 2$ の場合のみ $O(N)$。
- **指定区間の左シフト**：$P[l,r)$ の直後に同じ区間の先頭 $m-1$ 要素が続くとみなし、$Q[l,r)$ を [KMP](../string/PrefixFunction.hpp.html) で照合する。見つかった開始位置がシフト量になる。
  時間 $O(N)$、作業領域 $O(m)$。要素を 2 周分コピーしない。区間自体を探す API ではない。
