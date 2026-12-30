---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_parallel_binary_traffic.cpp
    title: tests/daily_parallel_binary_traffic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ParallelBinaryTraffic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParallelBinaryTraffic.hpp
  bundledCode: "#line 2 \"daily/string/ParallelBinaryTraffic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ParallelBinaryTraffic.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Synchronous traffic on a line:\
    \ one round may swap any subset of the \"10\"\n// pairs present at the beginning\
    \ of that round. Minimal number of rounds.\nclass ParallelBinaryTraffic {\n  \
    \  using S=std::size_t;\n    std::vector<S> start_,target_;\n    S rounds_=0;\n\
    \    ParallelBinaryTraffic()=default;\npublic:\n    static std::optional<ParallelBinaryTraffic>\
    \ solve(std::string_view p,std::string_view q) {\n        if (p.size()!=q.size())\
    \ return std::nullopt;\n        ParallelBinaryTraffic h;\n        for (S i=0;i<p.size();++i)\
    \ {\n            if (p[i]=='1') h.start_.push_back(i);\n            else if (p[i]!='0')\
    \ return std::nullopt;\n            if (q[i]=='1') h.target_.push_back(i);\n \
    \           else if (q[i]!='0') return std::nullopt;\n        }\n        const\
    \ S m=h.start_.size();\n        if (m!=h.target_.size()) return std::nullopt;\n\
    \        for (S k=0;k<m;++k) if (h.start_[k]>h.target_[k]) return std::nullopt;\n\
    \n        auto a=[&](S k){return h.start_[k]-k;}; // initial zeros before token\
    \ k\n        std::deque<S> best; S j=0;\n        for (S k=0;k<m;++k) {\n     \
    \       const S b=h.target_[k]-k;\n            while (!best.empty() && best.front()<k)\
    \ best.pop_front();\n            if (j<k) j=k;\n            while (j<m && a(j)<b)\
    \ {\n                // Compare (j-a(j)) to (u-a(u)) without signed subtraction.\n\
    \                while (!best.empty() && j-best.back()>=a(j)-a(best.back())) best.pop_back();\n\
    \                best.push_back(j++);\n            }\n            if (a(k)<b)\
    \ {\n                const S u=best.front();\n                h.rounds_=std::max(h.rounds_,(b-a(u))+(u-k));\n\
    \            }\n        }\n        return h;\n    }\n    std::size_t rounds()\
    \ const { return rounds_; }\n    std::uint64_t unit_swaps() const {\n        std::uint64_t\
    \ sum=0;\n        for (S k=0;k<start_.size();++k) {\n            const auto d=target_[k]-start_[k];\n\
    \            if (d>std::numeric_limits<std::uint64_t>::max()-sum)\n          \
    \      throw std::overflow_error(\"binary traffic unit swap count exceeds uint64\"\
    );\n            sum+=static_cast<std::uint64_t>(d);\n        }\n        return\
    \ sum;\n    }\n    // Exactly ticks nonempty rounds, never inserting idle rounds.\
    \ This comparison\n    // does not sum the full count, so it also works if the\
    \ true total exceeds uint64.\n    bool can_finish_in(std::uint64_t ticks) const\
    \ {\n        if (rounds_>ticks) return false;\n        for (S k=0;k<start_.size();++k)\
    \ {\n            const auto d=target_[k]-start_[k];\n            if (d>=ticks)\
    \ return true;\n            ticks-=static_cast<std::uint64_t>(d);\n        }\n\
    \        return ticks==0;\n    }\n    // Visit (zero-based round, left endpoint\
    \ i of the swap [i,i+1]).\n    // Calls are grouped by round; swaps of one round\
    \ touch disjoint positions.\n    template<class Visit> void for_each_swap(Visit\
    \ visit) const {\n        if (!rounds_) return;\n        auto pos=start_;\n  \
    \      const S m=pos.size();\n        std::vector<S> current,next;\n        std::vector<bool>\
    \ queued(m,false);\n        auto movable=[&](S k) {\n            return pos[k]<target_[k]\
    \ && (k+1==m || pos[k+1]-pos[k]>1);\n        };\n        for (S k=0;k<m;++k) if\
    \ (movable(k)) current.push_back(k);\n        for (S tick=0;!current.empty();++tick)\
    \ {\n            for (auto k:current) { visit(tick,pos[k]); ++pos[k]; }\n    \
    \        next.clear();\n            auto offer=[&](S k) {\n                if\
    \ (!queued[k] && movable(k)) { queued[k]=true; next.push_back(k); }\n        \
    \    };\n            for (auto k:current) {\n                offer(k);\n     \
    \           if (k) offer(k-1); // only a moved right neighbor can release a blocked\
    \ token\n            }\n            for (auto k:next) queued[k]=false;\n     \
    \       current.swap(next);\n        }\n    }\n    // False makes no callbacks.\
    \ Otherwise emits exactly ticks nonempty rounds.\n    template<class Visit> bool\
    \ for_each_swap_in(std::uint64_t ticks,Visit visit) const {\n        if (!can_finish_in(ticks))\
    \ return false;\n        std::uint64_t splits=ticks-static_cast<std::uint64_t>(rounds_),\
    \ out=0;\n        S last=0; bool seen=false;\n        for_each_swap([&](S round,S\
    \ index) {\n            if (seen && round!=last) ++out;\n            else if (seen\
    \ && splits) { ++out; --splits; }\n            visit(out,index);\n           \
    \ last=round; seen=true;\n        });\n        return true;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParallelBinaryTraffic.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ParallelBinaryTraffic.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Synchronous traffic on a line:\
    \ one round may swap any subset of the \"10\"\n// pairs present at the beginning\
    \ of that round. Minimal number of rounds.\nclass ParallelBinaryTraffic {\n  \
    \  using S=std::size_t;\n    std::vector<S> start_,target_;\n    S rounds_=0;\n\
    \    ParallelBinaryTraffic()=default;\npublic:\n    static std::optional<ParallelBinaryTraffic>\
    \ solve(std::string_view p,std::string_view q) {\n        if (p.size()!=q.size())\
    \ return std::nullopt;\n        ParallelBinaryTraffic h;\n        for (S i=0;i<p.size();++i)\
    \ {\n            if (p[i]=='1') h.start_.push_back(i);\n            else if (p[i]!='0')\
    \ return std::nullopt;\n            if (q[i]=='1') h.target_.push_back(i);\n \
    \           else if (q[i]!='0') return std::nullopt;\n        }\n        const\
    \ S m=h.start_.size();\n        if (m!=h.target_.size()) return std::nullopt;\n\
    \        for (S k=0;k<m;++k) if (h.start_[k]>h.target_[k]) return std::nullopt;\n\
    \n        auto a=[&](S k){return h.start_[k]-k;}; // initial zeros before token\
    \ k\n        std::deque<S> best; S j=0;\n        for (S k=0;k<m;++k) {\n     \
    \       const S b=h.target_[k]-k;\n            while (!best.empty() && best.front()<k)\
    \ best.pop_front();\n            if (j<k) j=k;\n            while (j<m && a(j)<b)\
    \ {\n                // Compare (j-a(j)) to (u-a(u)) without signed subtraction.\n\
    \                while (!best.empty() && j-best.back()>=a(j)-a(best.back())) best.pop_back();\n\
    \                best.push_back(j++);\n            }\n            if (a(k)<b)\
    \ {\n                const S u=best.front();\n                h.rounds_=std::max(h.rounds_,(b-a(u))+(u-k));\n\
    \            }\n        }\n        return h;\n    }\n    std::size_t rounds()\
    \ const { return rounds_; }\n    std::uint64_t unit_swaps() const {\n        std::uint64_t\
    \ sum=0;\n        for (S k=0;k<start_.size();++k) {\n            const auto d=target_[k]-start_[k];\n\
    \            if (d>std::numeric_limits<std::uint64_t>::max()-sum)\n          \
    \      throw std::overflow_error(\"binary traffic unit swap count exceeds uint64\"\
    );\n            sum+=static_cast<std::uint64_t>(d);\n        }\n        return\
    \ sum;\n    }\n    // Exactly ticks nonempty rounds, never inserting idle rounds.\
    \ This comparison\n    // does not sum the full count, so it also works if the\
    \ true total exceeds uint64.\n    bool can_finish_in(std::uint64_t ticks) const\
    \ {\n        if (rounds_>ticks) return false;\n        for (S k=0;k<start_.size();++k)\
    \ {\n            const auto d=target_[k]-start_[k];\n            if (d>=ticks)\
    \ return true;\n            ticks-=static_cast<std::uint64_t>(d);\n        }\n\
    \        return ticks==0;\n    }\n    // Visit (zero-based round, left endpoint\
    \ i of the swap [i,i+1]).\n    // Calls are grouped by round; swaps of one round\
    \ touch disjoint positions.\n    template<class Visit> void for_each_swap(Visit\
    \ visit) const {\n        if (!rounds_) return;\n        auto pos=start_;\n  \
    \      const S m=pos.size();\n        std::vector<S> current,next;\n        std::vector<bool>\
    \ queued(m,false);\n        auto movable=[&](S k) {\n            return pos[k]<target_[k]\
    \ && (k+1==m || pos[k+1]-pos[k]>1);\n        };\n        for (S k=0;k<m;++k) if\
    \ (movable(k)) current.push_back(k);\n        for (S tick=0;!current.empty();++tick)\
    \ {\n            for (auto k:current) { visit(tick,pos[k]); ++pos[k]; }\n    \
    \        next.clear();\n            auto offer=[&](S k) {\n                if\
    \ (!queued[k] && movable(k)) { queued[k]=true; next.push_back(k); }\n        \
    \    };\n            for (auto k:current) {\n                offer(k);\n     \
    \           if (k) offer(k-1); // only a moved right neighbor can release a blocked\
    \ token\n            }\n            for (auto k:next) queued[k]=false;\n     \
    \       current.swap(next);\n        }\n    }\n    // False makes no callbacks.\
    \ Otherwise emits exactly ticks nonempty rounds.\n    template<class Visit> bool\
    \ for_each_swap_in(std::uint64_t ticks,Visit visit) const {\n        if (!can_finish_in(ticks))\
    \ return false;\n        std::uint64_t splits=ticks-static_cast<std::uint64_t>(rounds_),\
    \ out=0;\n        S last=0; bool seen=false;\n        for_each_swap([&](S round,S\
    \ index) {\n            if (seen && round!=last) ++out;\n            else if (seen\
    \ && splits) { ++out; --splits; }\n            visit(out,index);\n           \
    \ last=round; seen=true;\n        });\n        return true;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ParallelBinaryTraffic.hpp
  requiredBy:
  - tests/daily_parallel_binary_traffic.cpp
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ParallelBinaryTraffic.hpp
layout: document
title: "\u91CD\u306A\u3089\u306A\u3044\u96A3\u63A510\u306E\u4E00\u658901\u7F6E\u63DB\
  \u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
