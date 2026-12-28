---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedFifoStackTranscript.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedFifoStackTranscript.hpp
  bundledCode: "#line 2 \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedFifoStackTranscript.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::array<std::uint64_t,\
    \ 3>>>\nbatched_fifo_stack_transcript(std::span<const std::pair<bool, std::uint64_t>>\
    \ q) {\n    using U = std::uint64_t;\n    U in = 0, out = 0;\n    std::vector<std::array<U,\
    \ 3>> z;\n    for (std::size_t i = 0; i < q.size(); ++i) {\n        auto [drop,\
    \ k] = q[i];\n        if (!k)\n            continue;\n        if (drop) {\n  \
    \          if (k > std::numeric_limits<U>::max() - in - out)\n               \
    \ throw std::overflow_error(\"stock\");\n            in += k;\n            z.push_back({i,\
    \ 0, k});\n            continue;\n        }\n        if (k > out && k - out >\
    \ in)\n            return std::nullopt;\n        auto t = std::min(k, out);\n\
    \        if (t) {\n            z.push_back({i, 2, t});\n            out -= t;\n\
    \            k -= t;\n        }\n        if (k) {\n            z.push_back({i,\
    \ 1, in});\n            out = in - k;\n            in = 0;\n            z.push_back({i,\
    \ 2, k});\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedFifoStackTranscript.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedFifoStackTranscript.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::array<std::uint64_t,\
    \ 3>>>\nbatched_fifo_stack_transcript(std::span<const std::pair<bool, std::uint64_t>>\
    \ q) {\n    using U = std::uint64_t;\n    U in = 0, out = 0;\n    std::vector<std::array<U,\
    \ 3>> z;\n    for (std::size_t i = 0; i < q.size(); ++i) {\n        auto [drop,\
    \ k] = q[i];\n        if (!k)\n            continue;\n        if (drop) {\n  \
    \          if (k > std::numeric_limits<U>::max() - in - out)\n               \
    \ throw std::overflow_error(\"stock\");\n            in += k;\n            z.push_back({i,\
    \ 0, k});\n            continue;\n        }\n        if (k > out && k - out >\
    \ in)\n            return std::nullopt;\n        auto t = std::min(k, out);\n\
    \        if (t) {\n            z.push_back({i, 2, t});\n            out -= t;\n\
    \            k -= t;\n        }\n        if (k) {\n            z.push_back({i,\
    \ 1, in});\n            out = in - k;\n            in = 0;\n            z.push_back({i,\
    \ 2, k});\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BatchedFifoStackTranscript.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BatchedFifoStackTranscript.hpp
layout: document
title: "\u4E8C\u3064\u306E\u5C71\u3067\u3001\u5148\u7740\u9806\u306E\u5165\u8377\u3068\
  \u51FA\u8377\u3092\u5B9F\u73FE\u3059\u308B\u4E00\u62EC\u547D\u4EE4\u5217\u3092\u4F5C\
  \u308B"
---

品の入荷個数と先着順の出荷個数が順に与えられる。二つの山は上から一つずつ取り出せ、山間移動も一個ずつである。 各要求に対する一括の入荷・山間移動・出荷を返す。在庫不足なら解なし。

## API

`batched_fifo_stack_transcript(requests)`。各要求は(入荷か,個数)。返却要素は{要求番号,種別,個数}で種別0=第二山へ入荷、1=第二山から第一山へ移動、2=第一山から出荷。

~~~cpp
#include "daily/algorithm/BatchedFifoStackTranscript.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<bool,std::uint64_t>>q{ {true,5},{false,3} };auto z=batched_fifo_stack_transcript(q);assert(z && z->size()==3 && z->back()[2]==3);
}
~~~

## 正当性と計算量

新しい品は第二山の上、最も古い品は第一山の上に置く。第一山を使い切ったときのみ第二山を一度に転送して順序を反転する。よって各品の山間移動は高々一度。

要求数 $Q$ に対して時間・空間 $O(Q)$。各要求は3指示以下。
