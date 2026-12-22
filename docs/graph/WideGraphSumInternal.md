---
title: グラフ重みの拡張和の内部補助
documentation_of: ../../daily/graph/detail/WideGraphSum.hpp
---

## 内部 API

`eez::daily::wide_graph_detail::WideSum` は、符号付き64ビットの重みを `int` の範囲に収まる個数だけ加算するための内部型。単体の公開 API や任意精度整数ではない。

64ビット整数からの構築、`operator+`、比較を使える。`narrow()` は値を符号付き64ビットへ戻し、範囲外なら `std::overflow_error`。

## 計算量

構築・加算・比較・`narrow()` はいずれも $$O(1)$$ 時間・領域。
