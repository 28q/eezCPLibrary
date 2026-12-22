---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_structure.cpp
    title: tests/daily_text_structure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixFunctionReconstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixFunctionReconstruction.hpp
  bundledCode: "#line 2 \"daily/string/PrefixFunctionReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunctionReconstruction.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Lexicographically smallest symbol sequence in [0, alphabet_size).\n\
    inline std::optional<std::vector<unsigned>>\nreconstruct_prefix_function(std::span<const\
    \ std::size_t> pi, unsigned alphabet_size = 64) {\n    if (alphabet_size > 64)\
    \ throw std::invalid_argument(\"at most 64 symbols\");\n    std::vector<unsigned>\
    \ out(pi.size());\n    std::vector<std::uint64_t> outgoing(pi.size());\n    for\
    \ (std::size_t i = 0; i < pi.size(); ++i) {\n        if (pi[i] > i) return std::nullopt;\n\
    \        const auto k = i ? pi[i - 1] : 0;\n        if (!pi[i]) {\n          \
    \  out[i] = i ? unsigned(std::countr_one(outgoing[k])) : 0;\n            if (out[i]\
    \ >= alphabet_size) return std::nullopt;\n        } else {\n            out[i]\
    \ = out[pi[i] - 1];\n        }\n        auto q = k;\n        while (q && out[q]\
    \ != out[i]) q = pi[q - 1];\n        if (i && out[q] == out[i]) ++q;\n       \
    \ if (q != pi[i]) return std::nullopt;\n        outgoing[i] = (i ? outgoing[k]\
    \ : 0) | (std::uint64_t{1} << out[i]);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixFunctionReconstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixFunctionReconstruction.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Lexicographically smallest symbol sequence in [0, alphabet_size).\n\
    inline std::optional<std::vector<unsigned>>\nreconstruct_prefix_function(std::span<const\
    \ std::size_t> pi, unsigned alphabet_size = 64) {\n    if (alphabet_size > 64)\
    \ throw std::invalid_argument(\"at most 64 symbols\");\n    std::vector<unsigned>\
    \ out(pi.size());\n    std::vector<std::uint64_t> outgoing(pi.size());\n    for\
    \ (std::size_t i = 0; i < pi.size(); ++i) {\n        if (pi[i] > i) return std::nullopt;\n\
    \        const auto k = i ? pi[i - 1] : 0;\n        if (!pi[i]) {\n          \
    \  out[i] = i ? unsigned(std::countr_one(outgoing[k])) : 0;\n            if (out[i]\
    \ >= alphabet_size) return std::nullopt;\n        } else {\n            out[i]\
    \ = out[pi[i] - 1];\n        }\n        auto q = k;\n        while (q && out[q]\
    \ != out[i]) q = pi[q - 1];\n        if (i && out[q] == out[i]) ++q;\n       \
    \ if (q != pi[i]) return std::nullopt;\n        outgoing[i] = (i ? outgoing[k]\
    \ : 0) | (std::uint64_t{1} << out[i]);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PrefixFunctionReconstruction.hpp
  requiredBy:
  - tests/daily_text_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixFunctionReconstruction.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u95A2\u6570\u304B\u3089\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\
  \u5217\u3092\u5FA9\u5143"
---

## 問題

各接頭辞の真の最大ボーダー長を並べた候補 $\pi$ に対して、これを接頭辞関数に持つ列が指定された記号数で存在するか判定し、存在するなら辞書順最小の列を求める。

## API

- `eez::daily::reconstruct_prefix_function(pi,alphabet_size=64)`：`span<const size_t>` を受け取り、記号 $$0,1,\ldots,\mathrm{alphabet\_size}-1$$ の `vector<unsigned>` を返す。
  実現不能な配列や、記号数が不足する場合は `nullopt`。記号数が64を超える場合は `std::invalid_argument`。
  記号数0では、空入力に限り空の復元結果が得られる。
- $\pi_i>0$ では一致する記号が定まる。 $\pi_i=0$ なら、失敗リンク上で接頭辞を延長する記号を避け、最小のものを選ぶ。

~~~cpp
#include "daily/string/PrefixFunctionReconstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::size_t pi[]{0, 0, 1, 2, 3};
    const auto s = eez::daily::reconstruct_prefix_function(pi, 2);
    assert(s && (*s == std::vector<unsigned>{0, 1, 0, 1, 0}));
}
~~~

## 計算量

長さ $N$ に対して時間・空間ともに $O(N)$。
