---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeComponentRepaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeComponentRepaint.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonochromeComponentRepaint.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeComponentRepaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeComponentRepaint.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nclass MonochromeComponentRepaint {\n  std::vector<int>\
    \ par_, sz_, lo_, hi_, color_;\n  std::map<int, int> counts_;\n  int root(int\
    \ i) {\n    while (par_[i] != i) {\n      par_[i] = par_[par_[i]];\n      i =\
    \ par_[i];\n    }\n    return i;\n  }\n  void join(int a, int b) {\n    a = root(a);\n\
    \    b = root(b);\n    if (a == b || color_[a] != color_[b]) {\n      return;\n\
    \    }\n    if (sz_[a] < sz_[b]) {\n      std::swap(a, b);\n    }\n    par_[b]\
    \ = a;\n    sz_[a] += sz_[b];\n    lo_[a] = std::min(lo_[a], lo_[b]);\n    hi_[a]\
    \ = std::max(hi_[a], hi_[b]);\n  }\n  int checked(int i) {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= par_.size()) {\n      throw std::out_of_range(\"bad position\");\n    }\n\
    \    return root(i);\n  }\n\npublic:\n  explicit MonochromeComponentRepaint(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size());\n    par_.resize(n);\n    std::iota(par_.begin(),\
    \ par_.end(), 0);\n    lo_ = hi_ = par_;\n    sz_.assign(n, 1);\n    color_ =\
    \ a;\n    for (int i = 0; i < n; ++i) {\n      ++counts_[a[i]];\n      if (i)\
    \ {\n        join(i - 1, i);\n      }\n    }\n  }\n  int count(int c) const {\n\
    \    auto it = counts_.find(c);\n    return it == counts_.end() ? 0 : it->second;\n\
    \  }\n  int color_at(int i) { return color_[checked(i)]; }\n  void paint(int i,\
    \ int c) {\n    int r = checked(i), old = color_[r];\n    if (old == c) {\n  \
    \    return;\n    }\n    auto it = counts_.find(old);\n    it->second -= sz_[r];\n\
    \    if (it->second == 0) {\n      counts_.erase(it);\n    }\n    counts_[c] +=\
    \ sz_[r];\n    color_[r] = c;\n    int l = lo_[r], h = hi_[r];\n    if (l) {\n\
    \      join(r, l - 1);\n    }\n    if (h + 1 < static_cast<int>(par_.size()))\
    \ {\n      join(r, h + 1);\n    }\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeComponentRepaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeComponentRepaint.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nclass MonochromeComponentRepaint {\n  std::vector<int>\
    \ par_, sz_, lo_, hi_, color_;\n  std::map<int, int> counts_;\n  int root(int\
    \ i) {\n    while (par_[i] != i) {\n      par_[i] = par_[par_[i]];\n      i =\
    \ par_[i];\n    }\n    return i;\n  }\n  void join(int a, int b) {\n    a = root(a);\n\
    \    b = root(b);\n    if (a == b || color_[a] != color_[b]) {\n      return;\n\
    \    }\n    if (sz_[a] < sz_[b]) {\n      std::swap(a, b);\n    }\n    par_[b]\
    \ = a;\n    sz_[a] += sz_[b];\n    lo_[a] = std::min(lo_[a], lo_[b]);\n    hi_[a]\
    \ = std::max(hi_[a], hi_[b]);\n  }\n  int checked(int i) {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= par_.size()) {\n      throw std::out_of_range(\"bad position\");\n    }\n\
    \    return root(i);\n  }\n\npublic:\n  explicit MonochromeComponentRepaint(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size());\n    par_.resize(n);\n    std::iota(par_.begin(),\
    \ par_.end(), 0);\n    lo_ = hi_ = par_;\n    sz_.assign(n, 1);\n    color_ =\
    \ a;\n    for (int i = 0; i < n; ++i) {\n      ++counts_[a[i]];\n      if (i)\
    \ {\n        join(i - 1, i);\n      }\n    }\n  }\n  int count(int c) const {\n\
    \    auto it = counts_.find(c);\n    return it == counts_.end() ? 0 : it->second;\n\
    \  }\n  int color_at(int i) { return color_[checked(i)]; }\n  void paint(int i,\
    \ int c) {\n    int r = checked(i), old = color_[r];\n    if (old == c) {\n  \
    \    return;\n    }\n    auto it = counts_.find(old);\n    it->second -= sz_[r];\n\
    \    if (it->second == 0) {\n      counts_.erase(it);\n    }\n    counts_[c] +=\
    \ sz_[r];\n    color_[r] = c;\n    int l = lo_[r], h = hi_[r];\n    if (l) {\n\
    \      join(r, l - 1);\n    }\n    if (h + 1 < static_cast<int>(par_.size()))\
    \ {\n      join(r, h + 1);\n    }\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeComponentRepaint.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeComponentRepaint.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u306E\u5358\u8272\u9023\u3092\u5857\u308A\u66FF\u3048\u3066\
  \u4EFB\u610F\u8272\u306E\u500B\u6570\u3092\u7B54\u3048\u308B"
---

整数色列に対し、「指定位置を含む極大な同色区間全体を指定色に塗る」と「指定色の点数を返す」を順次行う。

## API

`eez::daily::MonochromeComponentRepaint(a); paint(i, color); count(color); color_at(i)`

`paint(i,v)`、`count(v)`、`color_at(i)` で更新と状態参照を行う。 初期色は任意で重複可。0 始まり、不正位置は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、塗り替え $O(\log N)$ 償却、色数 $O(\log N)$、位置の色 $O(\alpha(N))$ 償却、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MonochromeComponentRepaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    MonochromeComponentRepaint p({1,2,2,1}); p.paint(1,1); assert(p.count(1)==4 && p.color_at(2)==1);
}
~~~

## 成立する理由

同色成分を丸ごと塗るので既存の区間が割れることはなく、両隣とだけ併合が必要になる。Union-Find に端点・大きさ・色を持ち、点数は旧色からその大きさを引き、新色に足す。隣との併合では色別の総数は変わらない。

**関連問題：** [ABC380E](https://atcoder.jp/contests/abc380/tasks/abc380_e)
