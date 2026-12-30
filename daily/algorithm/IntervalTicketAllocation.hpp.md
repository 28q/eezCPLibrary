---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalTicketAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalTicketAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalTicketAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalTicketAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct IntervalTicketStock{std::size_t left,right;int stock;};\n\
    struct IntervalTicketUse{std::size_t group,position;std::int64_t times;};\n//\
    \ A ticket is consumed at exactly one position of its interval, adding one unit.\n\
    inline std::optional<std::vector<IntervalTicketUse>> interval_ticket_allocation(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const IntervalTicketStock>\
    \ groups){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ order;\n    for(std::size_t j=0;j<groups.size();++j){\n        const auto [l,r,c]=groups[j];if(l>r\
    \ || r>p.size() || c<0)return std::nullopt;\n        if(c)order.emplace_back(l,j);\n\
    \    }\n    std::sort(order.begin(),order.end());using E=std::tuple<std::size_t,std::size_t,std::int64_t>;\n\
    \    std::priority_queue<E,std::vector<E>,std::greater<E>> heap;\n    std::vector<IntervalTicketUse>\
    \ ans;std::size_t pos=0;\n    for(std::size_t i=0;i<p.size();++i){\n        auto\
    \ need=std::int64_t(q[i])-p[i];if(need<0)return std::nullopt;\n        while(pos<order.size()\
    \ && order[pos].first==i){\n            const auto j=order[pos++].second;heap.emplace(groups[j].right,j,groups[j].stock);\n\
    \        }\n        while(need){\n            while(!heap.empty() && std::get<0>(heap.top())<=i)heap.pop();\n\
    \            if(heap.empty())return std::nullopt;\n            auto [r,j,c]=heap.top();heap.pop();const\
    \ auto take=std::min(c,need);ans.push_back({j,i,take});\n            if(take<c)heap.emplace(r,j,c-take);\n\
    \            need-=take;\n        }\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalTicketAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalTicketAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct IntervalTicketStock{std::size_t left,right;int stock;};\n\
    struct IntervalTicketUse{std::size_t group,position;std::int64_t times;};\n//\
    \ A ticket is consumed at exactly one position of its interval, adding one unit.\n\
    inline std::optional<std::vector<IntervalTicketUse>> interval_ticket_allocation(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const IntervalTicketStock>\
    \ groups){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ order;\n    for(std::size_t j=0;j<groups.size();++j){\n        const auto [l,r,c]=groups[j];if(l>r\
    \ || r>p.size() || c<0)return std::nullopt;\n        if(c)order.emplace_back(l,j);\n\
    \    }\n    std::sort(order.begin(),order.end());using E=std::tuple<std::size_t,std::size_t,std::int64_t>;\n\
    \    std::priority_queue<E,std::vector<E>,std::greater<E>> heap;\n    std::vector<IntervalTicketUse>\
    \ ans;std::size_t pos=0;\n    for(std::size_t i=0;i<p.size();++i){\n        auto\
    \ need=std::int64_t(q[i])-p[i];if(need<0)return std::nullopt;\n        while(pos<order.size()\
    \ && order[pos].first==i){\n            const auto j=order[pos++].second;heap.emplace(groups[j].right,j,groups[j].stock);\n\
    \        }\n        while(need){\n            while(!heap.empty() && std::get<0>(heap.top())<=i)heap.pop();\n\
    \            if(heap.empty())return std::nullopt;\n            auto [r,j,c]=heap.top();heap.pop();const\
    \ auto take=std::min(c,need);ans.push_back({j,i,take});\n            if(take<c)heap.emplace(r,j,c-take);\n\
    \            need-=take;\n        }\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalTicketAllocation.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalTicketAllocation.hpp
layout: document
title: "\u5404\u6307\u5B9A\u533A\u9593\u306E\u6709\u9650\u56DE\u6570\u306E\u4E00\u70B9\
  \u52A0\u7B97\u3067\u76EE\u6A19\u5217\u3078\u306E\u5909\u63DB\u5224\u5B9A"
---

選択区間の使用可能範囲と使用個数上限が与えられる。各使用回を範囲内の一点にだけ割り当てて不足量を満たせるか判定する。 使ったグループ・位置・枚数の圧縮列。

## API

`eez::daily::interval_ticket_allocation(p,q,groups)`

グループは [left,right), stock。未使用のまま残せる。長さ違い、負の在庫、範囲外、不能なら `std::nullopt`。

**計算量：** グループ数 $M$ として $O((N+M)\log(M+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalTicketAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(2),q{2,1};
    std::vector<IntervalTicketStock> g{ {0,2,1},{0,1,2} };
    auto a=interval_ticket_allocation(p,q,g);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

左の位置から順に、使用可能な未使用券のうち終点が最も早いものを消費する。より後まで使える券をここに充てる解が存在しても、先に失効する券と入れ替えられる。今後に回す券の有効範囲は狭まらない。位置または券グループを一つ処理し切る単位でまとめるため、大きな在庫を展開しない。
