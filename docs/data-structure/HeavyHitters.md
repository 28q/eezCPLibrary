---
title: 重み付き頻出候補と頻度の上下界
documentation_of: ../../daily/data-structure/HeavyHitters.hpp
---

各キーに非負の重みを追加するストリームに対し、全重みの $1/(K+1)$ より多くを占めるキーの候補と、その重みの上下界を求める。

## API

- `HeavyHitters<Key>(K,less)`：$K\ge 1$ 個までカウンターを持つ空の要約。
- `add(key,w)`：キーに重み $w$ を追加（既定 $1$）。符号なし64ビットで合計を保持する。
- `bounds(key)`：真の重みを挟む `{lower,upper}`。`candidates()`：候補と下限の列。
- `total_weight()`、`additive_error_bound()`：全重み $M$ と上界の誤差。
- `merge(other)`：同じ容量と比較規則を使う別のストリーム要約を加える。

真の重みが $M/(K+1)$ を厳密に上回るキーは必ず候補に含まれる。
報告した候補が必ずその閾値を超えるわけではない。必要なら元の入力をもう一度読み、正確な頻度を数える。
全キーに対する誤差上界は $\lfloor M/(K+1)\rfloor$ 以下。重みの総和が `uint64_t` を超えると例外。

## 計算量

追加は最悪 $O(K)$、照会 $O(\log K)$、候補列挙 $O(K)$、併合は最悪 $O(K^2)$。領域 $O(K)$。
