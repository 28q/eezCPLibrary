---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_subarray_fold_counts.cpp
    title: benchmarks/offline_subarray_fold_counts.cpp
  - icon: ':warning:'
    path: tests/offline_subarray_fold_counts.cpp
    title: tests/offline_subarray_fold_counts.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayFoldCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayFoldCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/OfflineSubarrayFoldCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayFoldCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayFoldCounts.hpp\n\
    #pragma once\n#include \"../../daily/algorithm/SubarrayFoldRuns.hpp\"\n#include\
    \ <algorithm>\n#include <concepts>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Count subarrays in separate positional\
    \ windows by exact associative fold\n// value or an inclusive value band. Adjacent\
    \ equal suffix folds are grouped.\ntemplate<std::integral Value>\nstruct OfflineSubarrayFoldCounts\
    \ {\n    static_assert(sizeof(Value)<=sizeof(std::uint64_t));\n    using Count=std::int64_t;\n\
    \    using Wide=__int128_t;\n    struct ExactQuery { int l,r; Value value; };\n\
    \    struct BandQuery { int l,r; Value low,high; };\n    struct Options {\n  \
    \      int min_length=1,max_length=std::numeric_limits<int>::max();\n        std::uint64_t\
    \ max_run_visits=12'000'000,max_events=4'000'000;\n    };\n\nprivate:\n    struct\
    \ Guard {\n        std::uint64_t visits=0,events=0,max_visits,max_events;\n  \
    \      void scan(std::size_t x){\n            if(x>max_visits-visits)throw std::length_error(\"\
    subarray fold run-visit budget exceeded\");\n            visits+=x;\n        }\n\
    \        void add(unsigned x){\n            if(x>max_events-events)throw std::length_error(\"\
    subarray fold event budget exceeded\");\n            events+=x;\n        }\n \
    \   };\n    struct Fenwick {\n        int hi;\n        // Each signed cut sum\
    \ is bounded by the guarded event count times INT_MAX.\n        std::vector<Count>\
    \ count,sum;\n        std::vector<unsigned char> dirty;\n        std::vector<int>\
    \ touched;\n        Fenwick(int low,int high):hi(high),count(std::size_t(high-low)+2),\n\
    \             sum(count.size()),dirty(count.size()) {}\n        void add(int cut,int\
    \ delta){\n            for(std::size_t i=std::size_t(hi-cut)+1;i<count.size();i+=i&-i){\n\
    \                if(!dirty[i]){dirty[i]=1;touched.push_back(int(i));}\n      \
    \          count[i]+=delta;sum[i]+=Count(cut)*delta;\n            }\n        }\n\
    \        Wide answer(int l) const {\n            Count c=0;Wide s=0;\n       \
    \     for(int i=hi-l;i;i&=i-1){c+=count[i];s+=sum[i];}\n            return s-Wide(l)*c;\n\
    \        }\n        void clear(){\n            for(int i:touched){count[i]=sum[i]=0;dirty[i]=0;}\n\
    \            touched.clear();\n        }\n    };\n    struct Run { int end,lo,hi;\
    \ };\n    struct Event {\n        Value value;\n        int end,cut,id;\n    \
    \    signed char kind; // 0 strict query, 1 negative cut, 2 positive cut, 3 inclusive\
    \ query\n        int phase() const {return (kind+1)/2;}\n        bool point()\
    \ const {return id<0;}\n    };\n    template<class Fold,class Visit>\n    static\
    \ void sweep(std::span<const Value> a,int lo,int hi,const Options& opt,\n    \
    \                  Fold& folds,Guard& guard,Visit&& visit){\n        if(lo==hi)return;\n\
    \        folds.clear();\n        for(int j=lo;j<hi;++j){\n            folds.append(a[j]);auto\
    \ runs=folds.runs();guard.scan(runs.size());\n            int end=j+1,l0=std::max(lo,end-opt.max_length),r0=end-opt.min_length+1;\n\
    \            if(l0>=r0)continue;\n            for(const auto& z:runs){\n     \
    \           int l=std::max(int(z.first)+lo,l0),r=std::min(int(z.last)+lo,r0);\n\
    \                if(l<r)visit(z.value,Run{end,l,r});\n            }\n        }\n\
    \    }\n    template<class Fold> static void equality(std::span<const Value> a,std::span<const\
    \ BandQuery> q,\n                    std::vector<int>& ids,int lo,int hi,Fold&\
    \ folds,const Options& opt,Guard& guard,\n                    std::vector<Count>&\
    \ out){\n        guard.add(static_cast<unsigned>(ids.size()));\n        std::sort(ids.begin(),ids.end(),[&](int\
    \ x,int y){\n            return q[x].low!=q[y].low?q[x].low<q[y].low:q[x].r<q[y].r;\n\
    \        });\n        std::vector<Value> targets;\n        std::vector<int> starts;\n\
    \        for(int i=0;i<int(ids.size());++i)if(!i || q[ids[i]].low!=q[ids[i-1]].low){\n\
    \            targets.push_back(q[ids[i]].low);starts.push_back(i);\n        }\n\
    \        starts.push_back(int(ids.size()));\n        std::vector<std::vector<Run>>\
    \ runs(targets.size());\n        sweep(a,lo,hi,opt,folds,guard,[&](Value v,Run\
    \ r){\n            auto it=std::lower_bound(targets.begin(),targets.end(),v);\n\
    \            if(it!=targets.end() && *it==v){\n                guard.add(2);runs[it-targets.begin()].push_back(r);\n\
    \            }\n        });\n        Fenwick bit(lo,hi);\n        for(int g=0;g<int(targets.size());++g){\n\
    \            std::size_t j=0;const auto& points=runs[g];\n            if(points.empty())continue;\n\
    \            for(int x=starts[g];x<starts[g+1];++x){\n                int i=ids[x];\n\
    \                while(j<points.size() && points[j].end<=q[i].r){\n          \
    \          bit.add(points[j].lo,-1);bit.add(points[j].hi,1);++j;\n           \
    \     }\n                out[i]=Count(bit.answer(q[i].l));\n            }\n  \
    \          bit.clear();\n        }\n    }\n    template<class Fold> static void\
    \ ordered(std::span<const Value> a,std::span<const BandQuery> q,\n           \
    \         const std::vector<int>& ids,int lo,int hi,Fold& folds,const Options&\
    \ opt,Guard& guard,\n                    std::vector<Count>& out){\n        std::vector<Event>\
    \ ev;\n        for(int i:ids){\n            if(q[i].low!=std::numeric_limits<Value>::lowest()){\n\
    \                guard.add(1);ev.push_back({q[i].low,q[i].r,q[i].l,i,0});\n  \
    \          }\n            guard.add(1);ev.push_back({q[i].high,q[i].r,q[i].l,i,3});\n\
    \        }\n        const std::size_t marked=ev.size();\n        sweep(a,lo,hi,opt,folds,guard,[&](Value\
    \ x,Run r){\n            guard.add(2);\n            ev.push_back({x,r.end,r.lo,-1,1});ev.push_back({x,r.end,r.hi,-1,2});\n\
    \        });\n        if(ev.size()==marked)return;\n        std::sort(ev.begin(),ev.end(),[](const\
    \ Event& x,const Event& y){\n            return x.value!=y.value?x.value<y.value:x.phase()<y.phase();\n\
    \        });\n        std::vector<Event> scratch(ev.size());\n        std::vector<Wide>\
    \ partial(q.size());\n        Fenwick bit(lo,hi);\n        auto cdq=[&](auto&&\
    \ self,int l,int r)->void{\n            if(r-l<2)return;\n            int m=l+(r-l)/2;\n\
    \            self(self,l,m);self(self,m,r);\n            int i=l;\n          \
    \  for(int j=m;j<r;++j){\n                const Event& x=ev[j];\n            \
    \    if(x.point())continue;\n                while(i<m && ev[i].end<=x.end){\n\
    \                    const Event& y=ev[i++];\n                    if(y.point())bit.add(y.cut,y.kind==1?-1:1);\n\
    \                }\n                const Wide w=bit.answer(x.cut);\n        \
    \        partial[x.id]+=x.kind==0?-w:w;\n            }\n            bit.clear();\n\
    \            std::merge(ev.begin()+l,ev.begin()+m,ev.begin()+m,ev.begin()+r,scratch.begin()+l,\n\
    \                       [](const Event& x,const Event& y){return x.end<y.end;});\n\
    \            std::copy(scratch.begin()+l,scratch.begin()+r,ev.begin()+l);\n  \
    \      };\n        cdq(cdq,0,int(ev.size()));\n        for(int i:ids)out[i]=Count(partial[i]);\n\
    \    }\n\npublic:\n    template<class Op> static std::vector<Count> bands(std::span<const\
    \ Value> a,\n                 std::span<const BandQuery> queries,Op op,Options\
    \ opt={}) {\n        constexpr auto max=std::uint64_t(std::numeric_limits<int>::max());\n\
    \        if(a.size()>=max || queries.size()>=max)\n            throw std::length_error(\"\
    too many subarray fold positions or queries\");\n        if(opt.min_length<1 ||\
    \ opt.max_length<opt.min_length)\n            throw std::invalid_argument(\"invalid\
    \ subarray fold length bounds\");\n        const int n=int(a.size());\n      \
    \  std::vector<Count> out(queries.size());\n        std::vector<int> active,direct;\n\
    \        int lo=n,hi=0;Wide widths=0;\n        bool only_exact=true;\n       \
    \ for(int i=0;i<int(queries.size());++i){\n            const auto q=queries[i];\n\
    \            if(q.l<0 || q.r<q.l || q.r>n)throw std::out_of_range(\"subarray fold\
    \ position window\");\n            if(q.r-q.l<opt.min_length || q.high<q.low)continue;\n\
    \            if(q.r-q.l<=24){direct.push_back(i);continue;}\n            active.push_back(i);lo=std::min(lo,q.l);hi=std::max(hi,q.r);\n\
    \            widths+=q.r-q.l;only_exact&=q.low==q.high;\n        }\n        if(!active.empty()\
    \ && widths<=Wide(hi-lo)*2){\n            direct.insert(direct.end(),active.begin(),active.end());\n\
    \            active.clear();\n        }\n        Guard guard{0,0,opt.max_run_visits,std::min(opt.max_events,max-1)};\n\
    \        eez::daily::SubarrayFoldRuns<Value,std::reference_wrapper<Op>> folds(std::ref(op));\n\
    \        for(int id:direct){\n            const auto q=queries[id];\n        \
    \    sweep(a,q.l,q.r,opt,folds,guard,[&](Value v,Run r){\n                if(q.low<=v\
    \ && v<=q.high)out[id]+=r.hi-r.lo;\n            });\n        }\n        if(!active.empty()){\n\
    \            if(only_exact)equality(a,queries,active,lo,hi,folds,opt,guard,out);\n\
    \            else ordered(a,queries,active,lo,hi,folds,opt,guard,out);\n     \
    \   }\n        return out;\n    }\n    template<class Op> static std::vector<Count>\
    \ exact(std::span<const Value> a,\n                 std::span<const ExactQuery>\
    \ queries,Op op,Options opt={}) {\n        if(queries.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many subarray fold queries\");\n  \
    \      std::vector<BandQuery> q;q.reserve(queries.size());\n        for(auto e:queries)q.push_back({e.l,e.r,e.value,e.value});\n\
    \        return bands(a,q,std::move(op),opt);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn:
  - daily/algorithm/SubarrayFoldRuns.hpp
  isVerificationFile: false
  path: fast/data-structure/OfflineSubarrayFoldCounts.hpp
  requiredBy:
  - tests/offline_subarray_fold_counts.cpp
  - benchmarks/offline_subarray_fold_counts.cpp
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineSubarrayFoldCounts.hpp
layout: document
title: "\u4F4D\u7F6E\u533A\u9593\u3054\u3068\u306E\u90E8\u5206\u914D\u5217 fold \u306E\
  \u4EF6\u6570\uFF08\u5024\u6307\u5B9A\u30FB\u5024\u57DF\u6307\u5B9A\uFF09"
---

## 問題

整数列 $A$ と結合的な二項演算 $\circ$ が与えられる。クエリの位置区間 $[L,R)$ に含まれる空でない部分配列について、左から順に畳み込んだ値が指定値に一致する、または指定した値域に入る件数を求める。全クエリに共通する部分配列の長さの範囲も指定できる。

例えば $A=(6,10,15)$ を GCD で畳み込むと、位置区間全体で値が2以下になる部分配列は $(6,10)$ と $(6,10,15)$ の2件。クエリごとに位置区間・値の条件を変えられる。入力列を変更する機能はない。

## API

`S = eez::fast::OfflineSubarrayFoldCounts<T>` とする。`T` は64ビット以下の整数型。入力は `std::span<const T>`、結果はクエリ順の `vector<int64_t>`。

| 呼び出し・設定 | 意味 |
| --- | --- |
| `S::exact(a, queries, op)` | `ExactQuery{l,r,value}`。位置 $[l,r)$ 内で、畳み込み値が `value` と等しい個数。 |
| `S::bands(a, queries, op)` | `BandQuery{l,r,low,high}`。位置 $[l,r)$ 内で、畳み込み値が閉区間 $[low,high]$ に入る個数。 |
| `Options{min_length,max_length,max_run_visits,max_events}` | 共通の長さ範囲（両端を含む）と2つの作業量上限。最後の引数で渡す。既定の長さは1以上。 |

`op(x,y)` は左から適用される。交換法則や単位元は不要。空の位置区間・逆順の値域は0件。不正な位置 $$l<0,r<l,r>N$$ は `std::out_of_range`、不正な長さ範囲は `std::invalid_argument`。

既定では調べた接尾辞グループの合計が1,200万、保存するイベントが400万を超えると `std::length_error`。両方とも個数であり、バイト数ではない。イベントの添字には別途 `INT_MAX` 未満の制限がある。列長とクエリ数も `INT_MAX` 未満。C++20 と128ビット整数に対応した GCC/Clang 向け。

固定の1値を問い合わせながら点更新する GCD は [DynamicGcdSubarrays](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html) の用途。位置区間を指定せず、列全体で長さ・値域を変えて調べるなら [OfflineSubarrayAggregateBands](https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html) を使う。

## 計算量と仕組み

$F$ を調べる位置範囲全体で生成した接尾辞グループ数、$Q$ をクエリ数とする。演算を1回 $O(1)$ として、位置区間の直接走査に回さない主要経路は次のとおり。

| 条件 | 時間 | 追加領域 |
| --- | --- | --- |
| 指定値との一致 | $O((F+Q)\log(F+Q+2))$ | $O(N+F+Q)$ |
| 値域 | $O((F+Q)\log^2(F+Q+2))$ | $O(N+F+Q)$ |

短い位置区間や、全体の走査長が小さい場合は、それぞれの範囲で接尾辞グループを作る直接法に回す。この経路の時間は、その方法で生成したグループ数とクエリ数に線形。GCD やビット AND/OR では同じ値の接尾辞がまとまりやすいが、一般の演算では $F$ が二次になる場合がある。

右端 $e$ と畳み込み値が同じ接尾辞の開始位置を整数区間 $[u,v)$ にまとめる。$e\le R$ かつ値域に入るとき、このグループが開始位置 $L$ 以上に寄与する個数は

$$
\max(v-L,0)-\max(u-L,0).
$$

完全一致の場合は値ごとに右端を掃引し、開始位置の境界を Fenwick 木で集計する。値域では「上端以下」の集計から「下端未満」を引く。値順の分割統治と右端の掃引を組み合わせて両方を求める。

## 使用例

~~~cpp
#include "fast/data-structure/OfflineSubarrayFoldCounts.hpp"
#include <cassert>
#include <numeric>
int main() {
    using S=eez::fast::OfflineSubarrayFoldCounts<std::uint64_t>;
    std::vector<std::uint64_t> a{6,10,15};
    auto gcd=[](auto x,auto y){return std::gcd(x,y);};
    std::vector<S::BandQuery> q{ {0,3,0,2}, {1,3,0,2} };
    assert(S::bands(a,q,gcd)==std::vector<std::int64_t>({2,0}));
    std::vector<S::ExactQuery> one{ {0,3,2} };
    assert(S::exact(a,one,gcd)==std::vector<std::int64_t>({1}));
}
~~~

[GCD query（ICPC Vietnam National 2022）](https://vnoi-admin.github.io/statements/icpc/2022/national/g.pdf) の $1$ 始まりの入力 $(l,r,d)$ は `BandQuery{l-1,r,0,d}` に対応する。テストには同問題のサンプルを含める。

## 実測

`benchmarks/offline_subarray_fold_counts.cpp` で全件を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、処理の前準備込み、固定シード、交互5回の中央値。完全一致の比較側は、値ごとに既存の固定値 GCD データ構造を作る方法と各クエリを直接走査する方法のうち速い方。値域は直接走査と比較した。

| 入力 | 比較実装 | 本実装 |
| --- | ---: | ---: |
| 16,000要素・広い完全一致クエリ3,200件 | 102 ms | 5.09 ms |
| 16,000要素・位置幅12以下の完全一致クエリ3,200件 | 1.33 ms | 1.62 ms |
| 14,000要素・広い値域クエリ2,400件 | 1,600 ms | 26.0 ms |
| 14,000要素・位置幅420以下の値域クエリ2,400件 | 58.5 ms | 13.6 ms |

短いクエリでは直接走査との差は小さく、本実装が遅くなる場合もある。`--stress` で正の乱数列・上限付き GCD の合成入力（$N=Q=200,000$）を確認したところ、約1.25秒・最大RSS約72 MiB。公式ジャッジへの提出や、全入力についての通過時間の確認ではない。
