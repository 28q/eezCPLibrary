---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TopTradingHouseCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopTradingHouseCycles.hpp
  bundledCode: "#line 2 \"daily/algorithm/TopTradingHouseCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TopTradingHouseCycles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <queue>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> top_trading_houses(const\
    \ std::vector<std::vector<std::size_t>>& preferences){\n    const auto n=preferences.size();std::vector<std::size_t>\
    \ stamp(n,n),pointer(n),assigned(n,n),to(n),degree(n);\n    for(std::size_t i=0;i<n;++i){if(preferences[i].size()!=n)throw\
    \ std::invalid_argument(\"complete ranking required\");\n        for(auto h:preferences[i]){if(h>=n||stamp[h]==i)throw\
    \ std::invalid_argument(\"bad house preference\");stamp[h]=i;}}\n    std::size_t\
    \ left=n;\n    while(left){\n        std::fill(degree.begin(),degree.end(),0);\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n){auto& p=pointer[i];while(assigned[preferences[i][p]]!=n)++p;to[i]=preferences[i][p];++degree[to[i]];}\n\
    \        std::queue<std::size_t> q;for(std::size_t i=0;i<n;++i)if(assigned[i]==n\
    \ && !degree[i])q.push(i);\n        while(!q.empty()){auto j=to[q.front()];q.pop();if(!--degree[j])q.push(j);}\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n && degree[i]){assigned[i]=to[i];--left;}\n\
    \    }return assigned;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopTradingHouseCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TopTradingHouseCycles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <queue>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> top_trading_houses(const\
    \ std::vector<std::vector<std::size_t>>& preferences){\n    const auto n=preferences.size();std::vector<std::size_t>\
    \ stamp(n,n),pointer(n),assigned(n,n),to(n),degree(n);\n    for(std::size_t i=0;i<n;++i){if(preferences[i].size()!=n)throw\
    \ std::invalid_argument(\"complete ranking required\");\n        for(auto h:preferences[i]){if(h>=n||stamp[h]==i)throw\
    \ std::invalid_argument(\"bad house preference\");stamp[h]=i;}}\n    std::size_t\
    \ left=n;\n    while(left){\n        std::fill(degree.begin(),degree.end(),0);\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n){auto& p=pointer[i];while(assigned[preferences[i][p]]!=n)++p;to[i]=preferences[i][p];++degree[to[i]];}\n\
    \        std::queue<std::size_t> q;for(std::size_t i=0;i<n;++i)if(assigned[i]==n\
    \ && !degree[i])q.push(i);\n        while(!q.empty()){auto j=to[q.front()];q.pop();if(!--degree[j])q.push(j);}\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n && degree[i]){assigned[i]=to[i];--left;}\n\
    \    }return assigned;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TopTradingHouseCycles.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TopTradingHouseCycles.hpp
layout: document
title: "\u5404\u4EBA\u304C\u73FE\u5728\u306E\u7B2C\u4E00\u5E0C\u671B\u3092\u6307\u3057\
  \u3066\u4F4F\u5B85\u3092\u30B5\u30A4\u30AF\u30EB\u4EA4\u63DB\u3059\u308B"
---

各人 $i$ が物件 $i$ を初めに所有し、全物件の厳密な希望順位を指定する。未決定の各人は残っている第一希望を指す。所有者への矢印が作る全サイクルで希望をかなえ、決定者とその所有物件を除く。 全ラウンド完了後の物件配分を返す。

## API

`top_trading_houses(preferences)` は人ごとの物件番号。各順位リストは $0,\ldots,N-1$ の順列であること。異なる所有者IDの場合は先に物件を初期所有者順に振り直す。

~~~cpp
#include "daily/algorithm/TopTradingHouseCycles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> r{ {1,0,2},{0,2,1},{0,1,2} }; auto a=top_trading_houses(r);
    assert((a==std::vector<std::size_t>{1,0,2}));
}
~~~

## 正当性と計算量

各ラウンドの矢印は残存所有者集合上の写像であり、有限非空ならサイクルが存在する。入次数 0 の頂点を順次取り除くと、サイクル上の頂点だけが残る。それらを同時に確定し、次回は消えた物件を各順位リストの先頭から読み飛ばす。順位カーソルは単調。

時間 $O(N^2)$、入力を除く追加空間 $O(N)$。
