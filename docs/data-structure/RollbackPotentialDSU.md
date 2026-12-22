---
title: 非可換ポテンシャル制約のロールバック Union-Find (RollbackPotentialDSU)
documentation_of: ../../daily/data-structure/RollbackPotentialDSU.hpp
---

群の元 A を頂点に割り当てる制約 `A_u = A_v * x` を追加し、
相対値・連結・矛盾を調べます。行列や置換のように、
掛ける順序を交換できない群にも対応します。

```cpp
#include "daily/data-structure/RollbackPotentialDSU.hpp"

int main() {
    auto add = [](long long a, long long b) { return a + b; };
    auto inv = [](long long a) { return -a; };
    eez::daily::RollbackPotentialDSU d(2, 0LL, add, inv);
    if (!d.impose(0, 1, 7)) return 1; // A_0 = A_1 + 7
    auto saved = d.snapshot();
    if (d.impose(0, 1, 8) || d.consistent()) return 1;
    d.rollback(saved);
    return d.relation(0, 1) != 7;
}
```

## API

型名は `eez::daily::RollbackPotentialDSU<T, Op, Inv, Eq>`。
初期化に `(int n, T identity, Op multiply, Inv inverse, Eq equal={})`
を渡します。等値判定の既定は `std::equal_to<T>` です。
乗算・逆元・等値判定は群の演算。`relation` が `const` で呼べるよう、乗算と逆元も `const` 呼び出し可能にする。
頂点は $0$ 始まりで、範囲外は `std::out_of_range`、負の頂点数は `std::invalid_argument`。

- `bool impose(u,v,x)`: 制約を追加し、追加後の成分が無矛盾なら true を返します。
  矛盾は拒否せず成分に反映する。既に満たされる制約や同じ矛盾済み成分の内部制約は、新しい履歴記録を作らない。一方、別成分を結ぶ制約は、片方が矛盾済みでも併合して履歴を残す。
  追加を拒否したければ、直前のスナップショットまで戻します。
- `std::optional<T> relation(u,v) const`: `inverse(A_v) * A_u`。
  非連結または成分が矛盾していれば `std::nullopt` を返します。
- `bool connected(u,v) const`: 同じ成分に属するかどうか。
  矛盾があっても連結関係は保持します。
- `bool component_consistent(v) const` / `bool consistent() const`:
  v の成分 / 全成分に矛盾がないかを返します。
- `std::size_t snapshot() const`: 現在の変更履歴の深さ（追加した制約の件数ではない）。
- `void rollback(token)`: 現在の履歴に残っている深さまで戻します。
  トークンは数値の深さだけを記録し、分岐の識別はしない。
  破棄した分岐と同じ深さまで別の変更が進むと、古いトークンでもその新しい分岐を指すため、再利用しない。
  現在より深いトークンには `std::out_of_range` を送出します。

各辺に「親の値の逆元 × 子の値」を保持し、根へ向かう各段で
積の左側に掛けます。根での相対値を U, V とすると、
u 側の根を v 側の根の下につなぐ辺の値は `V * x * inverse(U)` です。

経路圧縮はせず、サイズで併合します。制約追加・相対値取得・連結判定・
成分の矛盾判定は、有効な頂点に対し $$O(\log N)$$ 回以下の群演算（$N=1$ では定数回）。履歴配列の拡張を含む制約追加の時間は償却上界。
全体の矛盾判定とスナップショットは $$O(1)$$、ロールバックは
戻す変更が $K$ 件なら $$O(K)$$（値の代入は定数時間と仮定）。取り消しなしは定数時間。$N\ge1$ なら真の併合は最大 $N-1$ 回で、
矛盾の記録は新たに矛盾成分に入る頂点へ割り当てられるため、
現在の履歴も含め、領域は $$O(N)$$ です。
`OfflineLifetimes` と組み合わせると、追加・削除を含む制約の
整合性判定にも使えます。
