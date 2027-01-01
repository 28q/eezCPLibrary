---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/disjoint_subarray_cardinality_profile.cpp
    title: benchmarks/disjoint_subarray_cardinality_profile.cpp
  - icon: ':warning:'
    path: tests/disjoint_subarray_cardinality_profile.cpp
    title: tests/disjoint_subarray_cardinality_profile.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/DisjointSubarrayCardinalityProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/DisjointSubarrayCardinalityProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/dp/DisjointSubarrayCardinalityProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/dp/DisjointSubarrayCardinalityProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/dp/DisjointSubarrayCardinalityProfile.hpp\n\
    #pragma once\n#include <algorithm>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Maximum sum of k\
    \ nonempty disjoint subarrays, for every k. Adjacent\n// subarrays are allowed;\
    \ there are no extra length or spacing constraints.\nclass DisjointSubarrayCardinalityProfile\
    \ {\npublic:\n    using I64=std::int64_t;\n    using Wide=__int128_t;\n    struct\
    \ Segment { int l,r; };\n    struct FeeResult { Wide score; int segments; };\n\
    \nprivate:\n    struct Node {\n        Wide value;\n        Segment span;\n  \
    \      int before=-1,after=-1,prev_positive=-1,next_positive=-1;\n        bool\
    \ live=true;\n    };\n    struct Change { int version,next; };\n    struct Event\
    \ { int node; Change change; };\n    int n_=0,peak_=0,nonnegative_=0;\n    bool\
    \ keep_=true;\n    std::vector<Wide> scores_;\n    std::vector<int> head_,offset_,negative_rank_;\n\
    \    std::vector<Change> history_;\n    std::vector<Segment> node_span_,positive_runs_,zero_runs_;\n\
    \n    void validate_exact(int k) const {\n        if(k<0 || k>n_)throw std::out_of_range(\"\
    disjoint subarray count out of range\");\n    }\n    int bounded(int cap) const\
    \ {\n        if(cap<0)throw std::invalid_argument(\"negative interval cap\");\n\
    \        return std::min(cap,n_);\n    }\n\npublic:\n    explicit DisjointSubarrayCardinalityProfile(std::span<const\
    \ I64> a,bool keep_plans=true)\n        : keep_(keep_plans) {\n        if(a.size()>=std::size_t(std::numeric_limits<int>::max()/2))\n\
    \            throw std::length_error(\"disjoint subarray profile input too large\"\
    );\n        n_=int(a.size());scores_.resize(std::size_t(n_)+1);\n        std::vector<Node>\
    \ t;\n        std::vector<int> negative;\n        Wide best=0;\n        // Sign\
    \ runs ignore zeros; internal zeros are included in the represented span.\n  \
    \      for(int i=0;i<n_;++i){\n            I64 x=a[i];\n            if(x==0)continue;\n\
    \            if(x>0)best+=x;else negative.push_back(i);\n            if(t.empty()\
    \ && x<0)continue;\n            if(!t.empty() && (t.back().value>0)==(x>0)){\n\
    \                t.back().value+=x;t.back().span.r=i+1;\n            }else t.push_back({Wide(x),{i,i+1}});\n\
    \        }\n        if(!t.empty() && t.back().value<0)t.pop_back();\n        peak_=int((t.size()+1)/2);\n\
    \        nonnegative_=n_-int(negative.size());\n        for(int k=peak_;k<=nonnegative_;++k)scores_[k]=best;\n\
    \        std::sort(negative.begin(),negative.end(),[&](int i,int j){\n       \
    \     return a[i]!=a[j]?a[i]>a[j]:i<j;\n        });\n        for(int j=0;j<int(negative.size());++j)\n\
    \            scores_[nonnegative_+j+1]=scores_[nonnegative_+j]+a[negative[j]];\n\
    \        if(keep_){\n            negative_rank_=std::move(negative);\n       \
    \     for(int i=0;i<n_;){\n                if(a[i]<0){++i;continue;}\n       \
    \         int l=i;bool positive=false;\n                while(i<n_ && a[i]>=0){positive|=a[i]>0;++i;}\n\
    \                (positive?positive_runs_:zero_runs_).push_back({l,i});\n    \
    \        }\n            head_.resize(std::size_t(peak_)+1,-1);\n        }\n  \
    \      if(peak_<=1){\n            if(keep_ && peak_==1){\n                head_[1]=0;node_span_.push_back(t[0].span);\n\
    \                history_.push_back({0,-1});offset_={0,1};\n            }\n  \
    \          return;\n        }\n\n        using Item=std::pair<Wide,int>;\n   \
    \     auto magnitude=[](Wide x){return x<0?-x:x;};\n        int initial=int(t.size()),root=0,version=0,remain=peak_;\n\
    \        t.reserve(std::size_t(initial)+peak_-1);\n        std::vector<Item> base;base.reserve(initial);\n\
    \        std::vector<Event> events;\n        if(keep_)events.reserve(std::size_t(peak_)*3);\n\
    \        for(int i=0;i<initial;++i){\n            t[i].before=i-1;t[i].after=i+1<initial?i+1:-1;\n\
    \            base.emplace_back(magnitude(t[i].value),i);\n            if(keep_\
    \ && (i%2==0)){\n                t[i].prev_positive=i-2;t[i].next_positive=i+2<initial?i+2:-1;\n\
    \                events.push_back({i,{0,t[i].next_positive}});\n            }\n\
    \        }\n        if(keep_)head_[peak_]=root;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ heap(std::greater<Item>{},std::move(base));\n        auto link=[&](int from,int\
    \ to){\n            if(from<0)root=to;\n            else {t[from].next_positive=to;events.push_back({from,{version,to}});}\n\
    \            if(to>=0)t[to].prev_positive=from;\n        };\n        while(remain){\n\
    \            auto [cost,p]=heap.top();heap.pop();\n            if(!t[p].live)continue;\n\
    \            const int l=t[p].before,r=t[p].after;\n            const int outer_l=l<0?-1:t[l].before,outer_r=r<0?-1:t[r].after;\n\
    \            ++version;t[p].live=false;\n            if(l>=0)t[l].live=false;\n\
    \            if(r>=0)t[r].live=false;\n            if(l>=0 && r>=0){\n       \
    \         const Wide v=t[l].value+t[p].value+t[r].value;\n                const\
    \ int q=int(t.size());t.push_back({v,{t[l].span.l,t[r].span.r},outer_l,outer_r});\n\
    \                if(outer_l>=0)t[outer_l].after=q;\n                if(outer_r>=0)t[outer_r].before=q;\n\
    \                heap.emplace(magnitude(v),q);\n                if(keep_ && t[p].value<0){\n\
    \                    const int prev=t[l].prev_positive,next=t[r].next_positive;\n\
    \                    link(prev,q);link(q,next);\n                }\n         \
    \   }else{\n                if(outer_l>=0)t[outer_l].after=-1;\n             \
    \   if(outer_r>=0)t[outer_r].before=-1;\n            }\n            if(keep_ &&\
    \ t[p].value>0)link(t[p].prev_positive,t[p].next_positive);\n            best-=cost;scores_[--remain]=best;\n\
    \            if(keep_)head_[remain]=root;\n        }\n        if(keep_){\n   \
    \         // Flat per-node histories, sorted by version in insertion order.\n\
    \            node_span_.reserve(t.size());\n            for(const auto& b:t)node_span_.push_back(b.span);\n\
    \            offset_.resize(t.size()+1);\n            for(const auto& e:events)++offset_[e.node+1];\n\
    \            for(std::size_t i=1;i<offset_.size();++i)offset_[i]+=offset_[i-1];\n\
    \            auto tail=offset_;\n            history_.resize(events.size());\n\
    \            for(const auto& e:events)history_[tail[e.node]++]=e.change;\n   \
    \     }\n    }\n\n    int size() const {return n_;}\n    int peak_cardinality()\
    \ const {return peak_;}\n    std::span<const Wide> exact_scores() const & {return\
    \ scores_;}\n    std::span<const Wide> exact_scores() const && =delete;\n    Wide\
    \ exact_score(int k) const {validate_exact(k);return scores_[k];}\n    Wide at_most(int\
    \ cap) const {return scores_[std::min(bounded(cap),peak_)];}\n    FeeResult with_fee(I64\
    \ fee,int cap=std::numeric_limits<int>::max()) const {\n        int l=0,r=bounded(cap);\n\
    \        while(l<r){\n            int m=l+(r-l+1)/2;\n            if(scores_[m]-scores_[m-1]>fee)l=m;\n\
    \            else r=m-1;\n        }\n        return {scores_[l]-Wide(fee)*l,l};\n\
    \    }\n    std::vector<Segment> plan_exact(int k) const {\n        validate_exact(k);\n\
    \        if(!k)return {};\n        if(!keep_)throw std::logic_error(\"disjoint\
    \ subarray plans were not retained\");\n        std::vector<Segment> out;out.reserve(k);\n\
    \        if(k<=peak_){\n            int version=peak_-k;\n            for(int\
    \ p=head_[k];p>=0;){\n                out.push_back(node_span_[p]);\n        \
    \        auto first=history_.begin()+offset_[p],last=history_.begin()+offset_[p+1];\n\
    \                p=(std::upper_bound(first,last,version,\n                   \
    \  [](int v,const Change& c){return v<c.version;})-1)->next;\n            }\n\
    \        }else if(k<=nonnegative_){\n            // Cover all positive positions,\
    \ include zero-only runs as needed,\n            // then split nonnegative runs\
    \ into adjacent subarrays.\n            int z=std::min(k-peak_,int(zero_runs_.size()));\n\
    \            int split=k-peak_-z,i=0,j=0;\n            while(i<peak_ || j<z){\n\
    \                Segment p;\n                if(j>=z || (i<peak_ && positive_runs_[i].l<zero_runs_[j].l))p=positive_runs_[i++];\n\
    \                else p=zero_runs_[j++];\n                while(split && p.r-p.l>1){out.push_back({p.l,p.l+1});++p.l;--split;}\n\
    \                out.push_back(p);\n            }\n        }else{\n          \
    \  for(auto p:positive_runs_)for(int i=p.l;i<p.r;++i)out.push_back({i,i+1});\n\
    \            for(auto p:zero_runs_)for(int i=p.l;i<p.r;++i)out.push_back({i,i+1});\n\
    \            for(int j=0;j<k-nonnegative_;++j){int i=negative_rank_[j];out.push_back({i,i+1});}\n\
    \            std::sort(out.begin(),out.end(),[](auto a,auto b){return a.l<b.l;});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/DisjointSubarrayCardinalityProfile.hpp
  requiredBy:
  - tests/disjoint_subarray_cardinality_profile.cpp
  - benchmarks/disjoint_subarray_cardinality_profile.cpp
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/DisjointSubarrayCardinalityProfile.hpp
layout: document
title: "\u4E92\u3044\u306B\u7D20\u306A\u90E8\u5206\u914D\u5217\u3092\u3061\u3087\u3046\
  \u3069 k \u500B\u9078\u3076\u6700\u5927\u548C\uFF08\u5168 k\uFF09"
---

## 問題

長さ $N$ の符号付き整数列 $A$ が与えられる。各 $k=0,\dots,N$ について、空でない部分配列をちょうど $k$ 個、互いに重ならないように選んだときの総和 $F(k)$ の最大値を求める。

隣接する2区間は別々に数える。負の要素も区間に含められるため、個数を増やすと答えが下がる場合がある。例えば $A=(4,-2,4)$ の答えは $(0,6,8,6)$。

これは**同じ列の多くの個数を調べる場合**の前処理。長さや区間間の隙間に条件がある場合は [KDisjointSubarrayPlan](https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html) を使う。

## API

`S = eez::fast::DisjointSubarrayCardinalityProfile` とする。

| 呼び出し | 意味 |
| --- | --- |
| `S index(a, keep_plans=true)` | 符号付き64ビット整数列 `a` を前処理する。値だけの場合は `false`。 |
| `exact_scores()` | $F(0),\dots,F(N)$ の読み取り専用 `span`。寿命は `index` に従う。 |
| `exact_score(k)` | ただちに $F(k)$ を返す。 |
| `at_most(cap)` | 選ぶ区間が `cap` 個以下のときの最大和。 |
| `with_fee(fee,cap=INT_MAX)` | $k\le cap$ で $F(k)-fee\cdot k$ を最大化し、`{score,segments}` を返す。同点なら区間数が少ないほう。負の `fee` も可。 |
| `plan_exact(k)` | 最大和を達成する `k` 個の 0 始まり半開区間 `{l,r}` を左から順に返す。 |

入力は `std::span<const std::int64_t>`。得点は符号付き128ビット整数。$0\le k\le N$ を外れた正確個数は `std::out_of_range`。負の上限は `std::invalid_argument`、大きすぎる上限は $N$ に丸める。復元を無効にして $k>0$ の区間を求めると `std::logic_error`。$$N<\lfloor\texttt{INT\_MAX}/2\rfloor$$ が必要。C++20、GCC/Clang の128ビット整数を使う。

## 計算量

前処理 $O(N\log N)$ 時間・$O(N)$ 領域。`exact_score` と `at_most` は $O(1)$、`with_fee` は $O(\log N)$。復元は $O(k\log N)$ 時間・返す区間も含めて $O(k)$ の追加領域。

## 仕組み

1. 正の連続部分と負の隙間を交互に並べる。正の部分をすべて選ぶと、区間数を制限しないときの最大和になる。
2. 絶対値が最小のブロックをヒープで取り出す。内部なら両隣と合体し、端なら取れる正の部分を取り除く。正の部分が1個減り、最適値は取り出した絶対値だけ下がる。選ぶ区間を1個減らすための変更は、隣を加えるか、別の隙間で切る交換によってこの縮約に合わせられる。
3. 正の部分より多くの区間が必要なら、隣接区間に分けたり零だけの区間を足したりする。それでも足りない場合は、値が大きい負の要素から1個ずつ単独で追加する。
4. 区間数を増やしたときの得点の差分は非増加。区間当たりの料金を超える差分の個数を二分探索できる。復元用には縮約で変わったリンクだけを保存し、どの区間数でも前処理を再利用する。

## 使用例

~~~cpp
#include "fast/dp/DisjointSubarrayCardinalityProfile.hpp"
#include <cassert>
int main() {
    using S=eez::fast::DisjointSubarrayCardinalityProfile;
    S index(std::vector<std::int64_t>{4,-2,4});
    assert(index.exact_score(3)==6);
    auto p=index.plan_exact(2);
    assert(p.size()==2 && p[0].l==0 && p[1].l==2);
    assert(index.with_fee(2).segments==1); // k=1,2 はともに手数料込みで4
    assert(index.with_fee(-3).segments==3);
}
~~~

## 実測

`benchmarks/disjoint_subarray_cardinality_profile.cpp` で、必要な個数までの答えを順に求めるローリングDPと全ての得点を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、前処理込み、固定シード、交互5回の中央値。復元なしで比較。

| 列・調べる個数 | ローリングDP | 本実装 |
| --- | ---: | ---: |
| 12,000要素・0〜12,000個 | 153 ms | 2.54 ms |
| 25,000要素・0〜2,000個 | 101 ms | 6.05 ms |
| 65,000要素・0〜3個 | 0.71 ms | 14.7 ms |

本実装はどの場合も全個数を前処理する。調べる個数が少ない場合、対象だけを計算するDPのほうが速い。
