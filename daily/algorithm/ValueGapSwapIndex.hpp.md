---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_value_gap_swap_index.cpp
    title: tests/daily_value_gap_swap_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueGapSwapIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/ValueGapSwapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Each move\
    \ can swap ANY two positions if their CURRENT values differ by <= L.\nclass ValueGapSwapIndex\
    \ {\n    using S=std::size_t; using I=std::int64_t; using U=std::uint64_t;\n \
    \   std::vector<I> value_;\n    std::vector<int> jump_,depth_,pre_;\n    std::vector<int>\
    \ order_,rank_,begin_,component_,component_begin_,representative_;\n    U limit_;\n\
    \    static U gap(I lo,I hi) { return static_cast<U>(hi)-static_cast<U>(lo); }\n\
    \    template<class Seq,class Use>\n    bool match(const Seq& q,Use use) const\
    \ {\n        if(q.size()!=order_.size()) return false;\n        auto next=begin_;\n\
    \        for (S i=0;i<q.size();++i) {\n            const I x=q[i];\n         \
    \   auto it=std::lower_bound(value_.begin(),value_.end(),x);\n            if(it==value_.end()\
    \ || *it!=x) return false;\n            const S b=static_cast<S>(it-value_.begin());\n\
    \            if(component_[b]!=component_[rank_[i]] || next[b]==begin_[b+1]) return\
    \ false;\n            use(i,order_[next[b]++]);\n        }\n        return true;\n\
    \    }\npublic:\n    class Plan {\n        friend class ValueGapSwapIndex;\n \
    \       // low/high are ranks of endpoint values; mode: 0 virtual equal-label\n\
    \        // relabelling, 1 direct allowed swap, 2 chain of distinct values.\n\
    \        struct Move {int u,v,low,high,mode;};\n        int n_=0; U count_=0;\n\
    \        std::vector<int> rep_,jump_;\n        std::vector<Move> moves_;\n   \
    \ public:\n        U count() const { return count_; }\n        template<class\
    \ Emit> void for_each_swap(Emit emit) const {\n            std::vector<int> where(n_);std::iota(where.begin(),where.end(),0);\n\
    \            std::vector<int> route;\n            auto exchange=[&](int a,int\
    \ b) {emit(where[a],where[b]); std::swap(where[a],where[b]);};\n            for(auto\
    \ [u,v,l,r,mode]:moves_) {\n                if(mode==0) {std::swap(where[u],where[v]);\
    \ continue;}\n                if(mode==1) {exchange(u,v);continue;}\n        \
    \        route.clear(); route.push_back(u);\n                for(int x=l;jump_[x]<r;)\
    \ {x=jump_[x];route.push_back(rep_[x]);}\n                route.push_back(v);\n\
    \                for(S j=1;j<route.size();++j) exchange(route[j-1],route[j]);\n\
    \                for(S j=route.size()-2;j>0;--j) exchange(route[j-1],route[j]);\n\
    \            }\n        }\n    };\n\n    template<class Seq,std::integral Limit>\n\
    \        requires std::signed_integral<typename Seq::value_type> && (sizeof(typename\
    \ Seq::value_type)<=8 && sizeof(Limit)<=8)\n    ValueGapSwapIndex(const Seq& p,\
    \ Limit limit) : limit_(static_cast<U>(limit)) {\n        if constexpr(std::signed_integral<Limit>)\n\
    \            if(limit<0) throw std::invalid_argument(\"negative value gap\");\n\
    \        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n      \
    \      throw std::length_error(\"too many swap positions\");\n        const int\
    \ n=static_cast<int>(p.size());\n        order_.resize(n); rank_.resize(n); std::iota(order_.begin(),order_.end(),0);\n\
    \        std::sort(order_.begin(),order_.end(),[&](int a,int b){\n           \
    \ return p[a]!=p[b]?p[a]<p[b]:a<b;\n        });\n        for(int j=0;j<n;++j)\
    \ {\n            const int i=order_[j]; const I x=p[i];\n            if(value_.empty()\
    \ || x!=value_.back()) {\n                if(value_.empty() || gap(value_.back(),x)>limit_)\
    \ component_begin_.push_back(j);\n                component_.push_back(static_cast<int>(component_begin_.size()-1));\n\
    \                begin_.push_back(j);value_.push_back(x);representative_.push_back(i);\n\
    \            }\n            rank_[i]=static_cast<int>(value_.size()-1);\n    \
    \    }\n        begin_.push_back(n);component_begin_.push_back(n);\n\n       \
    \ // f(i): furthest value rank reachable in one step to the right.\n        //\
    \ View i -> f(i) as a rooted forest, with children ordered by rank.\n        const\
    \ int d=static_cast<int>(value_.size());\n        jump_.resize(d);depth_.assign(d,0);pre_.resize(d);\n\
    \        std::vector<std::vector<int>> child(d);\n        for(int i=0,j=0;i<d;++i)\
    \ {\n            j=std::max(j,i);\n            while(j+1<d && gap(value_[i],value_[j+1])<=limit_)\
    \ ++j;\n            jump_[i]=j; if(i!=j) child[j].push_back(i);\n        }\n \
    \       for(int i=d-1;i>=0;--i) if(jump_[i]!=i) depth_[i]=depth_[jump_[i]]+1;\n\
    \        int clock=0;std::vector<int> stack;\n        for(int i=0;i<d;++i) if(jump_[i]==i)\
    \ {\n            stack.push_back(i);\n            while(!stack.empty()) {\n  \
    \              int v=stack.back();stack.pop_back();pre_[v]=clock++;\n        \
    \        stack.insert(stack.end(),child[v].rbegin(),child[v].rend());\n      \
    \      }\n        }\n    }\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    bool reachable(const\
    \ Seq& q) const { return match(q,[](S,int){}); }\n\n    // Lexicographically smallest\
    \ or largest reachable array.\n    std::vector<I> lexicographic(bool largest=false)\
    \ const {\n        auto next=component_begin_;\n        std::vector<I> out;out.reserve(order_.size());\n\
    \        for(int b:rank_) {\n            int c=component_[b];\n            const\
    \ int pos=largest?--next[c+1]:next[c]++;\n            out.push_back(value_[rank_[order_[pos]]]);\n\
    \        }\n        return out;\n    }\n    // Return a compact executable witness.\
    \ Its length need NOT be the minimum.\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    std::optional<Plan>\
    \ plan(const Seq& q) const {\n        Plan out;out.n_=static_cast<int>(order_.size());out.rep_=representative_;out.jump_=jump_;\n\
    \        std::vector<int> at(order_.size()),where(order_.size());\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        bool ok=match(q,[&](S i,int v) {\n            int u=at[i]; if(u==v) return;\n\
    \            const int j=where[v];std::swap(at[i],at[j]);std::swap(where[u],where[v]);\n\
    \            int a=rank_[u],b=rank_[v];if(a>b){std::swap(a,b);std::swap(u,v);}\n\
    \            int mode=a==b?0:gap(value_[a],value_[b])<=limit_?1:2;\n         \
    \   out.moves_.push_back({u,v,a,b,mode});\n            if(mode!=0) {\n       \
    \         // At depth[b], the ancestor of a is before b exactly when\n       \
    \         // pre[a] < pre[b]. In that case one more greedy hop is needed.\n  \
    \              const int hops=depth_[a]-depth_[b]+static_cast<int>(pre_[a]<pre_[b]);\n\
    \                out.count_+=2*static_cast<U>(hops)-1;\n            }\n      \
    \  });\n        if(!ok) return std::nullopt;\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueGapSwapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Each move\
    \ can swap ANY two positions if their CURRENT values differ by <= L.\nclass ValueGapSwapIndex\
    \ {\n    using S=std::size_t; using I=std::int64_t; using U=std::uint64_t;\n \
    \   std::vector<I> value_;\n    std::vector<int> jump_,depth_,pre_;\n    std::vector<int>\
    \ order_,rank_,begin_,component_,component_begin_,representative_;\n    U limit_;\n\
    \    static U gap(I lo,I hi) { return static_cast<U>(hi)-static_cast<U>(lo); }\n\
    \    template<class Seq,class Use>\n    bool match(const Seq& q,Use use) const\
    \ {\n        if(q.size()!=order_.size()) return false;\n        auto next=begin_;\n\
    \        for (S i=0;i<q.size();++i) {\n            const I x=q[i];\n         \
    \   auto it=std::lower_bound(value_.begin(),value_.end(),x);\n            if(it==value_.end()\
    \ || *it!=x) return false;\n            const S b=static_cast<S>(it-value_.begin());\n\
    \            if(component_[b]!=component_[rank_[i]] || next[b]==begin_[b+1]) return\
    \ false;\n            use(i,order_[next[b]++]);\n        }\n        return true;\n\
    \    }\npublic:\n    class Plan {\n        friend class ValueGapSwapIndex;\n \
    \       // low/high are ranks of endpoint values; mode: 0 virtual equal-label\n\
    \        // relabelling, 1 direct allowed swap, 2 chain of distinct values.\n\
    \        struct Move {int u,v,low,high,mode;};\n        int n_=0; U count_=0;\n\
    \        std::vector<int> rep_,jump_;\n        std::vector<Move> moves_;\n   \
    \ public:\n        U count() const { return count_; }\n        template<class\
    \ Emit> void for_each_swap(Emit emit) const {\n            std::vector<int> where(n_);std::iota(where.begin(),where.end(),0);\n\
    \            std::vector<int> route;\n            auto exchange=[&](int a,int\
    \ b) {emit(where[a],where[b]); std::swap(where[a],where[b]);};\n            for(auto\
    \ [u,v,l,r,mode]:moves_) {\n                if(mode==0) {std::swap(where[u],where[v]);\
    \ continue;}\n                if(mode==1) {exchange(u,v);continue;}\n        \
    \        route.clear(); route.push_back(u);\n                for(int x=l;jump_[x]<r;)\
    \ {x=jump_[x];route.push_back(rep_[x]);}\n                route.push_back(v);\n\
    \                for(S j=1;j<route.size();++j) exchange(route[j-1],route[j]);\n\
    \                for(S j=route.size()-2;j>0;--j) exchange(route[j-1],route[j]);\n\
    \            }\n        }\n    };\n\n    template<class Seq,std::integral Limit>\n\
    \        requires std::signed_integral<typename Seq::value_type> && (sizeof(typename\
    \ Seq::value_type)<=8 && sizeof(Limit)<=8)\n    ValueGapSwapIndex(const Seq& p,\
    \ Limit limit) : limit_(static_cast<U>(limit)) {\n        if constexpr(std::signed_integral<Limit>)\n\
    \            if(limit<0) throw std::invalid_argument(\"negative value gap\");\n\
    \        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n      \
    \      throw std::length_error(\"too many swap positions\");\n        const int\
    \ n=static_cast<int>(p.size());\n        order_.resize(n); rank_.resize(n); std::iota(order_.begin(),order_.end(),0);\n\
    \        std::sort(order_.begin(),order_.end(),[&](int a,int b){\n           \
    \ return p[a]!=p[b]?p[a]<p[b]:a<b;\n        });\n        for(int j=0;j<n;++j)\
    \ {\n            const int i=order_[j]; const I x=p[i];\n            if(value_.empty()\
    \ || x!=value_.back()) {\n                if(value_.empty() || gap(value_.back(),x)>limit_)\
    \ component_begin_.push_back(j);\n                component_.push_back(static_cast<int>(component_begin_.size()-1));\n\
    \                begin_.push_back(j);value_.push_back(x);representative_.push_back(i);\n\
    \            }\n            rank_[i]=static_cast<int>(value_.size()-1);\n    \
    \    }\n        begin_.push_back(n);component_begin_.push_back(n);\n\n       \
    \ // f(i): furthest value rank reachable in one step to the right.\n        //\
    \ View i -> f(i) as a rooted forest, with children ordered by rank.\n        const\
    \ int d=static_cast<int>(value_.size());\n        jump_.resize(d);depth_.assign(d,0);pre_.resize(d);\n\
    \        std::vector<std::vector<int>> child(d);\n        for(int i=0,j=0;i<d;++i)\
    \ {\n            j=std::max(j,i);\n            while(j+1<d && gap(value_[i],value_[j+1])<=limit_)\
    \ ++j;\n            jump_[i]=j; if(i!=j) child[j].push_back(i);\n        }\n \
    \       for(int i=d-1;i>=0;--i) if(jump_[i]!=i) depth_[i]=depth_[jump_[i]]+1;\n\
    \        int clock=0;std::vector<int> stack;\n        for(int i=0;i<d;++i) if(jump_[i]==i)\
    \ {\n            stack.push_back(i);\n            while(!stack.empty()) {\n  \
    \              int v=stack.back();stack.pop_back();pre_[v]=clock++;\n        \
    \        stack.insert(stack.end(),child[v].rbegin(),child[v].rend());\n      \
    \      }\n        }\n    }\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    bool reachable(const\
    \ Seq& q) const { return match(q,[](S,int){}); }\n\n    // Lexicographically smallest\
    \ or largest reachable array.\n    std::vector<I> lexicographic(bool largest=false)\
    \ const {\n        auto next=component_begin_;\n        std::vector<I> out;out.reserve(order_.size());\n\
    \        for(int b:rank_) {\n            int c=component_[b];\n            const\
    \ int pos=largest?--next[c+1]:next[c]++;\n            out.push_back(value_[rank_[order_[pos]]]);\n\
    \        }\n        return out;\n    }\n    // Return a compact executable witness.\
    \ Its length need NOT be the minimum.\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    std::optional<Plan>\
    \ plan(const Seq& q) const {\n        Plan out;out.n_=static_cast<int>(order_.size());out.rep_=representative_;out.jump_=jump_;\n\
    \        std::vector<int> at(order_.size()),where(order_.size());\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        bool ok=match(q,[&](S i,int v) {\n            int u=at[i]; if(u==v) return;\n\
    \            const int j=where[v];std::swap(at[i],at[j]);std::swap(where[u],where[v]);\n\
    \            int a=rank_[u],b=rank_[v];if(a>b){std::swap(a,b);std::swap(u,v);}\n\
    \            int mode=a==b?0:gap(value_[a],value_[b])<=limit_?1:2;\n         \
    \   out.moves_.push_back({u,v,a,b,mode});\n            if(mode!=0) {\n       \
    \         // At depth[b], the ancestor of a is before b exactly when\n       \
    \         // pre[a] < pre[b]. In that case one more greedy hop is needed.\n  \
    \              const int hops=depth_[a]-depth_[b]+static_cast<int>(pre_[a]<pre_[b]);\n\
    \                out.count_+=2*static_cast<U>(hops)-1;\n            }\n      \
    \  });\n        if(!ok) return std::nullopt;\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValueGapSwapIndex.hpp
  requiredBy:
  - tests/daily_value_gap_swap_index.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValueGapSwapIndex.hpp
layout: document
title: "\u73FE\u5728\u306E\u5024\u306E\u5DEE\u304C\u95BE\u5024\u4EE5\u4E0B\u306E\u4EA4\
  \u63DB\uFF08\u5230\u9054\u5224\u5B9A\u30FB\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u624B\
  \u9806\uFF09"
---

## 問題

整数列 $P$ と非負整数 $L$ が与えられる。**今その位置にある値**が $\lvert P_i-P_j\rvert\le L$ を満たせば、任意の位置 $i,j$ を交換できる。このとき、到達可能な辞書順最小・最大の列、および指定した列 $Q$ への到達可否と交換手順を求める。添字間の距離による制限ではない。

たとえば $P=(7,1,4,20), L=3$ では、1 と 7 を直接交換できないが、4 を仲介して $(1,4,7,20)$ にできる。20 は他の値と交換できず動かない。

## API

| 呼び出し | 戻り値 |
|---|---|
| `ValueGapSwapIndex idx(p,L)` | 元列と閾値を固定して前処理する |
| `idx.reachable(q)` | $q$ に到達できるか |
| `idx.lexicographic()`, `idx.lexicographic(true)` | 到達可能な辞書順最小列、最大列（`vector<int64_t>`） |
| `idx.plan(q)` | `optional<Plan>`。不可なら `nullopt`、可能なら圧縮した交換手順 |
| `plan.count()` | 構成した手順の実交換数（`uint64_t`）。**最小手数ではない** |
| `plan.for_each_swap(emit)` | `emit(i,j)` に実行順の現在位置を渡す。等しい値同士の交換を出力しない |

入力の値は 64 ビット以下の符号付き整数。列長は `int` の範囲で、長さ・多重集合が違う目標は到達できない。閾値は 64 ビット以下の整数、負なら `invalid_argument`。符号付き整数の両端でも差のオーバーフローを起こさない。空列の辞書順最小・最大は空列で、空列から空列への手順は 0 回。

~~~cpp
#include "daily/algorithm/ValueGapSwapIndex.hpp"
#include <cassert>
int main() {
    std::vector<int> p{7,1,4,20}, q{1,4,7,20};
    eez::daily::ValueGapSwapIndex idx(p,3);
    assert(idx.lexicographic() == std::vector<std::int64_t>(q.begin(),q.end()));
    assert(!idx.reachable(std::vector<int>{20,1,4,7}));
    auto plan=idx.plan(q); assert(plan);
    plan->for_each_swap([&](int i,int j){ std::swap(p[i],p[j]); });
    assert(p==q);
}
~~~

## 到達可能な列

値をソートし、隣り合う異なる値の差が $L$ を超える場所でグループを分ける。異なるグループの値は交換されないので、各位置の所属グループは不変。同一グループ内では、隣り合う値を順に仲介させて任意の 2 要素を交換できる。したがって **$P,Q$ の多重集合が等しく、すべての位置で値の所属グループが同じ**ことが必要十分。辞書順最小には、各グループの値を元の位置の昇順に小さい順に割り当てる。最大なら逆順にする。

## 手順と計算量

目標の各位置に配置する元の要素を決め、位置を左から確定する。直接交換できない 2 値の交換は、小さい端から届く最も大きい値へ跳ぶ道に展開する。距離 $d$ の道を進み、最後の辺を除いて戻ると、途中の要素をすべて復元して端の 2 要素だけを交換できる（$2d-1$ 回）。最も遠くへ跳ぶ貪欲法はこの 2 値間で最小ホップとなるが、**列全体で最小の交換手順を保証しない**。

回数の照会では道を展開しない。各値ランク $a$ から右へ届く最大ランク $f(a)$ への辺を親辺とする森を用意する。$f$ が単調なので、同じ成分では右ほど深さが浅く（同値可）、各深さ内の頂点はランクの昇順と子を昇順に訪ねる DFS 順が一致する。$a<b$ に対し深さを $b$ と揃えるまで親へ進み、その時点の頂点が $b$ より左ならさらに 1 ホップ必要。この最後の判定は $a$ と $b$ の DFS 順の比較だけで行える。

長さ $N$、異なる値の数 $D$、出力する実交換数 $K$ に対し、前処理は $O(N\log N)$ 時間・$O(N)$ 空間。辞書順最小・最大は $O(N)$ 時間、到達判定と圧縮手順の構築は $O(N\log D)$ 時間（$D\le1$ は $O(N)$）。手順は $O(N)$ 空間で保持し、回数の取得は $O(1)$。全展開は $O(N+K)$ 時間、$O(N)$ 作業領域。$K$ は二次になり得る。
