---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileOrLayerGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileOrLayerGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestPileOrLayerGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileOrLayerGame.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline bool largest_pile_or_layer_game(std::span<const\
    \ std::uint32_t> piles) {\n    std::vector<std::uint32_t> a(piles.begin(), piles.end());\n\
    \    std::sort(a.begin(), a.end(), std::greater<>());\n    std::size_t d = 0;\n\
    \    while (d < a.size() && a[d] > d)\n        ++d;\n    if (!d)\n        return\
    \ true;\n    auto i = d - 1;\n    std::size_t h = d;\n    while (h < a.size()\
    \ && a[h] > i)\n        ++h;\n    return (a[i] - d) % 2 || (h - d) % 2;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileOrLayerGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileOrLayerGame.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline bool largest_pile_or_layer_game(std::span<const\
    \ std::uint32_t> piles) {\n    std::vector<std::uint32_t> a(piles.begin(), piles.end());\n\
    \    std::sort(a.begin(), a.end(), std::greater<>());\n    std::size_t d = 0;\n\
    \    while (d < a.size() && a[d] > d)\n        ++d;\n    if (!d)\n        return\
    \ true;\n    auto i = d - 1;\n    std::size_t h = d;\n    while (h < a.size()\
    \ && a[h] > i)\n        ++h;\n    return (a[i] - d) % 2 || (h - d) % 2;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestPileOrLayerGame.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestPileOrLayerGame.hpp
layout: document
title: "\u6700\u5927\u8981\u7D20\u306E\u524A\u9664\u307E\u305F\u306F\u5168\u6B63\u8981\
  \u7D20\u306E\u5358\u4F4D\u6E1B\u7B97\u3092\u9078\u3076\u30DF\u30BC\u30FC\u30EB\u30B2\
  \u30FC\u30E0"
---

菓子の山の大きさが与えられる。一手で最大の山一つを除くか、全ての非空の山から一個ずつ取る。最後に取った側が負ける。 双方最善のとき先手が勝つかを返す。

## API

`largest_pile_or_layer_game(piles)`。非負32ビット。手が既にない初期状態では先手勝ちとする。

~~~cpp
#include "daily/algorithm/LargestPileOrLayerGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,3};assert(largest_pile_or_layer_game(a));
}
~~~

## 正当性と計算量

大きい順のフェラーズ図で、一手は先頭行か列の削除。同じ開始マスから斜め右下にマスがあれば勝敗はそこと等しい。斜め先が負けなら隣二つは勝ち。斜め先が勝ちならそこから負けマスへ進めるので、その負けマスを共有する手前側は勝ちとなり、元の位置の隣の一方が負けになる。最後の対角マスでは右腕か下腕が奇数長なら相手へ負け位置を渡せる。

時間 $O(N\log N)$、空間 $O(N)$。
