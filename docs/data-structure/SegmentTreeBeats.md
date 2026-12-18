---
title: 区間 min・max・加算更新と区間集約
documentation_of: ../../daily/data-structure/SegmentTreeBeats.hpp
---

符号付き整数列 $A$ に対して、半開区間の全要素を指定値で上限または下限に制限する操作や、定数を足す操作が与えられる。区間の和・最小値・最大値を求める。

## API

- `SegmentTreeBeats(a)`：`vector<long long>` から構築。
- `chmin(l,r,x)` / `chmax(l,r,x)`：各値を $\min(a_i,x)$ / $\max(a_i,x)$ に置換。
- `add(l,r,x)`：各値に $x$ を加算。
- `fold(l,r)`：`{sum,min,max}`。空区間は和 $0$、極値は `std::nullopt`。

全区間は $0$ 始まりの半開区間。遅延評価を進めるため、照会は非 `const`。
符号付き `long long` の中間値（加算タグ、極値の差、差と個数の積、部分和など）をオーバーフローさせないこと。
例えば、初期値と制限値の絶対値が $10^9$ 以下、加算値の絶対値の総和が $10^9$ 以下、$N\le 10^6$ なら十分。

## 計算量

構築・領域 $O(N)$。照会単独は $O(\log N)$。$Q$ 個の混合操作の総計は $O((N+Q)\log^2 N)$（$N\ge 2$）。
上限・下限の更新は単発最悪 $O(\log N)$ を保証しない。