---

## 問題

二値列 $P,Q$ が与えられる。各操作の **開始時点** で隣接する `10` の添字対を任意個選び、同時に `01` に置換する。$P$ を $Q$ にする最小操作回数と、各回の交換位置を求める。さらに、何もしない回を挟まずちょうど指定回数で到達する条件も扱う。以下では一斉操作1回をラウンドと呼ぶ。

`1100 → 1010 → 0101 → 0011` は **3 ラウンド、4 回の交換**。2 ラウンド目には離れた 2 組を同時に動かす。空いたばかりのマスに別の 1 が入れるのは次のラウンドからである。目標は整列済みでなくてもよい。

~~~cpp
#include "daily/string/ParallelBinaryTraffic.hpp"
#include <cassert>
#include <string>
#include <utility>
int main() {
    std::string p="1100", q="0011";
    auto h=eez::daily::ParallelBinaryTraffic::solve(p,q);
    assert(h && h->rounds()==3 && h->unit_swaps()==4);
    h->for_each_swap([&](std::size_t tick,std::size_t i){
        assert(tick<3);
        std::swap(p[i],p[i+1]);
    });
    assert(p==q);
    assert(!h->can_finish_in(2) && h->can_finish_in(4));
    p="1100";
    bool ok=h->for_each_swap_in(4,[&](std::uint64_t tick,std::size_t i){
        assert(tick<4);
        std::swap(p[i],p[i+1]);
    });
    assert(ok && p==q);
}
~~~

