---
title: 1 要素を列の先頭・末尾に移す最小回数
documentation_of: ../../daily/algorithm/MoveToEndTransform.hpp
---

## 問題

列 $P,Q$ が与えられる。1 回で $P$ の好きな位置から 1 要素を抜き、先頭または末尾に挿し直せる。他の要素の順序は変わらない。$P$ を $Q$ にできるか、可能なら最小回数と操作列を求める。重複する値があってよい。

- **先頭のみ / 末尾のみ**：片方向の操作だけで最短化する。
- **両端**：各操作で先頭か末尾かを選ぶ。どちらか一方向だけを使うより短い場合がある。
- **方向別の上限**：先頭へ $F$ 回以下、末尾へ $B$ 回以下で可能かを判定する。両方向の回数のトレードオフも列挙できる。

これは隣接交換の回数ではない。先頭へ移すなら、移動前の位置によらず 1 回と数える。

## 使用例

~~~cpp
#include "daily/algorithm/MoveToEndTransform.hpp"
#include <cassert>
#include <vector>

int main() {
    using T = eez::daily::MoveToEndTransform;
    const std::vector<int> p{5, 2, 3, 4, 1}, q{1, 2, 3, 4, 5};
    const T t(p, q);
    assert(t.front_count() == 4 && t.back_count() == 4);
    assert(t.either_count() == 2);
    assert(t.reachable_with_limits(1, 1) && !t.reachable_with_limits(0, 1));
    auto plan = t.either_plan().value();
    auto a = p;
    for (auto op : plan.moves) {
        // current_index は各操作の直前の位置。original_index は元の P 内の位置。
        int v = a[op.current_index];
        a.erase(a.begin() + op.current_index);
        a.insert(op.to == T::End::front ? a.begin() : a.end(), v);
    }
    assert(a == q); // 1 を先頭へ、5 を末尾へ。erase/insert は例示用。
}
~~~

## API・計算量

名前空間は `eez::daily`。$N=\lvert P\rvert$、$D$ を異なる値の数とする。到達可能なとき、値 $x$ の出現回数を $f_x$ として $R=\sum_x f_x^2$ とおく。位置はすべて 0-indexed。呼び出し間で結果をキャッシュしない。

| API (`t` は構築後のオブジェクト) | 意味 | 時間 |
|---|---|---|
| `MoveToEndTransform t(p,q[,cmp])` | 値を順序圧縮し、長さと多重集合を比較 | $O(N\log D)$ |
| `t.reachable()` | 各方向に制限なく操作できるときの可否。先頭のみ、末尾のみ、両端のいずれでも同じ | $O(1)$ |
| `t.front_count()`, `t.back_count()` | 先頭のみ、末尾のみの最小回数 | $O(N)$ |
| `t.either_count()` | 両端を許す最小回数 | $O(N+R)$ |
| `t.front_plan()`, `t.back_plan()` | 指定した片方向の最短手順 | $O(N\log N)$ |
| `t.either_plan()` | 両端を許す最短手順 | $O(N\log N+R)$ |
| `t.reachable_with_limits(F,B)` | 方向別の上限を満たすか | $O(N)$ |
| `t.with_limits(F,B)` | その上限を満たす一例。回数最小とは限らない | $O(N\log N)$ |
| `t.pareto_counts()` | 非支配な (先頭回数, 末尾回数) を先頭回数の昇順で返す | $O(N+R)$ |

空間は構築・各 API ともに最大 $O(N)$。比較 1 回を定数時間とし、計算量中の対数は 1 以上とする。入力は `std::vector<int>`・`std::string` 等の同型の列で、値は比較可能かつコピー可能。厳密弱順序 `cmp` を渡すと、互いに小さくない 2 値を同じとみなす。

回数は `std::optional<std::size_t>`、手順は `std::optional<Plan>`。不可能なら `std::nullopt`。非支配対は `std::vector<std::pair<std::size_t,std::size_t>>` で、不可能なら空、既に一致なら $(0,0)$ だけを返す。各対 $(a,b)$ の手順は `with_limits(a,b)` で取得できる。

`Plan::moves` は実行順の `{original_index, current_index, to}`。同じ値の別の出現を区別できる。`[kept_first,kept_last)` は $Q$ において動かさずに残した区間（上限つきの一例では、他にも動かさなかった要素があり得る）。

**使い分け**：全値が異なれば $R=N$ なので、前処理後の両端の最小回数も $O(N)$。重複が多く $P\ne Q$ のときは $R=\Theta(N^2)$ になり得る。回数上限の可否だけなら、両端の最適化を呼ばず線形の判定を使う。$P=Q$ は両端の DP を行わない。

## 根拠

- 操作は各値の個数を変えない。逆に個数が一致すれば、先頭へ移すだけでも、$Q$ の末尾から順に目的の出現を移すことで並べ替えられる。
- 一度も動かさない要素は元の相対順序を保つ。最後の操作が先頭移動だった要素はそのすべての左、最後が末尾移動だった要素はそのすべての右にある。従って動かさない部分は、$P$ の部分列であり、$Q$ の**連続区間** $Q[l,r)$ でもある。
- 逆に、そのような区間を残せば、残りの出現を割り当てて $Q[0,l)$ は逆順に先頭へ、$Q[r,N)$ は順に末尾へ移せる。最小総回数は $N$ から最長区間長を引いた値。先頭のみなら残す区間は接尾辞、末尾のみなら接頭辞になり、貪欲走査でよい。
- 両端では $d[r]$ を「$Q[0,r)$ の接尾辞で、走査済みの $P$ の部分列となるものの最長長」とする。次の値が $Q[j]$ と等しい各 $j$ を降順に処理し $d[j+1]\gets\max(d[j+1],d[j]+1)$。降順なので同じ出現を 2 回使わない。全体の更新数は $R$。
- 上限 $F,B$ なら $Q[\min(F,N), N-\min(B,N))$ が $P$ の部分列であることが必要十分（左端が右端以上なら空とみなす）。終了位置 $r$ を固定すると最善の回数対は $(r-d[r],N-r)$。$r$ が増えると $r-d[r]$ は減らないため、同じ第 1 成分では最後の対だけを残せば非支配対が得られる。
- 手順中の現在位置は、まだ選んでいない元の添字に 1 を立てた Fenwick 木で求める。「先頭へ移した個数 + 元の添字より前の未選択個数」が操作直前の添字になる。
