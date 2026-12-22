---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/two_resource_order.cpp
    title: benchmarks/two_resource_order.cpp
  - icon: ':warning:'
    path: tests/two_resource_order.cpp
    title: tests/two_resource_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/TwoResourceOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/TwoResourceOrder.hpp
  bundledCode: "#line 2 \"fast/optimization/TwoResourceOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/TwoResourceOrder.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"fast/optimization/TwoResourceOrder.hpp\"\n\
    #include <algorithm>\n#line 6 \"fast/optimization/TwoResourceOrder.hpp\"\n#include\
    \ <cstdint>\n#include <iterator>\n#line 9 \"fast/optimization/TwoResourceOrder.hpp\"\
    \n#include <set>\n#include <span>\n#line 12 \"fast/optimization/TwoResourceOrder.hpp\"\
    \n#include <tuple>\n#line 15 \"fast/optimization/TwoResourceOrder.hpp\"\n\nnamespace\
    \ eez::fast {\n\nclass TwoResourceOrder {\npublic:\n    using I=std::int64_t;\n\
    \    using Count=std::uint64_t;\n    using Wide=__int128_t;\n    using WideCount=__uint128_t;\n\
    \    struct Job { I x_begin,x_end,y_begin,y_end,weight; };\n    struct Rules {\n\
    \        bool x_touch=false,y_touch=false;\n        Count x_gap=0,y_gap=0;\n \
    \   };\n    struct Analysis {\n        Wide weight=0;\n        std::vector<int>\
    \ chain;\n        int longest=0;\n        std::vector<int> level;\n    };\n  \
    \  struct Link { int from,to; Count amount; };\n    struct Cover {\n        WideCount\
    \ number=0;\n        std::vector<Count> starts,ends;\n        std::vector<Link>\
    \ links;\n    };\n\nprivate:\n    struct Event { Wide x,y;int id;bool finish;\
    \ };\n    struct Best { Wide weight=0;int prev=-1,depth=0; };\n    static std::vector<Event>\
    \ events(std::span<const Job> jobs,Rules rules) {\n        if(jobs.size()>=std::size_t(std::numeric_limits<int>::max())/2)\n\
    \            throw std::length_error(\"too many two resource jobs\");\n      \
    \  std::vector<Event> out;\n        out.reserve(2*jobs.size());\n        for(int\
    \ i=0;i<static_cast<int>(jobs.size());++i){\n            const auto j=jobs[i];\n\
    \            if(j.x_begin>j.x_end||j.y_begin>j.y_end)\n                throw std::invalid_argument(\"\
    reversed two resource interval\");\n            const Wide x=Wide(j.x_end)+rules.x_gap,y=Wide(j.y_end)+rules.y_gap;\n\
    \            if(rules.x_touch&&rules.y_touch&&x==j.x_begin&&y==j.y_begin)\n  \
    \              throw std::invalid_argument(\"two resource job can precede itself\"\
    );\n            out.push_back({j.x_begin,j.y_begin,i,false});\n            out.push_back({x,y,i,true});\n\
    \        }\n        std::sort(out.begin(),out.end(),[&](Event a,Event b){\n  \
    \          if(a.x!=b.x)return a.x<b.x;\n            if(rules.x_touch&&a.y!=b.y)return\
    \ a.y<b.y;\n            if(a.finish!=b.finish)return rules.x_touch&&rules.y_touch?a.finish:!a.finish;\n\
    \            return a.id<b.id;\n        });\n        return out;\n    }\n\npublic:\n\
    \    // level is the 0-based longest-chain rank of each job, and partitions jobs\
    \ into antichains.\n    static Analysis analyze(std::span<const Job> jobs,Rules\
    \ rules) {\n        const auto schedule=events(jobs,rules);\n        std::vector<Wide>\
    \ ends;\n        ends.reserve(jobs.size());\n        for(Event e:schedule)if(e.finish)ends.push_back(e.y);\n\
    \        std::sort(ends.begin(),ends.end());\n        ends.erase(std::unique(ends.begin(),ends.end()),ends.end());\n\
    \        const auto merge=[](Best a,Best b){\n            const int d=std::max(a.depth,b.depth);\n\
    \            if(b.weight>a.weight||(b.weight==a.weight&&b.prev<a.prev))a=b;\n\
    \            a.depth=d;\n            return a;\n        };\n        eez::daily::SegmentTree<Best,decltype(merge)>\
    \ tree(ends.size(),Best{},merge);\n        Analysis out;\n        out.level.resize(jobs.size());\n\
    \        std::vector<int> pred(jobs.size(),-1);\n        std::vector<Wide> dp(jobs.size());\n\
    \        for(Event e:schedule){\n            const auto m=std::lower_bound(ends.begin(),ends.end(),e.y);\n\
    \            const auto i=std::size_t(m-ends.begin());\n            if(e.finish){\n\
    \                const Best here{dp[e.id],e.id,out.level[e.id]+1};\n         \
    \       tree.set(i,merge(tree.get(i),here));\n            }else{\n           \
    \     const auto r=i+(rules.y_touch&&m!=ends.end()&&*m==e.y);\n              \
    \  const auto best=tree.fold(0,r);\n                dp[e.id]=best.weight+jobs[e.id].weight;\n\
    \                pred[e.id]=best.prev;\n                out.level[e.id]=best.depth;\n\
    \            }\n        }\n        const auto best=tree.all_fold();\n        out.weight=best.weight;\n\
    \        out.longest=best.depth;\n        for(int i=best.prev;i>=0;i=pred[i])out.chain.push_back(i);\n\
    \        std::reverse(out.chain.begin(),out.chain.end());\n        return out;\n\
    \    }\n    static Analysis analyze(std::span<const Job> jobs) {return analyze(jobs,Rules{});}\n\
    \n    // Multiplicities are not expanded. omit copies to cover one copy of each\
    \ job.\n    static Cover minimum_chain_cover(std::span<const Job> jobs,std::span<const\
    \ Count> copies,Rules rules) {\n        if(!copies.empty()&&copies.size()!=jobs.size())\n\
    \            throw std::invalid_argument(\"two resource copy count size\");\n\
    \        const auto schedule=events(jobs,rules);\n        Cover out;\n       \
    \ out.starts.resize(jobs.size(),1);\n        if(!copies.empty())std::copy(copies.begin(),copies.end(),out.starts.begin());\n\
    \        out.ends=out.starts;\n        for(auto c:out.starts)out.number+=c;\n\
    \        std::set<std::pair<Wide,int>> open;\n        for(Event e:schedule){\n\
    \            if(e.finish){\n                if(out.ends[e.id])open.emplace(e.y,e.id);\n\
    \                continue;\n            }\n            auto& need=out.starts[e.id];\n\
    \            while(need){\n                auto i=rules.y_touch?open.upper_bound({e.y,std::numeric_limits<int>::max()}):\n\
    \                                     open.lower_bound({e.y,-1});\n          \
    \      if(i==open.begin())break;\n                --i;\n                const\
    \ int from=i->second;\n                auto& supply=out.ends[from];\n        \
    \        const Count take=std::min(supply,need);\n                out.links.push_back({from,e.id,take});\n\
    \                supply-=take;need-=take;out.number-=take;\n                if(!supply)open.erase(i);\n\
    \            }\n        }\n        return out;\n    }\n    static Cover minimum_chain_cover(std::span<const\
    \ Job> jobs,std::span<const Count> copies={}) {\n        return minimum_chain_cover(jobs,copies,Rules{});\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/TwoResourceOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/TwoResourceOrder.hpp.html\n\
    #include \"../../daily/data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nclass TwoResourceOrder\
    \ {\npublic:\n    using I=std::int64_t;\n    using Count=std::uint64_t;\n    using\
    \ Wide=__int128_t;\n    using WideCount=__uint128_t;\n    struct Job { I x_begin,x_end,y_begin,y_end,weight;\
    \ };\n    struct Rules {\n        bool x_touch=false,y_touch=false;\n        Count\
    \ x_gap=0,y_gap=0;\n    };\n    struct Analysis {\n        Wide weight=0;\n  \
    \      std::vector<int> chain;\n        int longest=0;\n        std::vector<int>\
    \ level;\n    };\n    struct Link { int from,to; Count amount; };\n    struct\
    \ Cover {\n        WideCount number=0;\n        std::vector<Count> starts,ends;\n\
    \        std::vector<Link> links;\n    };\n\nprivate:\n    struct Event { Wide\
    \ x,y;int id;bool finish; };\n    struct Best { Wide weight=0;int prev=-1,depth=0;\
    \ };\n    static std::vector<Event> events(std::span<const Job> jobs,Rules rules)\
    \ {\n        if(jobs.size()>=std::size_t(std::numeric_limits<int>::max())/2)\n\
    \            throw std::length_error(\"too many two resource jobs\");\n      \
    \  std::vector<Event> out;\n        out.reserve(2*jobs.size());\n        for(int\
    \ i=0;i<static_cast<int>(jobs.size());++i){\n            const auto j=jobs[i];\n\
    \            if(j.x_begin>j.x_end||j.y_begin>j.y_end)\n                throw std::invalid_argument(\"\
    reversed two resource interval\");\n            const Wide x=Wide(j.x_end)+rules.x_gap,y=Wide(j.y_end)+rules.y_gap;\n\
    \            if(rules.x_touch&&rules.y_touch&&x==j.x_begin&&y==j.y_begin)\n  \
    \              throw std::invalid_argument(\"two resource job can precede itself\"\
    );\n            out.push_back({j.x_begin,j.y_begin,i,false});\n            out.push_back({x,y,i,true});\n\
    \        }\n        std::sort(out.begin(),out.end(),[&](Event a,Event b){\n  \
    \          if(a.x!=b.x)return a.x<b.x;\n            if(rules.x_touch&&a.y!=b.y)return\
    \ a.y<b.y;\n            if(a.finish!=b.finish)return rules.x_touch&&rules.y_touch?a.finish:!a.finish;\n\
    \            return a.id<b.id;\n        });\n        return out;\n    }\n\npublic:\n\
    \    // level is the 0-based longest-chain rank of each job, and partitions jobs\
    \ into antichains.\n    static Analysis analyze(std::span<const Job> jobs,Rules\
    \ rules) {\n        const auto schedule=events(jobs,rules);\n        std::vector<Wide>\
    \ ends;\n        ends.reserve(jobs.size());\n        for(Event e:schedule)if(e.finish)ends.push_back(e.y);\n\
    \        std::sort(ends.begin(),ends.end());\n        ends.erase(std::unique(ends.begin(),ends.end()),ends.end());\n\
    \        const auto merge=[](Best a,Best b){\n            const int d=std::max(a.depth,b.depth);\n\
    \            if(b.weight>a.weight||(b.weight==a.weight&&b.prev<a.prev))a=b;\n\
    \            a.depth=d;\n            return a;\n        };\n        eez::daily::SegmentTree<Best,decltype(merge)>\
    \ tree(ends.size(),Best{},merge);\n        Analysis out;\n        out.level.resize(jobs.size());\n\
    \        std::vector<int> pred(jobs.size(),-1);\n        std::vector<Wide> dp(jobs.size());\n\
    \        for(Event e:schedule){\n            const auto m=std::lower_bound(ends.begin(),ends.end(),e.y);\n\
    \            const auto i=std::size_t(m-ends.begin());\n            if(e.finish){\n\
    \                const Best here{dp[e.id],e.id,out.level[e.id]+1};\n         \
    \       tree.set(i,merge(tree.get(i),here));\n            }else{\n           \
    \     const auto r=i+(rules.y_touch&&m!=ends.end()&&*m==e.y);\n              \
    \  const auto best=tree.fold(0,r);\n                dp[e.id]=best.weight+jobs[e.id].weight;\n\
    \                pred[e.id]=best.prev;\n                out.level[e.id]=best.depth;\n\
    \            }\n        }\n        const auto best=tree.all_fold();\n        out.weight=best.weight;\n\
    \        out.longest=best.depth;\n        for(int i=best.prev;i>=0;i=pred[i])out.chain.push_back(i);\n\
    \        std::reverse(out.chain.begin(),out.chain.end());\n        return out;\n\
    \    }\n    static Analysis analyze(std::span<const Job> jobs) {return analyze(jobs,Rules{});}\n\
    \n    // Multiplicities are not expanded. omit copies to cover one copy of each\
    \ job.\n    static Cover minimum_chain_cover(std::span<const Job> jobs,std::span<const\
    \ Count> copies,Rules rules) {\n        if(!copies.empty()&&copies.size()!=jobs.size())\n\
    \            throw std::invalid_argument(\"two resource copy count size\");\n\
    \        const auto schedule=events(jobs,rules);\n        Cover out;\n       \
    \ out.starts.resize(jobs.size(),1);\n        if(!copies.empty())std::copy(copies.begin(),copies.end(),out.starts.begin());\n\
    \        out.ends=out.starts;\n        for(auto c:out.starts)out.number+=c;\n\
    \        std::set<std::pair<Wide,int>> open;\n        for(Event e:schedule){\n\
    \            if(e.finish){\n                if(out.ends[e.id])open.emplace(e.y,e.id);\n\
    \                continue;\n            }\n            auto& need=out.starts[e.id];\n\
    \            while(need){\n                auto i=rules.y_touch?open.upper_bound({e.y,std::numeric_limits<int>::max()}):\n\
    \                                     open.lower_bound({e.y,-1});\n          \
    \      if(i==open.begin())break;\n                --i;\n                const\
    \ int from=i->second;\n                auto& supply=out.ends[from];\n        \
    \        const Count take=std::min(supply,need);\n                out.links.push_back({from,e.id,take});\n\
    \                supply-=take;need-=take;out.number-=take;\n                if(!supply)open.erase(i);\n\
    \            }\n        }\n        return out;\n    }\n    static Cover minimum_chain_cover(std::span<const\
    \ Job> jobs,std::span<const Count> copies={}) {\n        return minimum_chain_cover(jobs,copies,Rules{});\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: fast/optimization/TwoResourceOrder.hpp
  requiredBy:
  - tests/two_resource_order.cpp
  - benchmarks/two_resource_order.cpp
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/TwoResourceOrder.hpp
layout: document
title: "2\u3064\u306E\u6642\u9593\u8EF8\u3092\u540C\u6642\u306B\u5B88\u308B\u9396\u3068\
  \u6700\u5C0F\u9396\u88AB\u8986"
