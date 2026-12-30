---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SplittingWorkerBlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplittingWorkerBlocks.hpp
  bundledCode: "#line 2 \"daily/algorithm/SplittingWorkerBlocks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SplittingWorkerBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint64_t split_worker_finish(std::span<const\
    \ std::uint32_t> durations,std::uint32_t split){\n    std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q(durations.begin(),durations.end());\n    while(q.size()>1){q.pop();auto t=q.top();q.pop();if(t>std::numeric_limits<std::uint64_t>::max()-split)throw\
    \ std::overflow_error(\"build time\");q.push(t+split);}\n    return q.empty()?0:q.top();\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplittingWorkerBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SplittingWorkerBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint64_t split_worker_finish(std::span<const\
    \ std::uint32_t> durations,std::uint32_t split){\n    std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q(durations.begin(),durations.end());\n    while(q.size()>1){q.pop();auto t=q.top();q.pop();if(t>std::numeric_limits<std::uint64_t>::max()-split)throw\
    \ std::overflow_error(\"build time\");q.push(t+split);}\n    return q.empty()?0:q.top();\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SplittingWorkerBlocks.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SplittingWorkerBlocks.hpp
layout: document
title: "\u51E6\u7406\u5668\u3092\u4E8C\u5206\u3059\u308B\u64CD\u4F5C\u3092\u8A31\u3059\
  \u6700\u77ED\u4E26\u5217\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0"
---

最初の作業者は 1 人。人は $S$ 時間で 2 人になるか、未着手の工区 1 つに入って指定時間施工し終了する。 全工区が終了する最小時刻を求める。

## API

`split_worker_finish(times,split)` は64ビットの時刻。空なら 0。時間は非負32ビット。

~~~cpp
#include "daily/algorithm/SplittingWorkerBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,2,3}; assert(split_worker_finish(a,1)==4);
}
~~~

## 正当性と計算量

分身を内部節、各工区を葉とする全二分木を考える。葉の終了時刻は深さ $d$ と工期 $t$ に対して $dS+t$。最深の兄弟 2 葉に最短の 2 工期を交換しても最大値は増えない。兄弟を 1 葉として縮約した工期は $S+\max(t_1,t_2)$。これを反復する。

時間 $O(N\log N)$、空間 $O(N)$。
