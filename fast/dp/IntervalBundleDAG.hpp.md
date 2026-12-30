---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/interval_bundle_dag.cpp
    title: tests/interval_bundle_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/IntervalBundleDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/IntervalBundleDAG.hpp
  bundledCode: "#line 2 \"fast/dp/IntervalBundleDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/IntervalBundleDAG.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <map>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Vertices 0..n-1, fixed arc i->i+1 of weight skip,\
    \ plus live handles for\n// complete forward interval pairs. Handles are distinct\
    \ even when overlapping.\n// Each evaluation sweeps the current compressed endpoints\
    \ from scratch.\ntemplate<class Semiring>\nclass IntervalBundleDAG {\npublic:\n\
    \    using T = typename Semiring::value_type;\n    using Interval = std::pair<long\
    \ long,long long>;\n    struct Seed { long long l,r; T value; };\n\nprivate:\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    struct Bundle { long long l,r,s,t; T weight; };\n    // For\
    \ incoming dp x and a uniform additive input y over a segment,\n    // last =\
    \ x*p + y*s ; sum = x*t + y*d. Multiplication is ordered.\n    struct Transfer\
    \ { T p,t,s,d; };\n    struct Event { int l,r,next_begin,next_end; T weight; };\n\
    \    static constexpr int limit = INT_MAX/16;\n    long long n_;\n    Semiring\
    \ op_;\n    T skip_;\n    std::map<int,Bundle> edges_;\n\n    void interval(long\
    \ long l, long long r) const {\n        if (l < 0 || r < 0 || l > n_ || r > n_)\
    \ throw std::out_of_range(\"bundle interval\");\n        if (l > r) throw std::invalid_argument(\"\
    bundle order\");\n    }\n    Transfer join(const Transfer& a, const Transfer&\
    \ b) const {\n        return {\n            op_.mul(a.p,b.p),\n            op_.add(a.t,op_.mul(a.p,b.t)),\n\
    \            op_.add(op_.mul(a.s,b.p),b.s),\n            op_.add(op_.add(a.d,op_.mul(a.s,b.t)),b.d)\n\
    \        };\n    }\n    // Only addition is commutative; no subtraction is assumed.\n\
    \    class SumTree {\n        int n;\n        const Semiring& op;\n        std::vector<T>\
    \ tree;\n    public:\n        SumTree(int m, const Semiring& rule)\n         \
    \   : n(std::max(m,1)), op(rule), tree(2*n,op.zero()) {}\n        void set(int\
    \ i, const T& value) {\n            tree[i+=n] = value;\n            for (i/=2;\
    \ i; i/=2) tree[i] = op.add(tree[i*2],tree[i*2+1]);\n        }\n        const\
    \ T& all() const { return tree[1]; }\n        T sum(int l, int r) const {\n  \
    \          T z = op.zero();\n            for (l+=n,r+=n; l<r; l/=2,r/=2) {\n \
    \               if (l&1) z = op.add(z,tree[l++]);\n                if (r&1) z\
    \ = op.add(z,tree[--r]);\n            }\n            return z;\n        }\n  \
    \  };\n\npublic:\n    IntervalBundleDAG(long long n, T skip, Semiring op)\n  \
    \      : n_(n), op_(std::move(op)), skip_(std::move(skip)) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"bundle vertex count\");\n    }\n    int size()\
    \ const { return int(edges_.size()); }\n    void set(int id, long long l, long\
    \ long r, long long s, long long t, const T& weight) {\n        interval(l,r);\n\
    \        interval(s,t);\n        if (l == r || s == t || r > s) throw std::invalid_argument(\"\
    bundle direction\");\n        if (size() == limit && !edges_.contains(id)) throw\
    \ std::length_error(\"bundle count\");\n        edges_.insert_or_assign(id,Bundle{l,r,s,t,weight});\n\
    \    }\n    bool erase(int id) { return edges_.erase(id) != 0; }\n\n    std::vector<T>\
    \ evaluate(const std::vector<Seed>& seeds,\n                            const\
    \ std::vector<Interval>& targets) const {\n        if (seeds.size() > limit ||\
    \ targets.size() > limit ||\n            edges_.size()+seeds.size()+targets.size()\
    \ > limit)\n            throw std::length_error(\"bundle evaluation size\");\n\
    \        std::vector<long long> x{0,n_};\n        for (const auto& [id,e] : edges_)\n\
    \            x.insert(x.end(),{e.l,e.r,e.s,e.t});\n        for (const auto& e\
    \ : seeds) {\n            interval(e.l,e.r);\n            x.insert(x.end(),{e.l,e.r});\n\
    \        }\n        for (auto [l,r] : targets) {\n            interval(l,r);\n\
    \            x.insert(x.end(),{l,r});\n        }\n        if (targets.empty())\
    \ return {};\n        std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int cells = int(x.size())-1;\n        auto index = [&](long long p) {\n\
    \            return int(std::lower_bound(x.begin(),x.end(),p)-x.begin());\n  \
    \      };\n        std::vector<int> begin(cells+1,-1), end(cells+1,-1);\n    \
    \    std::vector<Event> event;\n        event.reserve(edges_.size()+seeds.size());\n\
    \        auto add = [&](int l, int r, int s, int t, const T& w) {\n          \
    \  if (s == t) return;\n            int id = int(event.size());\n            event.push_back({l,r,begin[s],end[t],w});\n\
    \            begin[s] = end[t] = id;\n        };\n        for (const auto& [id,e]\
    \ : edges_)\n            add(index(e.l),index(e.r),index(e.s),index(e.t),e.weight);\n\
    \        for (const auto& e : seeds) add(-1,-1,index(e.l),index(e.r),e.value);\n\
    \n        T zero = op_.zero(), one = op_.one();\n        std::vector<Transfer>\
    \ power;\n        if (n_) power.push_back({skip_,skip_,one,one});\n        for\
    \ (long long len=n_; len>1; len/=2)\n            power.push_back(join(power.back(),power.back()));\n\
    \        SumTree active(int(event.size()),op_), done(cells,op_);\n        T carry\
    \ = zero;\n        for (int i=0; i<cells; ++i) {\n            for (int j=end[i];\
    \ j>=0; j=event[j].next_end) active.set(j,zero);\n            for (int j=begin[i];\
    \ j>=0; j=event[j].next_begin) {\n                const auto& e = event[j];\n\
    \                // The source range is already final, even if it abuts this cell.\n\
    \                if (e.l < 0) active.set(j,e.weight);\n                else active.set(j,op_.mul(done.sum(e.l,e.r),e.weight));\n\
    \            }\n            long long length = x[i+1]-x[i];\n            int bit\
    \ = 0;\n            while (!(length&1)) {\n                length /= 2;\n    \
    \            ++bit;\n            }\n            Transfer a = power[bit];\n   \
    \         for (length/=2; length; length/=2) {\n                ++bit;\n     \
    \           if (length&1) a = join(a,power[bit]);\n            }\n           \
    \ done.set(i,op_.add(op_.mul(carry,a.t),op_.mul(active.all(),a.d)));\n       \
    \     carry = op_.add(op_.mul(carry,a.p),op_.mul(active.all(),a.s));\n       \
    \ }\n        std::vector<T> answer;\n        answer.reserve(targets.size());\n\
    \        for (auto [l,r] : targets) answer.push_back(done.sum(index(l),index(r)));\n\
    \        return answer;\n    }\n\n    // Sum over source and target vertices;\
    \ include the length-zero path.\n    T fold(long long l, long long r, long long\
    \ s, long long t) const {\n        return evaluate({{l,r,op_.one()}},{{s,t}}).front();\n\
    \    }\n    T path(long long u, long long v) const {\n        if (u < 0 || u >=\
    \ n_ || v < 0 || v >= n_) throw std::out_of_range(\"bundle vertex\");\n      \
    \  return fold(u,u+1,v,v+1);\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/IntervalBundleDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/IntervalBundleDAG.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <map>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Vertices 0..n-1, fixed arc i->i+1 of weight skip,\
    \ plus live handles for\n// complete forward interval pairs. Handles are distinct\
    \ even when overlapping.\n// Each evaluation sweeps the current compressed endpoints\
    \ from scratch.\ntemplate<class Semiring>\nclass IntervalBundleDAG {\npublic:\n\
    \    using T = typename Semiring::value_type;\n    using Interval = std::pair<long\
    \ long,long long>;\n    struct Seed { long long l,r; T value; };\n\nprivate:\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    struct Bundle { long long l,r,s,t; T weight; };\n    // For\
    \ incoming dp x and a uniform additive input y over a segment,\n    // last =\
    \ x*p + y*s ; sum = x*t + y*d. Multiplication is ordered.\n    struct Transfer\
    \ { T p,t,s,d; };\n    struct Event { int l,r,next_begin,next_end; T weight; };\n\
    \    static constexpr int limit = INT_MAX/16;\n    long long n_;\n    Semiring\
    \ op_;\n    T skip_;\n    std::map<int,Bundle> edges_;\n\n    void interval(long\
    \ long l, long long r) const {\n        if (l < 0 || r < 0 || l > n_ || r > n_)\
    \ throw std::out_of_range(\"bundle interval\");\n        if (l > r) throw std::invalid_argument(\"\
    bundle order\");\n    }\n    Transfer join(const Transfer& a, const Transfer&\
    \ b) const {\n        return {\n            op_.mul(a.p,b.p),\n            op_.add(a.t,op_.mul(a.p,b.t)),\n\
    \            op_.add(op_.mul(a.s,b.p),b.s),\n            op_.add(op_.add(a.d,op_.mul(a.s,b.t)),b.d)\n\
    \        };\n    }\n    // Only addition is commutative; no subtraction is assumed.\n\
    \    class SumTree {\n        int n;\n        const Semiring& op;\n        std::vector<T>\
    \ tree;\n    public:\n        SumTree(int m, const Semiring& rule)\n         \
    \   : n(std::max(m,1)), op(rule), tree(2*n,op.zero()) {}\n        void set(int\
    \ i, const T& value) {\n            tree[i+=n] = value;\n            for (i/=2;\
    \ i; i/=2) tree[i] = op.add(tree[i*2],tree[i*2+1]);\n        }\n        const\
    \ T& all() const { return tree[1]; }\n        T sum(int l, int r) const {\n  \
    \          T z = op.zero();\n            for (l+=n,r+=n; l<r; l/=2,r/=2) {\n \
    \               if (l&1) z = op.add(z,tree[l++]);\n                if (r&1) z\
    \ = op.add(z,tree[--r]);\n            }\n            return z;\n        }\n  \
    \  };\n\npublic:\n    IntervalBundleDAG(long long n, T skip, Semiring op)\n  \
    \      : n_(n), op_(std::move(op)), skip_(std::move(skip)) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"bundle vertex count\");\n    }\n    int size()\
    \ const { return int(edges_.size()); }\n    void set(int id, long long l, long\
    \ long r, long long s, long long t, const T& weight) {\n        interval(l,r);\n\
    \        interval(s,t);\n        if (l == r || s == t || r > s) throw std::invalid_argument(\"\
    bundle direction\");\n        if (size() == limit && !edges_.contains(id)) throw\
    \ std::length_error(\"bundle count\");\n        edges_.insert_or_assign(id,Bundle{l,r,s,t,weight});\n\
    \    }\n    bool erase(int id) { return edges_.erase(id) != 0; }\n\n    std::vector<T>\
    \ evaluate(const std::vector<Seed>& seeds,\n                            const\
    \ std::vector<Interval>& targets) const {\n        if (seeds.size() > limit ||\
    \ targets.size() > limit ||\n            edges_.size()+seeds.size()+targets.size()\
    \ > limit)\n            throw std::length_error(\"bundle evaluation size\");\n\
    \        std::vector<long long> x{0,n_};\n        for (const auto& [id,e] : edges_)\n\
    \            x.insert(x.end(),{e.l,e.r,e.s,e.t});\n        for (const auto& e\
    \ : seeds) {\n            interval(e.l,e.r);\n            x.insert(x.end(),{e.l,e.r});\n\
    \        }\n        for (auto [l,r] : targets) {\n            interval(l,r);\n\
    \            x.insert(x.end(),{l,r});\n        }\n        if (targets.empty())\
    \ return {};\n        std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int cells = int(x.size())-1;\n        auto index = [&](long long p) {\n\
    \            return int(std::lower_bound(x.begin(),x.end(),p)-x.begin());\n  \
    \      };\n        std::vector<int> begin(cells+1,-1), end(cells+1,-1);\n    \
    \    std::vector<Event> event;\n        event.reserve(edges_.size()+seeds.size());\n\
    \        auto add = [&](int l, int r, int s, int t, const T& w) {\n          \
    \  if (s == t) return;\n            int id = int(event.size());\n            event.push_back({l,r,begin[s],end[t],w});\n\
    \            begin[s] = end[t] = id;\n        };\n        for (const auto& [id,e]\
    \ : edges_)\n            add(index(e.l),index(e.r),index(e.s),index(e.t),e.weight);\n\
    \        for (const auto& e : seeds) add(-1,-1,index(e.l),index(e.r),e.value);\n\
    \n        T zero = op_.zero(), one = op_.one();\n        std::vector<Transfer>\
    \ power;\n        if (n_) power.push_back({skip_,skip_,one,one});\n        for\
    \ (long long len=n_; len>1; len/=2)\n            power.push_back(join(power.back(),power.back()));\n\
    \        SumTree active(int(event.size()),op_), done(cells,op_);\n        T carry\
    \ = zero;\n        for (int i=0; i<cells; ++i) {\n            for (int j=end[i];\
    \ j>=0; j=event[j].next_end) active.set(j,zero);\n            for (int j=begin[i];\
    \ j>=0; j=event[j].next_begin) {\n                const auto& e = event[j];\n\
    \                // The source range is already final, even if it abuts this cell.\n\
    \                if (e.l < 0) active.set(j,e.weight);\n                else active.set(j,op_.mul(done.sum(e.l,e.r),e.weight));\n\
    \            }\n            long long length = x[i+1]-x[i];\n            int bit\
    \ = 0;\n            while (!(length&1)) {\n                length /= 2;\n    \
    \            ++bit;\n            }\n            Transfer a = power[bit];\n   \
    \         for (length/=2; length; length/=2) {\n                ++bit;\n     \
    \           if (length&1) a = join(a,power[bit]);\n            }\n           \
    \ done.set(i,op_.add(op_.mul(carry,a.t),op_.mul(active.all(),a.d)));\n       \
    \     carry = op_.add(op_.mul(carry,a.p),op_.mul(active.all(),a.s));\n       \
    \ }\n        std::vector<T> answer;\n        answer.reserve(targets.size());\n\
    \        for (auto [l,r] : targets) answer.push_back(done.sum(index(l),index(r)));\n\
    \        return answer;\n    }\n\n    // Sum over source and target vertices;\
    \ include the length-zero path.\n    T fold(long long l, long long r, long long\
    \ s, long long t) const {\n        return evaluate({{l,r,op_.one()}},{{s,t}}).front();\n\
    \    }\n    T path(long long u, long long v) const {\n        if (u < 0 || u >=\
    \ n_ || v < 0 || v >= n_) throw std::out_of_range(\"bundle vertex\");\n      \
    \  return fold(u,u+1,v,v+1);\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/IntervalBundleDAG.hpp
  requiredBy:
  - tests/interval_bundle_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/IntervalBundleDAG.hpp
