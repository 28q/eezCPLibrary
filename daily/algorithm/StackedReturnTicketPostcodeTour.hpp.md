---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackedReturnTicketPostcodeTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedReturnTicketPostcodeTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StackedReturnTicketPostcodeTour.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <string>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct PostcodeFlightTour{std::vector<int> order,from;};\n\
    inline std::optional<PostcodeFlightTour> stacked_return_ticket_postcode_tour(const\
    \ std::vector<std::string>& code,const std::vector<std::pair<int,int>>& roads){\n\
    \    using namespace transport_detail;int n=size(code.size());std::vector<std::vector<int>>\
    \ g(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    if(n==0)return PostcodeFlightTour{};\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return code[a]<code[b];});\n    for(int i=0;i<n;++i)check(!code[i].empty()\
    \ && code[i].size()==code[0].size() && (i==0 || code[order[i]]!=code[order[i-1]]));\n\
    \    int start=order[0];std::vector<int> stack{start},used(n),depth(n,-1);used[start]=1;depth[start]=0;PostcodeFlightTour\
    \ ans{{start},{-1}};\n    for(int cnt=1;cnt<n;++cnt){bool found=false;\n     \
    \   for(int v:order)if(!used[v]){int last=-1;for(int x:g[v])last=std::max(last,depth[x]);if(last<0)continue;\n\
    \            std::vector<int> seen(n),q;for(int i=0;i<=last;++i){seen[stack[i]]=1;q.push_back(stack[i]);}\n\
    \            for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(!used[u]\
    \ && !seen[u]){seen[u]=1;q.push_back(u);}\n            if(q.size()!=static_cast<std::size_t>(n-cnt+last+1))continue;\n\
    \            while(static_cast<int>(stack.size())>last+1){depth[stack.back()]=-1;stack.pop_back();}\n\
    \            ans.from.push_back(stack.back());ans.order.push_back(v);used[v]=1;depth[v]=static_cast<int>(stack.size());stack.push_back(v);found=true;break;\n\
    \        }\n        if(!found)return std::nullopt;\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedReturnTicketPostcodeTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StackedReturnTicketPostcodeTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <optional>\n\
    #include <string>\n#include <utility>\n\nnamespace eez::daily {\nstruct PostcodeFlightTour{std::vector<int>\
    \ order,from;};\ninline std::optional<PostcodeFlightTour> stacked_return_ticket_postcode_tour(const\
    \ std::vector<std::string>& code,const std::vector<std::pair<int,int>>& roads){\n\
    \    using namespace transport_detail;int n=size(code.size());std::vector<std::vector<int>>\
    \ g(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    if(n==0)return PostcodeFlightTour{};\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return code[a]<code[b];});\n    for(int i=0;i<n;++i)check(!code[i].empty()\
    \ && code[i].size()==code[0].size() && (i==0 || code[order[i]]!=code[order[i-1]]));\n\
    \    int start=order[0];std::vector<int> stack{start},used(n),depth(n,-1);used[start]=1;depth[start]=0;PostcodeFlightTour\
    \ ans{{start},{-1}};\n    for(int cnt=1;cnt<n;++cnt){bool found=false;\n     \
    \   for(int v:order)if(!used[v]){int last=-1;for(int x:g[v])last=std::max(last,depth[x]);if(last<0)continue;\n\
    \            std::vector<int> seen(n),q;for(int i=0;i<=last;++i){seen[stack[i]]=1;q.push_back(stack[i]);}\n\
    \            for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(!used[u]\
    \ && !seen[u]){seen[u]=1;q.push_back(u);}\n            if(q.size()!=static_cast<std::size_t>(n-cnt+last+1))continue;\n\
    \            while(static_cast<int>(stack.size())>last+1){depth[stack.back()]=-1;stack.pop_back();}\n\
    \            ans.from.push_back(stack.back());ans.order.push_back(v);used[v]=1;depth[v]=static_cast<int>(stack.size());stack.push_back(v);found=true;break;\n\
    \        }\n        if(!found)return std::nullopt;\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StackedReturnTicketPostcodeTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_21.cpp
  - tests/sequence_transport/official2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackedReturnTicketPostcodeTour.hpp
layout: document
title: "\u30B9\u30BF\u30C3\u30AF\u9006\u9806\u306E\u5E30\u9084\u5236\u7D04\u4E0B\u3067\
  \u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u521D\u8A2A\u554F\u756A\u53F7\u5217"
---

## 問題

同じ桁数の異なる駅番号と無向道路に対し、往路で未訪問駅に進み、復路は最後の未消化往路から戻る。全駅の初訪問番号列が辞書順最小になる巡回を求める。

## API

`stacked_return_ticket_postcode_tour(code, roads)`。駅識別子は同じ正の長さ・相異なる文字列。往路は未訪問駅に進み、戻るときだけ既存の往路を逆順に使う。空の網では空の旅程。

## 計算量

識別子長 $L$ として時間 $O(LN\log N+N^2(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

次に訪ねる候補を番号順に試す。現在の往路スタックで最も深く候補に接続できる駅から出れば、元に戻れなくなる駅の数は最小である。取り消した駅を除く残りの道路網で未訪問駅全てが残存スタックに連結なら、未訪問の各成分を DFS 式に巡り、必要に応じて復路券で戻れる。完了可能な最小の候補を毎回選ぶのが辞書順最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StackedReturnTicketPostcodeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=stacked_return_ticket_postcode_tour({"10","30","20"},{{0,1},{0,2}});
    assert(t && (t->order==std::vector<int>{0,2,1}) && t->from.back()==0);
}
~~~
{% endraw %}
