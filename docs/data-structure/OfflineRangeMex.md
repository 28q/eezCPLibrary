---
title: 静的区間の MEX（最小の欠けた非負整数）
documentation_of: ../../daily/data-structure/OfflineRangeMex.hpp
---

固定された整数列と区間照会の一覧に対し、各半開区間に現れない最小の非負整数を求める。

## API

たとえば、回答ログの各期間について、まだ一度も出ていない最小の問題番号を求める。

- `offline_range_mex(a,queries)`：整数列は `vector<T>`、照会は `pair<size_t,size_t>` の列で受け取ります。
  結果は `vector<size_t>` で、照会の入力順です。
- 区間は $0$ 始まりの半開 $[l,r)$。空区間の結果は $0$。逆順・範囲外の端点は `std::out_of_range`。
- 負の値、および $N$ より大きい値は MEX に影響しないため無視する。

## 計算量

長さ $N$、照会数 $Q$ として、時間 $O(Q\log(Q+1)+(N+Q)\log(N+2))$、領域 $O(N+Q)$。
照会を右端順に並べ、値ごとの最後の出現位置をセグメント木で管理します。照会がなくても木を構築します。
