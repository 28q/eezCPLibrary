---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FunctionalGraph.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\
      \u30E3\u30F3\u30D7\u30FB\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rendezvous_and_routing.cpp
    title: tests/daily_rendezvous_and_routing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/FunctionalRendezvous.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalRendezvous.hpp
  bundledCode: "#line 2 \"daily/graph/FunctionalRendezvous.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalRendezvous.hpp.html\n\
    #line 2 \"daily/graph/FunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n#line 4 \"daily/graph/FunctionalRendezvous.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/graph/FunctionalRendezvous.hpp\"\n#include\
    \ <numeric>\n#include <optional>\n#line 11 \"daily/graph/FunctionalRendezvous.hpp\"\
    \n\nnamespace eez::daily {\nstruct RendezvousMeeting { std::uint64_t round; int\
    \ vertex; };\n\nclass FunctionalRendezvous {\n    using U=std::uint64_t;\n   \
    \ using I=std::int64_t;\n    FunctionalGraph graph_;\n    std::vector<int> phase_;\n\
    \    static I mod(I x,I m) { x%=m;return x<0?x+m:x; }\n    static I inverse(I\
    \ x,I m) {\n        I a=1,b=0,n=m;\n        while(n) {\n            const I q=x/n,\
    \ t=x-q*n,c=a-q*b;\n            x=n;n=t;a=b;b=c;\n        }\n        return mod(a,m);\n\
    \    }\npublic:\n    explicit FunctionalRendezvous(std::span<const int> successor):graph_(successor),phase_(graph_.size())\
    \ {\n        for(int c=0;c<graph_.cycle_count();++c) {\n            const auto\
    \ cycle=graph_.cycle(c);\n            for(std::size_t i=0;i<cycle.size();++i)\
    \ phase_[cycle[i]]=static_cast<int>(i);\n        }\n    }\n    // Return the first\
    \ simultaneous meeting at an integer round; both strides are positive.\n    std::optional<RendezvousMeeting>\
    \ first_meeting(int u,int v,U a=1,U b=1) const {\n        if(!a||!b) throw std::invalid_argument(\"\
    functional rendezvous requires positive strides\");\n        const U du=graph_.depth(u),dv=graph_.depth(v);\n\
    \        if(u==v) return RendezvousMeeting{0,u};\n        const int cid=graph_.cycle_id(u);\n\
    \        if(cid!=graph_.cycle_id(v)) return std::nullopt;\n        const U enter_u=du/a+U(du%a!=0),enter_v=dv/b+U(dv%b!=0);\n\
    \        if(a==b && du==dv && graph_.entry(u)==graph_.entry(v)) {\n          \
    \  U lo=0,hi=enter_u;\n            while(hi-lo>1) {\n                const U mid=lo+(hi-lo)/2;\n\
    \                if(graph_.jump(u,a*mid)==graph_.jump(v,b*mid)) hi=mid;\n    \
    \            else lo=mid;\n            }\n            if(hi<enter_u) return RendezvousMeeting{hi,graph_.jump(u,a*hi)};\n\
    \        } else if(a!=b) {\n            if(a<b) return first_meeting(v,u,b,a);\n\
    \            if(du>=dv && (du-dv)%(a-b)==0) {\n                const U t=(du-dv)/(a-b);\n\
    \                if(t<enter_u && t<enter_v) {\n                    const int pos=graph_.jump(u,a*t);\n\
    \                    if(pos==graph_.jump(v,b*t)) return RendezvousMeeting{t,pos};\n\
    \                }\n            }\n        }\n        const auto cycle=graph_.cycle(cid);\n\
    \        const I l=static_cast<I>(cycle.size());\n        const I pu=I(phase_[graph_.entry(u)])-I(du),pv=I(phase_[graph_.entry(v)])-I(dv);\n\
    \        const I aa=I(a%U(l)),bb=I(b%U(l)),diff=mod(aa-bb,l),rhs=mod(pv-pu,l);\n\
    \        const I divisor=std::gcd(diff,l);\n        if(rhs%divisor) return std::nullopt;\n\
    \        const I period=l/divisor;\n        const I t0=period==1?0:(rhs/divisor*inverse(diff/divisor,period))%period;\n\
    \        const I lower=static_cast<I>(std::max(enter_u,enter_v));\n        const\
    \ I t=lower+mod(t0-lower,period);\n        const I pos=mod(mod(pu,l)+aa*(t%l),l);\n\
    \        return RendezvousMeeting{U(t),cycle[static_cast<std::size_t>(pos)]};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalRendezvous.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FunctionalRendezvous.hpp.html\n\
    #include \"FunctionalGraph.hpp\"\n#include <algorithm>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RendezvousMeeting { std::uint64_t\
    \ round; int vertex; };\n\nclass FunctionalRendezvous {\n    using U=std::uint64_t;\n\
    \    using I=std::int64_t;\n    FunctionalGraph graph_;\n    std::vector<int>\
    \ phase_;\n    static I mod(I x,I m) { x%=m;return x<0?x+m:x; }\n    static I\
    \ inverse(I x,I m) {\n        I a=1,b=0,n=m;\n        while(n) {\n           \
    \ const I q=x/n, t=x-q*n,c=a-q*b;\n            x=n;n=t;a=b;b=c;\n        }\n \
    \       return mod(a,m);\n    }\npublic:\n    explicit FunctionalRendezvous(std::span<const\
    \ int> successor):graph_(successor),phase_(graph_.size()) {\n        for(int c=0;c<graph_.cycle_count();++c)\
    \ {\n            const auto cycle=graph_.cycle(c);\n            for(std::size_t\
    \ i=0;i<cycle.size();++i) phase_[cycle[i]]=static_cast<int>(i);\n        }\n \
    \   }\n    // Return the first simultaneous meeting at an integer round; both\
    \ strides are positive.\n    std::optional<RendezvousMeeting> first_meeting(int\
    \ u,int v,U a=1,U b=1) const {\n        if(!a||!b) throw std::invalid_argument(\"\
    functional rendezvous requires positive strides\");\n        const U du=graph_.depth(u),dv=graph_.depth(v);\n\
    \        if(u==v) return RendezvousMeeting{0,u};\n        const int cid=graph_.cycle_id(u);\n\
    \        if(cid!=graph_.cycle_id(v)) return std::nullopt;\n        const U enter_u=du/a+U(du%a!=0),enter_v=dv/b+U(dv%b!=0);\n\
    \        if(a==b && du==dv && graph_.entry(u)==graph_.entry(v)) {\n          \
    \  U lo=0,hi=enter_u;\n            while(hi-lo>1) {\n                const U mid=lo+(hi-lo)/2;\n\
    \                if(graph_.jump(u,a*mid)==graph_.jump(v,b*mid)) hi=mid;\n    \
    \            else lo=mid;\n            }\n            if(hi<enter_u) return RendezvousMeeting{hi,graph_.jump(u,a*hi)};\n\
    \        } else if(a!=b) {\n            if(a<b) return first_meeting(v,u,b,a);\n\
    \            if(du>=dv && (du-dv)%(a-b)==0) {\n                const U t=(du-dv)/(a-b);\n\
    \                if(t<enter_u && t<enter_v) {\n                    const int pos=graph_.jump(u,a*t);\n\
    \                    if(pos==graph_.jump(v,b*t)) return RendezvousMeeting{t,pos};\n\
    \                }\n            }\n        }\n        const auto cycle=graph_.cycle(cid);\n\
    \        const I l=static_cast<I>(cycle.size());\n        const I pu=I(phase_[graph_.entry(u)])-I(du),pv=I(phase_[graph_.entry(v)])-I(dv);\n\
    \        const I aa=I(a%U(l)),bb=I(b%U(l)),diff=mod(aa-bb,l),rhs=mod(pv-pu,l);\n\
    \        const I divisor=std::gcd(diff,l);\n        if(rhs%divisor) return std::nullopt;\n\
    \        const I period=l/divisor;\n        const I t0=period==1?0:(rhs/divisor*inverse(diff/divisor,period))%period;\n\
    \        const I lower=static_cast<I>(std::max(enter_u,enter_v));\n        const\
    \ I t=lower+mod(t0-lower,period);\n        const I pos=mod(mod(pu,l)+aa*(t%l),l);\n\
    \        return RendezvousMeeting{U(t),cycle[static_cast<std::size_t>(pos)]};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/FunctionalGraph.hpp
  isVerificationFile: false
  path: daily/graph/FunctionalRendezvous.hpp
  requiredBy:
  - tests/daily_rendezvous_and_routing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FunctionalRendezvous.hpp