---

## 問題

仕事 $i$ が2つの時間軸で区間 $[x_i^-,x_i^+]$、$[y_i^-,y_i^+]$ を占め、重みを持つ。前の仕事が次の仕事に先行するには、両方の時間軸で前の仕事の終了が次の開始より前でなければならない。

次の3つを求められる。

- 両軸で矛盾なく連結できる仕事の列のうち、重みの和が最大のもの。
- 互いに先行できない仕事のグループへの最小分割（最小反鎖分割）。
- すべての仕事をカバーする鎖の最小本数。仕事ごとに複製数を指定でき、複製を実体化する必要はない。

各軸で2本の平行線上の区間を台形の上下の辺とみなすと、既定の設定は台形が接触も交差もしない順序に対応する。例えば、2人がそれぞれの時刻表で同じ順に処理する仕事の最適な列を求められる。

## API

`eez::fast::TwoResourceOrder` を使う。仕事番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `Job{x_begin,x_end,y_begin,y_end,weight}` | 両軸の閉区間と仕事の重み。すべて符号付き64ビット。 |
| `Rules{x_touch,y_touch,x_gap,y_gap}` | 各軸の接触を許すかと、終了から次の開始までの必要間隔。間隔は符号なし64ビット。既定は両軸とも接触を許さず、間隔0。 |
| `analyze(jobs[,rules])` | 重み最大の鎖と反鎖分割情報を返す。 |
| `analysis.weight,chain` | 最適値（符号付き128ビット）と仕事番号の列。空の鎖も許す。 |
| `analysis.longest,level` | 個数での最長鎖長と、仕事ごとの0始まりのレベル。同じレベルがひとつの反鎖。 |
| `minimum_chain_cover(jobs[,copies[,rules]])` | 各仕事を `copies[i]` 回ずつカバーする最小鎖被覆。重みは無視する。省略時は各1回。 |
| `cover.number` | 必要な最小鎖数（符号なし128ビット）。 |
| `cover.starts[i],cover.ends[i]` | 仕事 $i$ から始まる鎖と、仕事 $i$ で終わる鎖の本数。 |
| `cover.links` | `Link{from,to,amount}` の列。 `from` の直後に `to` を置く箇所が `amount` 個あることを表す。 |

