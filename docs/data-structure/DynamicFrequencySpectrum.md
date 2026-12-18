---
title: 動的多重集合の頻度分布と最頻値
documentation_of: ../../daily/data-structure/DynamicFrequencySpectrum.hpp
---

多重集合の各値に対する個数の変更が与えられる。
各照会時点で、最頻値や、ある頻度以上で出現する異なる値の個数を求める。

## API

- `DynamicFrequencySpectrum<Key,Less>(capacity,less)`：総出現数の上限を指定する。値の事前登録は不要。
- `set_frequency(x,f)`、`add(x,k=1)`、`erase(x,k=1)`：個数の指定・追加・削除。削除が現在の個数を超える場合は状態を変えず `false`。
- `frequency(x)`、`size()`、`distinct()`：指定値の頻度、総出現数、異なる値の個数。
- `count_exactly(f)`、`count_at_least(f)`、`kth_frequency(k)`：頻度が条件を満たす異なる値の数、または頻度の昇順 $0$ 始まりの $k$ 番目。存在する値一種につき頻度を一つ入れて並べるので、同じ頻度が複数回現れてよい。
- `mode()`、`visit_keys(f,emit)`：最頻の `{frequency,key}`、または頻度が $f$ の値の比較順列挙。最頻値の同率は比較順で決める。
- `equal_pairs()`、`square_sum()`：同値の出現を二つ選ぶ組数 $\sum_x\binom{f_x}2$、および $\sum_x f_x^2$。
- `h_index()`：頻度が $h$ 以上の異なる値が $h$ 個以上存在する、最大の $h$。

頻度 $0$ の値は保存しない。count_exactly(0)=0、count_at_least(0)=distinct()。頻度の上限を超える条件では個数 0。
範囲外の順位と空集合の最頻値は `nullopt`。
上限は $2^{32}-1$ 以下。総出現数が上限を超える更新は std::length_error で、状態は変わらない。比較器が同値とみなすキーは同じ値一種として数える。
列挙中には集合を変更しない。Mo や尺取り法で区間の両端を動かすとき、現在区間の集計に使える。
静的な区間の最頻値だけを大量に求める場合は `RangeModeIndex` が適する。

## 計算量

上限を $C$、現在の種類数を $D$ とする。構築 $O(C+1)$、領域 $O(C+D+1)$。
更新は $O(1+\log(C+1)+\log(D+1))$、頻度分布・順位・H-index の照会は $O(1+\log(C+1))$。
指定値の頻度は $O(1+\log(D+1))$、最頻値、総出現数、種類数、組数、二乗和は $O(1)$。指定頻度の列挙は $O(1+\log(D+1)+K)$（$K$ 個を出力）。
値の比較・コピーを定数時間とする。

頻度 $h$ 未満の値の種類数を $P(h-1)$ とすると、H-index の条件は $P(h-1)+(h-1)<D$。
頻度ごとに仮想的に $1$ を加えた累積数として扱えば、同じ Fenwick 木で順位と H-index を探索できる。
