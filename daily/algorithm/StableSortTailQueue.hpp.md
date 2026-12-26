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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StableSortTailQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableSortTailQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/StableSortTailQueue.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableSortTailQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StableSortTailQueue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StableQueueItem {\n  int value, added;\n};\nclass StableSortTailQueue\
    \ {\n  using P = std::pair<int, int>;\n  std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> sorted_;\n  std::deque<P> fresh_;\n  int serial_ = 0;\n\npublic:\n\
    \  void push(int x) {\n    if (serial_ >= std::numeric_limits<int>::max() / 2)\
    \ {\n      throw std::length_error(\"too many insertions\");\n    }\n    fresh_.emplace_back(x,\
    \ serial_++);\n  }\n  void sort_all() {\n    for (auto p : fresh_) {\n      sorted_.push(p);\n\
    \    }\n    fresh_.clear();\n  }\n  std::optional<StableQueueItem> pop() {\n \
    \   P p;\n    if (!sorted_.empty()) {\n      p = sorted_.top();\n      sorted_.pop();\n\
    \    } else if (!fresh_.empty()) {\n      p = fresh_.front();\n      fresh_.pop_front();\n\
    \    } else {\n      return std::nullopt;\n    }\n    return StableQueueItem{p.first,\
    \ p.second};\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableSortTailQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StableSortTailQueue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StableQueueItem {\n  int value, added;\n};\nclass StableSortTailQueue\
    \ {\n  using P = std::pair<int, int>;\n  std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> sorted_;\n  std::deque<P> fresh_;\n  int serial_ = 0;\n\npublic:\n\
    \  void push(int x) {\n    if (serial_ >= std::numeric_limits<int>::max() / 2)\
    \ {\n      throw std::length_error(\"too many insertions\");\n    }\n    fresh_.emplace_back(x,\
    \ serial_++);\n  }\n  void sort_all() {\n    for (auto p : fresh_) {\n      sorted_.push(p);\n\
    \    }\n    fresh_.clear();\n  }\n  std::optional<StableQueueItem> pop() {\n \
    \   P p;\n    if (!sorted_.empty()) {\n      p = sorted_.top();\n      sorted_.pop();\n\
    \    } else if (!fresh_.empty()) {\n      p = fresh_.front();\n      fresh_.pop_front();\n\
    \    } else {\n      return std::nullopt;\n    }\n    return StableQueueItem{p.first,\
    \ p.second};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StableSortTailQueue.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StableSortTailQueue.hpp
layout: document
title: "\u672A\u6574\u5217\u306E\u672B\u5C3E\u3092\u307E\u3068\u3081\u3066\u5B89\u5B9A\
  \u6574\u5217\u3067\u304D\u308B\u5F85\u3061\u884C\u5217"
---

待ち行列への末尾追加、現在の全列の値順安定ソート、先頭取り出しをオンラインで処理する。ソートの後に足された値は次のソートまでは末尾に留まる。

## API

`eez::daily::StableSortTailQueue(); push(value); sort_all(); pop()`

取り出した値とその通算追加番号。空なら `nullopt`。 通算挿入数が INT_MAX/2 を超える場合は `length_error`。同値は通算追加番号の若い順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 総操作数 $Q$ に対して時間 $O(Q\log Q)$、領域 $O(Q)$。追加は $O(1)$、各要素がヒープへ移るのは高々一度。

## 使用例

~~~cpp
#include "daily/algorithm/StableSortTailQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    StableSortTailQueue q; q.push(4); q.push(2); q.sort_all(); q.push(1); assert(q.pop()->value==2 && q.pop()->value==4);
}
~~~

## 成立する理由

既にソート済みの接頭部は値・追加番号の最小ヒープ、前回ソート以降の末尾は FIFO に分ける。ソート時は末尾の各要素をヒープへ移すだけで全体が整列する。取り出しは接頭部を優先すれば定義どおりである。

**関連問題：** [ABC217E](https://atcoder.jp/contests/abc217/tasks/abc217_e)