layout: document
title: "\u9023\u7D9A\u533A\u9593\u9593\u306E\u5168\u70B9\u5BFE\u8FBA\u3092\u6301\u3064\
  \ DAG \u306E\u52D5\u7684\u7D4C\u8DEF\u96C6\u7D04"
---

頂点 $$0,\ldots,n-1$$ が並ぶ DAG。隣への辺を暗黙に持ち、二つの前向き区間の全組に同じ辺を張る操作を少数だけ記録する。巨大な頂点数でも、区間境界だけを使って経路の本数・重み和・最小値などを半環でまとめる。一般の任意向きのグラフや閉路は対象外。

## API

`eez::fast::IntervalBundleDAG<Semiring>`。座標と頂点数は非負の `long long`（最大 `LLONG_MAX`）。区間はすべて半開。

- `IntervalBundleDAG(n, skip, ops)`: 隣辺 $$i\to i+1$$ の重みを `skip` に設定。隣辺を無効にする場合は加法単位元を渡します。
- `set(id,l,r,s,t,weight)`: $$[l,r)$$ から $$[s,t)$$ への全頂点対に有向辺を 1 本ずつ追加。$$l<r\le s<t$$ が必要。符号付き `int` の同一 ID は**置き換え**、別 ID は重複しても平行な辺として別々に数える。
- `erase(id)`, `size()`: 削除できたかと現存する束の個数。
- `evaluate(seeds, targets)`: 各 `Seed{l,r,value}` の区間の全頂点に `value` を初期値として加算。複数の種が同じ頂点を含めば基底値を足す。前向きに DP し、各ターゲット区間内の和を入力順に返す。空区間の種は何もしない、空ターゲットは 0、ターゲットなしは空配列。
- `fold(l,r,s,t)`: $$[l,r)$$ の各頂点に 1 を置いたときの $$[s,t)$$ の和。`path(u,v)` は一点ずつ。重なる区間や $$u=v$$ では長さ 0 の経路も含める。後ろの頂点から前の頂点への経路は存在しない。
- 区間外の端点・頂点は `std::out_of_range`、順序・束の方向の誤りや負の頂点数は `std::invalid_argument`。束・種・ターゲットの合計が `INT_MAX/16` を超えると `std::length_error`。