layout: document
title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u56FA\u5B9A\u6B69\u5E45\u306B\u3088\u308B\
  \u6700\u5C0F\u540C\u6642\u5230\u9054\u6642\u523B"
---

関数グラフの遷移 $f$、頂点 $u,v$、正整数 $a,b$ に対し、$f^{at}(u)=f^{bt}(v)$ を満たす最小の非負整数 $t$ とその頂点を求める。

## 問題例

例えば $a=1,b=2$ の場合、同じ整数時刻 $t$ に $u$ から $t$ 歩、$v$ から $2t$ 歩進んだ頂点を比較する。

閉路に入る前は残り深さを比較し、両方が閉路に入った後は位置の合同式を解く。

## API

`FunctionalRendezvous(successor)`: 各頂点から一歩進んだ先の頂点を格納した列を受け取る。後続頂点は $0$ 以上 $N$ 未満。空列の構築も可能だが、有効な照会はない。
`first_meeting(u,v,a=1,b=1)`: 頂点 `u,v` から1時刻ごとにそれぞれ `a,b` 歩進めます。
最初の合流があれば `RendezvousMeeting{round, vertex}`、なければ `nullopt`。
歩数は正の `uint64_t`。$0$ は `std::invalid_argument` で、同じ頂点から出発する場合でも例外。範囲外の初期頂点・後続頂点は `std::out_of_range`。照会では頂点より先に歩数を検査する。
有効な歩数で同じ頂点から出発すると、時刻 $0$ を返します。
整数時刻の途中の通過頂点の一致は数えない。
歩数は二者間で異なってよいが、時刻によらず一定。各整数時刻の頂点のみ比較する。成功時の最小時刻は高々 $N-1$。

## 計算量

構築・領域 $O(N)$、クエリ $O(\log^2 N)$（同速で同じ深さの尾の二分探索）、その他 $O(\log N)$。頂点が $1$ 個なら有効な照会は定数時間。
頂点数を $N$ とし、各歩を逐次シミュレートしない。

```cpp
#include "daily/graph/FunctionalRendezvous.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> successor{1, 2, 0};
    const auto hit = FunctionalRendezvous(successor).first_meeting(0, 1, 2, 1);
    assert(hit && hit->round == 1 && hit->vertex == 2);
}
```
