---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SkipSetAddStream.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkipSetAddStream.hpp
  bundledCode: "#line 2 \"daily/algorithm/SkipSetAddStream.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkipSetAddStream.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SkipSetAddStream.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SetOrAddStep {\n  bool assignment;\n  int value;\n};\ninline std::int64_t\
    \ skip_set_add_stream(const std::vector<SetOrAddStep> &a, int k,\n           \
    \                             int initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  std::priority_queue<int>\
    \ dropped;\n  std::int64_t tail = 0, best = std::numeric_limits<std::int64_t>::min();\n\
    \  for (int i = static_cast<int>(a.size()) - 1; i >= -1; --i) {\n    bool set\
    \ = (i < 0 || a[i].assignment);\n    int x = i < 0 ? initial : a[i].value;\n \
    \   if (set) {\n      best = std::max(best, tail + x);\n      if (i < 0 || k ==\
    \ 0) {\n        break;\n      }\n      --k;\n    } else if (x < 0) {\n      dropped.push(x);\n\
    \    } else {\n      tail += x;\n    }\n    while (static_cast<int>(dropped.size())\
    \ > k) {\n      tail += dropped.top();\n      dropped.pop();\n    }\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkipSetAddStream.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SkipSetAddStream.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SetOrAddStep {\n  bool assignment;\n  int value;\n};\ninline std::int64_t\
    \ skip_set_add_stream(const std::vector<SetOrAddStep> &a, int k,\n           \
    \                             int initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  std::priority_queue<int>\
    \ dropped;\n  std::int64_t tail = 0, best = std::numeric_limits<std::int64_t>::min();\n\
    \  for (int i = static_cast<int>(a.size()) - 1; i >= -1; --i) {\n    bool set\
    \ = (i < 0 || a[i].assignment);\n    int x = i < 0 ? initial : a[i].value;\n \
    \   if (set) {\n      best = std::max(best, tail + x);\n      if (i < 0 || k ==\
    \ 0) {\n        break;\n      }\n      --k;\n    } else if (x < 0) {\n      dropped.push(x);\n\
    \    } else {\n      tail += x;\n    }\n    while (static_cast<int>(dropped.size())\
    \ > k) {\n      tail += dropped.top();\n      dropped.pop();\n    }\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SkipSetAddStream.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SkipSetAddStream.hpp
layout: document
title: "\u4EE3\u5165\u3068\u52A0\u7B97\u306E\u547D\u4EE4\u5217\u304B\u3089\u306E\u7701\
  \u7565\u3067\u6700\u7D42\u5024\u3092\u6700\u5927\u5316"
---

整数変数への定数代入・定数加算の列が与えられる。高々 $K$ 個を飛ばし、残りを記載順に実行した後の最終値を最大化する。

## API

`eez::daily::skip_set_add_stream(operations, k, initial = 0)`

到達可能な最終値の最大値。 `SetOrAddStep{assignment, value}` の `assignment=true` は代入、false は加算。予算が負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SkipSetAddStream.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=skip_set_add_stream({ {false,8},{true,-4},{false,2} },1); assert(v==10);
}
~~~

## 成立する理由

最後に実行する代入を固定すれば、それ以降の代入は全て飛ばす必要がある。残予算を絶対値の大きい負加算の省略に使うのが最善。右から走査して省略中の負加算をヒープに置き、代入を飛ばして予算が減ったら、一番損の少ない負加算を復活させる。初期値を仮の代入と扱えば代入を全て飛ばす場合も含まれる。

**関連問題：** [ABC249F](https://atcoder.jp/contests/abc249/tasks/abc249_f)
