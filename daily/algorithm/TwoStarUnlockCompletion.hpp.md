---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStarUnlockCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStarUnlockCompletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoStarUnlockCompletion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStarUnlockCompletion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<std::size_t,unsigned>>>\
    \ two_star_route(std::span<const std::pair<std::uint32_t,std::uint32_t>> levels){\n\
    \    const auto n=levels.size();std::vector<std::size_t> one(n),two(n);std::iota(one.begin(),one.end(),std::size_t{0});two=one;\n\
    \    std::sort(one.begin(),one.end(),[&](auto i,auto j){return levels[i].first<levels[j].first;});\n\
    \    std::sort(two.begin(),two.end(),[&](auto i,auto j){return levels[i].second<levels[j].second;});\n\
    \    std::vector<unsigned> state(n);std::vector<std::pair<std::size_t,unsigned>>\
    \ seq;\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>> q;std::size_t\
    \ i=0,j=0;std::uint64_t stars=0;\n    while(j<n){\n        if(levels[two[j]].second<=stars){auto\
    \ h=two[j++];stars+=2-state[h];state[h]=2;seq.emplace_back(h,2);continue;}\n \
    \       while(i<n && levels[one[i]].first<=stars){auto h=one[i++];if(!state[h])q.emplace(levels[h].second,h);}\n\
    \        while(!q.empty() && state[q.top().second])q.pop();\n        if(q.empty())return\
    \ std::nullopt;\n        auto h=q.top().second;q.pop();state[h]=1;++stars;seq.emplace_back(h,1);\n\
    \    }return seq;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStarUnlockCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStarUnlockCompletion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<std::size_t,unsigned>>>\
    \ two_star_route(std::span<const std::pair<std::uint32_t,std::uint32_t>> levels){\n\
    \    const auto n=levels.size();std::vector<std::size_t> one(n),two(n);std::iota(one.begin(),one.end(),std::size_t{0});two=one;\n\
    \    std::sort(one.begin(),one.end(),[&](auto i,auto j){return levels[i].first<levels[j].first;});\n\
    \    std::sort(two.begin(),two.end(),[&](auto i,auto j){return levels[i].second<levels[j].second;});\n\
    \    std::vector<unsigned> state(n);std::vector<std::pair<std::size_t,unsigned>>\
    \ seq;\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>> q;std::size_t\
    \ i=0,j=0;std::uint64_t stars=0;\n    while(j<n){\n        if(levels[two[j]].second<=stars){auto\
    \ h=two[j++];stars+=2-state[h];state[h]=2;seq.emplace_back(h,2);continue;}\n \
    \       while(i<n && levels[one[i]].first<=stars){auto h=one[i++];if(!state[h])q.emplace(levels[h].second,h);}\n\
    \        while(!q.empty() && state[q.top().second])q.pop();\n        if(q.empty())return\
    \ std::nullopt;\n        auto h=q.top().second;q.pop();state[h]=1;++stars;seq.emplace_back(h,1);\n\
    \    }return seq;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoStarUnlockCompletion.hpp
  requiredBy:
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoStarUnlockCompletion.hpp
layout: document
title: "\u4E8C\u6BB5\u968E\u306E\u5230\u9054\u6761\u4EF6\u3068 1\u30FB2 \u306E\u52A0\
  \u7B97\u5024\u3092\u3082\u3064\u64CD\u4F5C\u306E\u6700\u5C0F\u5B9F\u884C\u56DE\u6570"
---

各対象に現在の合計値が満たすべき 1 段階目・2 段階目の下限がある。直接 2 段階目を実行してよく、その対象で初めて得た増分と残りの増分を合わせて対象ごとに合計 2 を得る。 全対象を 2 段階目まで実行する最少回数と順序を求める。

## API

`two_star_route(levels)` は `(ステージ添字,達成段階)` の列か `nullopt`。段階は 1 または 2。しきい値は非負32ビット。

~~~cpp
#include "daily/algorithm/TwoStarUnlockCompletion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {0,2},{0,1} };
    auto p=two_star_route(a); assert(p && p->size()==3);
}
~~~

## 正当性と計算量

可能な 2 星は直ちに取る。後回しにする理由はなく、同ステージの不要な 1 星プレイを省ける。1 星しか取れないときは、2 星の条件が最も遠いステージを優先する。この選択を $A$、別解の選択を $B$ とする。どちらも未取得で1星可能。$A$ の2星前に代わりに $B$ が得るはずだった1星は $A$ の1星として先取りする。$A$ の2星が先に必要になったなら、その時点では $B$ の2星も可能なので両者の2星の順を交換できる。$B$ の2星が先に来ればまだ $B$ は0星で、その場で余分な1星を回収できる。よって手数を増やさない。

時間 $O(N\log N)$、出力込み空間 $O(N)$。
