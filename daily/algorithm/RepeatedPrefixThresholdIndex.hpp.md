---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixThresholdIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixThresholdIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedPrefixThresholdIndex.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixThresholdIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixThresholdIndex.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct PeriodicThresholdHit\
    \ {\n  std::int64_t cycles;\n  int offset;\n};\nclass RepeatedPrefixThresholdIndex\
    \ {\n  using I = std::int64_t;\n  std::array<std::vector<std::pair<I, int>>, 2>\
    \ records_;\n  I drift_ = 0;\n  std::optional<PeriodicThresholdHit> find(int side,\
    \ I goal) const {\n    if (goal <= 0) {\n      throw std::invalid_argument(\"\
    positive threshold required\");\n    }\n    const auto &v = records_[side];\n\
    \    if (v.empty()) {\n      return std::nullopt;\n    }\n    I peak = v.back().first,\
    \ d = side ? -drift_ : drift_, cycles = 0;\n    if (goal > peak) {\n      if (d\
    \ <= 0) {\n        return std::nullopt;\n      }\n      cycles = 1 + (goal - peak\
    \ - 1) / d;\n      goal -= cycles * d;\n    }\n    auto it = std::lower_bound(v.begin(),\
    \ v.end(), std::pair<I, int>{goal, -1});\n    return PeriodicThresholdHit{cycles,\
    \ it->second};\n  }\n\npublic:\n  explicit RepeatedPrefixThresholdIndex(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::array<I,\
    \ 2> max{};\n    for (int i = 0; i < (int)a.size(); ++i) {\n      drift_ += a[i];\n\
    \      for (int side = 0; side < 2; ++side) {\n        I v = side ? -drift_ :\
    \ drift_;\n        if (v > max[side]) {\n          max[side] = v;\n          records_[side].emplace_back(v,\
    \ i);\n        }\n      }\n    }\n  }\n  std::optional<PeriodicThresholdHit> gain(I\
    \ goal) const { return find(0, goal); }\n  std::optional<PeriodicThresholdHit>\
    \ loss(I goal) const { return find(1, goal); }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedPrefixThresholdIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedPrefixThresholdIndex.hpp
layout: document
title: "\u540C\u3058\u5217\u3092\u53CD\u5FA9\u3057\u3066\u7D2F\u7A4D\u5897\u52A0\u30FB\
  \u6E1B\u5C11\u304C\u521D\u3081\u3066\u3057\u304D\u3044\u5024\u306B\u9054\u3059\u308B\
  \u6642\u523B"
---

有限の整数列を周期的に繰り返して累積和を更新する。増加または減少が指定量に初めて達する時刻を繰り返し問い合わせる。

## API

`eez::daily::RepeatedPrefixThresholdIndex(a); gain(amount); loss(amount)`

到達なら既に終えた完全周期数と、到達周期内の0始まり位置。届かなければ nullopt。 量は正の int64_t。平坦・逆向きのドリフト、空の列も扱う。時刻を周期と位置に分けるため積のオーバーフローがない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、各問 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixThresholdIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatedPrefixThresholdIndex p({2,-1}); auto r=p.gain(5); assert(r && r->cycles==3 && r->offset==0);
}
~~~

## 成立する理由

一周期での新記録だけを出現順に格納する。最初の周期で届かなければ全周期の増減量から、最初に到達可能となる周期を切り上げ除算で求める。残るしきい値を新記録配列から二分する。減少は符号を反転して同じ手続き。

**関連問題：** [CF1490G](https://codeforces.com/contest/1490/problem/G)