ポリシーは `value_type`（`bool` 不可）、`zero()`、`one()`、`add(a,b)`、`mul(a,b)`。加法は可換モノイド、乗法はモノイドで分配律と 0 の吸収性を満たす。引き算や逆元は不要。乗法の可換性は不要で、**初期値の右に、経路を辿る順に辺の重みを掛ける**。前計算では最大の $$2^j\le n$$ まで以下の四つの値を作るので、ターゲットが小さくてもその全中間値が表現できなければならない。例えば通常の整数による経路カウントが溢れる入力には、大整数や剰余環を使う。

```cpp
#include "fast/dp/IntervalBundleDAG.hpp"
#include <cassert>
struct Count {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return a+b; }
    int mul(int a,int b) const { return a*b; }
};
int main(){
    eez::fast::IntervalBundleDAG<Count> g(4,0,{});
    g.set(-1,0,2,2,4,3);
    g.set(7,0,2,2,4,4);
    assert(g.path(0,2)==7 && g.fold(0,2,2,4)==28);
    g.set(-1,0,2,2,4,5);
    assert(g.size()==2 && g.path(0,2)==9);
    assert(g.erase(7) && g.fold(0,2,2,4)==20);
}
```

## 仕組みと計算量

左から右へ、束・種・ターゲットの端点で区切った各セルを処理する。束の到着区間が開始する時点で、出発区間の DP 和は確定している。その和に束の重みを右から掛けた値を、到着区間の各頂点へ一律に加える。セルの内部でこの外部入力 $$y$$ は変化しない。セグメント木二つで、現在有効な入力の総和と、すでに確定したセルの区間和を引き算なしで管理する。

