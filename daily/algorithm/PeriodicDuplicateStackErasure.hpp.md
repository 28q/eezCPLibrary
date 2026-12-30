---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicDuplicateStackErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicDuplicateStackErasure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicDuplicateStackErasure.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicDuplicateStackErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicDuplicateStackErasure.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> periodic_duplicate_stack_erasure(const\
    \ std::vector<int> &a,\n                                                     \
    \    std::uint64_t repeats) {\n  using U = std::uint64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"period too long\");\n  }\n  int n = int(a.size());\n\
    \  if (!n || !repeats) {\n    return {};\n  }\n  if (repeats > std::numeric_limits<U>::max()\
    \ / U(n)) {\n    throw std::overflow_error(\"expanded length too large\");\n \
    \ }\n  U total = U(n) * repeats;\n  std::map<int, int> following;\n  std::vector<int>\
    \ dist(n);\n  for (int i = 2 * n - 1; i >= 0; --i) {\n    int x = a[i % n];\n\
    \    if (i < n) {\n      dist[i] = following.at(x) - i + 1;\n    }\n    following[x]\
    \ = i;\n  }\n  std::vector<U> visit(n);\n  std::vector<bool> seen(n);\n  U at\
    \ = 0;\n  bool jumped = false;\n  while (at < total) {\n    int i = int(at % n);\n\
    \    U step = U(dist[i]);\n    if (!jumped && seen[i]) {\n      U cycle = at -\
    \ visit[i];\n      at += (total - at) / cycle * cycle;\n      jumped = true;\n\
    \      if (at == total) {\n        break;\n      }\n    }\n    seen[i] = true;\n\
    \    visit[i] = at;\n    if (step > total - at) {\n      break;\n    }\n    at\
    \ += step;\n  }\n  std::vector<int> stack;\n  std::map<int, int> position;\n \
    \ while (at < total) {\n    int x = a[at++ % n];\n    auto it = position.find(x);\n\
    \    if (it == position.end()) {\n      position[x] = int(stack.size());\n   \
    \   stack.push_back(x);\n    } else {\n      int first = it->second;\n      while\
    \ (int(stack.size()) > first) {\n        position.erase(stack.back());\n     \
    \   stack.pop_back();\n      }\n    }\n  }\n  return stack;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicDuplicateStackErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicDuplicateStackErasure.hpp
layout: document
title: "\u65E2\u51FA\u5024\u304B\u3089\u306E\u63A5\u5C3E\u8F9E\u524A\u9664\u3092\u5468\
  \u671F\u5217\u306B\u9069\u7528\u3057\u305F\u6700\u7D42\u5217"
---

整数列を $K$ 回繰り返して順に読む。読んだ値がスタックにないなら追加し、あるならその位置から末尾までを消して今回は追加しない。最終スタックを求める。

## API

`eez::daily::periodic_duplicate_stack_erasure(a,repeats)`

スタック底からの値を返す。 拡張長 $NK$ は uint64_t に収まる必要がある。空の入力と 0 回も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。$K$ に比例する展開は不要。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicDuplicateStackErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_duplicate_stack_erasure({1,2,1},1); assert(q.empty());
}
~~~

## 成立する理由

空から最初の値を読んだ後、その値の次の出現までは底を消せず、次の出現で全消去される。空に戻る遷移の位相は高々 $N$ 種類なので周回を飛ばし、一跳躍未満しか残らない末尾だけを実行する。

**関連問題：** [AGC036B](https://atcoder.jp/contests/agc036/tasks/agc036_b)