## API

- `ParallelBinaryTraffic::solve(p,q)`：`std::string_view` を 2 個取り、圧縮手順を `optional` で返す。長さが異なる・二値でない・到達不能なら `nullopt`。空列同士を含め、同じ有効な列は 0 ラウンド。
- `h.rounds()`：最小ラウンド数。$O(1)$。
- `h.unit_swaps()`：ラウンドを区別せず数えた交換の総数。$O(B)$。ここで $B$ は 1 の個数。`uint64_t` を超えた場合はこの問い合わせだけが `overflow_error` を送出する。
- `h.for_each_swap(visit)`：各手について `visit(tick,i)` を呼ぶ。どちらも **0 始まり**。位置 $i,i+1$ を交換する。同一ラウンドの手は互いに素で、列挙順に即時反映しても同じ結果になる。

- `h.can_finish_in(k)`：空ラウンドを入れずに、ちょうど $k$ ラウンドで到達できるか。$O(B)$。すでに一致しているときは $k=0$ だけが可能。$k$ は `uint64_t`。
- `h.for_each_swap_in(k,visit)`：可能ならちょうど $k$ 個の非空ラウンドにまとめて `visit(tick,i)` を呼び、`true` を返す。不可能なら一度も呼ばず `false`。最短版と同様、同一ラウンドの手は互いに素。$O(B+K)$ 時間・$O(B)$ 空間。