軸ごとに、前の終了に `gap` を足した値を次の開始と比較する。`touch` が偽なら $<$、真なら $\le$ を使う。区間の始点と終点が同じでもよいが、同じ仕事が自身に先行できる設定（両軸の接触を許し、両軸の実効長が0）は `std::invalid_argument`。逆向きの区間も不正。仕事数は `INT_MAX/2` 未満。

`cover.links` の辺の流量を各仕事に入る鎖と出る鎖に割り当てれば復元できる。先行関係は非巡回なので、任意に流量を対応付けても閉路はできない。各仕事1コピーなら、 `starts[i]==1` の仕事から後続をたどればよい。

## 計算量と仕組み

仕事数 $N\ge2$ で、両APIとも $O(N\log N)$ 時間、 $O(N)$ 領域。仕事が高々1件なら定数時間・領域。

- **重み最大の鎖・反鎖分割**：第1軸を走査し、すでに終了した仕事のDPを第2軸の終了座標に格納する。各開始イベントでは、第2軸で先行可能な範囲のDP最大値だけをセグメント木から取得する。個数での最長鎖長も同時に求めると、先行可能な2仕事のレベルは必ず異なり、レベルごとの反鎖分割が最小になる。
- **最小鎖被覆**：左側を終了した仕事のコピー、右側を開始した仕事のコピーとして最大二部マッチングを求める。走査中、開始した仕事には第2軸で先行可能な終了のうち最も遅いものから割り当ててよい。より早く終わった供給元を使う最適解があれば、遅い方と交換しても、早い方を後で必要な仕事に割り当てられる。1回ごとに供給か需要のどちらかを使い切るので、圧縮したリンクは $O(N)$ 本。

