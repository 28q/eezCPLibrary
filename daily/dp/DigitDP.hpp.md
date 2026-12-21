---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/DigitDP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitDP.hpp
  bundledCode: "#line 2 \"daily/dp/DigitDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DigitDP.hpp.html\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n\
    namespace eez::daily {\n// Counts 0 <= x <= bound. Padding zeros are not consumed;\
    \ accept(state,false) decides for 0.\ntemplate<class Count, class Next, class\
    \ Accept>\nCount digit_dp(const std::vector<int>& bound, int base, int states,\
    \ int initial,\n               Next next, Accept accept) {\n    assert(base >=\
    \ 2 && states > 0 && 0 <= initial && initial < states);\n    using Cell = std::array<Count,\
    \ 4>;\n    std::vector<Cell> dp(states), ndp(states);\n    dp[initial][2] += Count{1};\n\
    \    for (int lim : bound) {\n        assert(0 <= lim && lim < base);\n      \
    \  ndp.assign(states, Cell{});\n        for (int s = 0; s < states; ++s)\n   \
    \         for (int tight = 0; tight <= 1; ++tight)\n                for (int begun\
    \ = 0; begun <= 1; ++begun)\n                    for (int d = 0; d <= (tight ?\
    \ lim : base - 1); ++d) {\n                        const bool b = begun || d;\n\
    \                        const int t = b ? next(s, d) : s;\n                 \
    \       assert(-1 <= t && t < states);\n                        if (t == -1) continue;\n\
    \                        ndp[t][2 * (tight && d == lim) + b] += dp[s][2 * tight\
    \ + begun];\n                    }\n        dp.swap(ndp);\n    }\n    Count ans{};\n\
    \    for (int s = 0; s < states; ++s)\n        for (int b = 0; b <= 1; ++b)\n\
    \            if (accept(s, b)) {\n                ans += dp[s][b];\n         \
    \       ans += dp[s][2 + b];\n            }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitDP.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/DigitDP.hpp.html\n#include <array>\n\
    #include <cassert>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Counts 0 <= x <= bound. Padding zeros are not consumed; accept(state,false)\
    \ decides for 0.\ntemplate<class Count, class Next, class Accept>\nCount digit_dp(const\
    \ std::vector<int>& bound, int base, int states, int initial,\n              \
    \ Next next, Accept accept) {\n    assert(base >= 2 && states > 0 && 0 <= initial\
    \ && initial < states);\n    using Cell = std::array<Count, 4>;\n    std::vector<Cell>\
    \ dp(states), ndp(states);\n    dp[initial][2] += Count{1};\n    for (int lim\
    \ : bound) {\n        assert(0 <= lim && lim < base);\n        ndp.assign(states,\
    \ Cell{});\n        for (int s = 0; s < states; ++s)\n            for (int tight\
    \ = 0; tight <= 1; ++tight)\n                for (int begun = 0; begun <= 1; ++begun)\n\
    \                    for (int d = 0; d <= (tight ? lim : base - 1); ++d) {\n \
    \                       const bool b = begun || d;\n                        const\
    \ int t = b ? next(s, d) : s;\n                        assert(-1 <= t && t < states);\n\
    \                        if (t == -1) continue;\n                        ndp[t][2\
    \ * (tight && d == lim) + b] += dp[s][2 * tight + begun];\n                  \
    \  }\n        dp.swap(ndp);\n    }\n    Count ans{};\n    for (int s = 0; s <\
    \ states; ++s)\n        for (int b = 0; b <= 1; ++b)\n            if (accept(s,\
    \ b)) {\n                ans += dp[s][b];\n                ans += dp[s][2 + b];\n\
    \            }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/DigitDP.hpp
  requiredBy:
  - tests/daily_dp_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/DigitDP.hpp
layout: document
title: "\u6841\u5217\u6761\u4EF6\u3092\u6E80\u305F\u3059\u6574\u6570\u306E\u500B\u6570"
---

基数・非負整数の上限・桁を処理する有限状態機械に対して、0から上限までの整数のうち受理される数を求める。

## API

- `eez::daily::digit_dp<Count>(bound,base,states,initial,next,accept)`：最上位から並べた上限の桁列と、基数 $B$、状態数 $S$、初期状態を渡す。
- `next(state, digit)` は次状態を返す。$-1$ はその遷移を禁止。先頭の非ゼロ桁が出る前のパディングゼロは `next` に渡さない。開始後のゼロは通常の桁として渡す。
- `accept(state, begun)` は受理判定。整数 $0$ は初期状態・`begun=false` の寄与として数え、桁 `0` の遷移は行わない。空の上限桁列は上限0を表す。

## 制約（適用条件）

- $B\ge2$、$S>0$、桁は $[0,B)$、初期状態は $[0,S)$。`next` の戻り値は $-1$ または有効な状態。範囲はデバッグ時の `assert` で検査するため、公開APIの例外処理に頼らない。
- `next`・`accept` は到達不能な状態にも呼ばれる。有効な全状態・桁で定義し、呼び出しを実際に受理した整数の列挙には使わない。
- `Count{}` は0、`Count{1}` は1で、`+=` が必要。厳密な個数が必要なら途中の個数も表せる型を指定する。
- 桁数 $L\geq1$、コールバックが $O(1)$ なら時間 $O(LSB)$、追加空間 $O(S)$。$L=0$ でも状態ごとの初期化と受理判定があるため $O(S)$ 時間。

## 使用例

~~~cpp
#include "daily/dp/DigitDP.hpp"
#include <cassert>
int main() {
    const auto answer = eez::daily::digit_dp<int>({2, 0}, 10, 2, 0,
        [](int state, int digit) { return (state + digit) % 2; },
        [](int state, bool begun) { return begun && state == 0; });
    assert(answer == 10); // 0 is excluded. Of 1..19, nine have even digit sum; 20 adds one.
}
~~~