長さ $N$ に対して判定・最短ラウンドの構築は $O(N)$ 時間・$O(B)$ 空間。全 $K$ 交換の列挙は $O(B+K)$ 時間・$O(B)$ 作業領域で、交換回数が二次でも手順を展開せずに最短ラウンドだけ取得できる。

## なぜ最短か

左から $k$ 番目（0 始まり）の 1 の初期位置を $s_k$、目標位置を $t_k$ とする。1 同士の順番は変わらず、左にも動けないから、個数が等しく全ての $s_k\le t_k$ が必要。条件を満たせば、前が空いていてまだ目標に着いていない 1 を毎回全て動かせばよい。ほかの 1 の経路を妨げる早すぎる移動はない。

正確なラウンド数は全手を列挙せず求められる。1 の位置からその番号を引き、初期・目標を $a_k=s_k-k$、$b_k=t_k-k$ とおく。いずれも非減少列で、各 1 の左にある 0 の個数を表す。$a_k\le y<b_k$ のとき、$k$ 番の 1 がこの個数を $y$ から $y+1$ にするイベントを $(k,y)$ と書く。

$(k,y)$ に必要な直前イベントは、自身の直前 $(k,y-1)$ と右隣が空ける $(k+1,y)$ のうち、存在するものだけ。ないものは最初から満たされている。同じラウンドの移動で空いたマスは使えないので、それぞれ厳密に前のラウンドに必要である。従って、全ての可能な手を毎回実行すれば、イベントの最早ラウンドはそこに至る最長依存鎖の長さになる（1 ラウンド目を長さ 1 と数える）。

$k$ が動くとき、その最後のイベントは $(k,b_k-1)$。番号 $j\ge k$ から始まる鎖は、$y$ を増やすか番号を減らすだけなので、長さは $b_k-a_j+j-k$ 以下。$a_j<b_k$ なら、実際に $j$ の行の左端から $b_k-1$ まで進み、そこから $k$ の行まで移れる。途中のイベントの存在は $a_i,b_i$ の単調性による。よって $k$ の最終ラウンドは

$$
\max_{j\ge k,\ a_j<b_k}(b_k-a_j+j-k).
$$

これを全ての動く $k$ について最大化すれば答え。$j$ の候補区間の両端は $k$ と共に右へしか動かないので、$j-a_j$ の最大値を単調キューで管理すると全体 $O(N)$。復元するときは実際に動いた 1 とその左隣だけを次の候補にし、毎ラウンドの全列走査を避ける。

## ちょうど指定したラウンド数

最短ラウンド数を $T$、交換の総数を $K$ とする。全ての合法手は 1 を右に 1 マスだけ動かすから、$K$ はどの手順でも同じ。1 ラウンドは非空なので、指定回数 $k$ には $T\le k\le K$ が必要である。一方、同じラウンド内の手は位置が重ならず、いくつかに分けても合法で、その全てを終えた盤面も同じ。最短手順の各ラウンドを必要なだけ分割すれば、この範囲の整数は全て達成できる。

[Codeforces 1333D: Challenges in school №41](https://codeforces.com/problemset/problem/1333/D) では `R` を `1`、`L` を `0` として、目標を全ての `0` の後に全ての `1` が続く列とする。指定された $k$ に対して `for_each_swap_in` を呼び、同じ `tick` の位置をまとめて **`i+1`** を出力すればよい。ラウンドごとに先頭へ交換数を付ける。

## 検証

長さ 9 以下の全二値列対について、その時点での合法交換の**全部分集合**を 1 辺とする BFS と照合した。目標に至った全手順で、各ラウンドの位置が重ならないことも再生確認している。`1` が 10 万個、その後に `0` が 10 万個の列の完全な並べ替えでは、交換総数は 100 億回、最短は 199,999 ラウンドであり、いずれも手順を展開する必要はない。

小さい盤面では最短だけでなく、全ての到達経路の長さを列挙し、指定ラウンドの可否と手順を照合した。CF1333D の公式例 3 件は、出力を読み戻して各行の交換数・位置の重複・開始時点の向き・最終盤面を確認している（ローカル検証、オンライン提出なし）。