任意のDAGなら [DAGPathCover](https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html) が使える。こちらは、先行関係が2つの区間で与えられる場合に辺を列挙せず解く。

## 使用例

~~~cpp
#include "fast/optimization/TwoResourceOrder.hpp"
#include <cassert>
#include <vector>

int main() {
    using Order = eez::fast::TwoResourceOrder;
    const std::vector<Order::Job> jobs{ {0,2,0,2,8}, {3,4,3,4,7}, {1,3,0,3,11} };
    const auto best = Order::analyze(jobs);
    assert(best.weight == 15 && best.chain == std::vector<int>({0,1}));
    assert(best.longest == 2);
    const auto cover = Order::minimum_chain_cover(jobs, std::vector<Order::Count>{2,4,9});
    assert(cover.number == 13 && cover.links.size() == 1);
    assert(cover.links[0].from == 0 && cover.links[0].to == 1 && cover.links[0].amount == 2);
}
~~~

## 計測

重み最大鎖は二乗時間のDP（最適値と最長鎖長のみ）、最小鎖被覆はコピーと全辺を明示した上で既存の Hopcroft–Karp を実行する方式と比較した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。最適値と返した鎖・圧縮リンクの実行可能性を検証した。

| 仕事数 | 展開後のコピー数 | 鎖解析：二乗DP | 鎖解析：本実装 | 被覆：展開＋マッチング | 被覆：本実装 |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 8,500 | 未計測 | 217.78 | 6.95 | 未計測 | 未計測 |
| 3,300 | 3,300 | 33.97 | 2.02 | 380.77 | 1.29 |
| 1,150 | 2,845 | 2.58 | 0.65 | 161.46 | 0.53 |
| 50 | 50 | 0.0045 | 0.0111 | 0.0260 | 0.0071 |

小さい仕事列の鎖解析では、単純な二乗DPの方が速いことがある。計測用コードは `benchmarks/two_resource_order.cpp`。

## 参考

- [Felsner・Müller・Wernisch, Trapezoid graphs and generalizations, geometry and algorithms](https://doi.org/10.1016/S0166-218X(96)00013-3)