セルに入る直前の値を $$x$$、単位セルの更新を $$x\gets x\cdot\mathrm{skip}+y$$ とする。転送の四成分 $$(p,t,s,d)$$ は、セルの末尾 $$xp+ys$$ とセル全体の和 $$xt+yd$$ を表し、長さ 1 では $$(\mathrm{skip},\mathrm{skip},1,1)$$。左 $$A$$ に右 $$B$$ を続けると
$$
 (p_Ap_B,;t_A+p_At_B,;s_Ap_B+s_B,;d_A+s_At_B+d_B)
$$
になる。左の和に右の和を足し、右の入口に左の末尾を代入すれば得られる。順序を変えないので行列のような非可換な積でもよい。倍長の表を作り各セル長をビット分解する。

現存する束が $$k$$ 個なら追加・置換・削除は $$O(\log k)$$。種、ターゲット、現存束の総数を $$h$$ とすると、評価は端点の圧縮と掃引を**毎回**やり直して $$O((h+1)(\log h+\log n))$$ 時間、$$O(h+1+\log n)$$ 作業領域（半環演算を定数時間と仮定）。`path` と `fold` も単独の評価なので、多数のターゲットを同じ種から求めるなら一つの `evaluate` にまとめる。

## 実測と検証

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353、3 試行の中央値。評価ごとに束を上書きまたは削除し、複数の種・ターゲットを集約。密な束の例は $$n=800,k=60$$ の 20 回で圧縮版 0.629 ms 対、全辺を辿る DP 9.22 ms。$$n=2500,k=80$$ の 12 回は 0.532 ms 対 66.3 ms。逆に $$n=8,k=1$$ の 5,000 回は 4.48 ms 対 0.927 ms、単点ペア中心の $$n=5000,k=2500$$ の 25 回は 32.0 ms 対 3.62 ms で直接法が勝つ。

$$n=10^{15},k=3000$$ の 60 回は圧縮評価 0.294 秒、束の編集合計 0.0528 ms、検証込みのピーク約 2.4 MiB。この実験では隣辺なし、全束が前半から後半に向かうため、経路は高々一つの束を通る。区間交差長の積を使う専用式は 0.0430 秒で、全結果が一致した。この専用式は一般の連鎖する束には使えない。

完全一致する公式問題は確認できていない。独立検証では 3,700 の操作履歴を、同梱テストでは 3,750 の更新後の状態を、陽な前向き DP と比較した。剰余で数える場合・min-plus・非可換行列、空区間と巨大座標も確認した。
