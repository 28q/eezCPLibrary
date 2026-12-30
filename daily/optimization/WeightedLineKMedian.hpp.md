---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/DivideConquerDP.hpp
    title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\
      \u5C0F\u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedLineKMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedLineKMedian.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedLineKMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedLineKMedian.hpp.html\n\
    #line 2 \"daily/dp/DivideConquerDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Returns the leftmost minimum column of each row.\n// The leftmost minima\
    \ must be nondecreasing in row order.\ntemplate<class Value>\nstd::vector<int>\
    \ monotone_row_minima(int rows, int cols, Value value) {\n    if (rows < 0 ||\
    \ cols < 0 || (rows && !cols))\n        throw std::invalid_argument(\"monotone\
    \ row minima dimensions\");\n    std::vector<int> opt(rows);\n    const auto visit\
    \ = [&](auto&& self, int top, int bottom, int lo, int hi) -> void {\n        if\
    \ (top == bottom) return;\n        const int mid = top + (bottom - top) / 2;\n\
    \        int best = lo;\n        auto cost = value(mid, lo);\n        for (int\
    \ k = lo + 1; k < hi; ++k) {\n            auto candidate = value(mid, k);\n  \
    \          if (candidate < cost) {\n                cost = candidate;\n      \
    \          best = k;\n            }\n        }\n        opt[mid] = best;\n   \
    \     self(self, top, mid, lo, best + 1);\n        self(self, mid + 1, bottom,\
    \ best, hi);\n    };\n    visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n\
    } // namespace eez::daily\n#line 4 \"daily/optimization/WeightedLineKMedian.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/optimization/WeightedLineKMedian.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #line 12 \"daily/optimization/WeightedLineKMedian.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedLinePoint { std::int64_t position,weight; };\nstruct WeightedLineKMedianResult\
    \ {\n    std::int64_t cost;\n    std::vector<std::int64_t> centers;\n    std::vector<std::size_t>\
    \ cluster;\n};\n\ninline std::optional<WeightedLineKMedianResult> weighted_line_k_median(\n\
    \    std::span<const WeightedLinePoint> points,std::size_t k) {\n    using I=std::int64_t;\n\
    \    constexpr I bound=1'000'000'000;\n    if(points.empty()) return WeightedLineKMedianResult{0,{},{}};\n\
    \    if(!k) return std::nullopt;\n    if(points.size()>1'000'000)throw std::length_error(\"\
    line k-median point count\");\n    struct Item {I x,w;std::size_t id;};\n    std::vector<Item>\
    \ a;\n    I total=0;\n    for(std::size_t i=0;i<points.size();++i){\n        auto\
    \ [x,w]=points[i];\n        if(x<-bound || x>bound || w<0 || w>bound-total)\n\
    \            throw std::out_of_range(\"line k-median data bound\");\n        total+=w;a.push_back({x,w,i});\n\
    \    }\n    std::sort(a.begin(),a.end(),[](auto x,auto y){return x.x==y.x?x.id<y.id:x.x<y.x;});\n\
    \    const int n=static_cast<int>(a.size()),groups=static_cast<int>(std::min(k,a.size()));\n\
    \    std::vector<I> w(n+1),p(n+1);\n    for(int i=0;i<n;++i){w[i+1]=w[i]+a[i].w;p[i+1]=p[i]+a[i].x*a[i].w;}\n\
    \    const auto median=[&](int l,int r){\n        auto mass=w[r]-w[l];\n     \
    \   const auto target=w[l]+(mass+1)/2;\n        return static_cast<int>(std::lower_bound(w.begin()+l+1,w.begin()+r+1,target)-w.begin())-1;\n\
    \    };\n    const auto cost=[&](int l,int r){\n        auto q=median(l,r);\n\
    \        auto x=a[q].x;\n        return x*(w[q]-w[l])-(p[q]-p[l])+(p[r]-p[q+1])-x*(w[r]-w[q+1]);\n\
    \    };\n    if(groups==n){\n        WeightedLineKMedianResult ans{0,{},std::vector<std::size_t>(n)};\n\
    \        for(int i=0;i<n;++i){ans.centers.push_back(a[i].x);ans.cluster[a[i].id]=i;}\n\
    \        return ans;\n    }\n    constexpr I inf=std::numeric_limits<I>::max();\n\
    \    std::vector<I> old(n+1,inf),next(n+1,inf);\n    std::vector<std::vector<int>>\
    \ cut(groups,std::vector<int>(n+1));\n    old[0]=0;\n    for(int t=1;t<=groups;++t){\n\
    \        const auto value=[&](int row,int col){\n            int l=col+t-1,r=row+t;\n\
    \            return l>=r||old[l]==inf?inf:old[l]+cost(l,r);\n        };\n    \
    \    const int m=n-t+1;\n        auto best=monotone_row_minima(m,m,value);\n \
    \       for(int i=0;i<m;++i){cut[t-1][i+t]=best[i]+t-1;next[i+t]=value(i,best[i]);}\n\
    \        old.swap(next);\n    }\n    WeightedLineKMedianResult ans{old[n],std::vector<I>(groups),std::vector<std::size_t>(n)};\n\
    \    for(int t=groups,r=n;t--;){\n        const int l=cut[t][r];\n        ans.centers[t]=a[median(l,r)].x;\n\
    \        for(int j=l;j<r;++j)ans.cluster[a[j].id]=t;\n        r=l;\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedLineKMedian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedLineKMedian.hpp.html\n\
    #include \"../dp/DivideConquerDP.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedLinePoint\
    \ { std::int64_t position,weight; };\nstruct WeightedLineKMedianResult {\n   \
    \ std::int64_t cost;\n    std::vector<std::int64_t> centers;\n    std::vector<std::size_t>\
    \ cluster;\n};\n\ninline std::optional<WeightedLineKMedianResult> weighted_line_k_median(\n\
    \    std::span<const WeightedLinePoint> points,std::size_t k) {\n    using I=std::int64_t;\n\
    \    constexpr I bound=1'000'000'000;\n    if(points.empty()) return WeightedLineKMedianResult{0,{},{}};\n\
    \    if(!k) return std::nullopt;\n    if(points.size()>1'000'000)throw std::length_error(\"\
    line k-median point count\");\n    struct Item {I x,w;std::size_t id;};\n    std::vector<Item>\
    \ a;\n    I total=0;\n    for(std::size_t i=0;i<points.size();++i){\n        auto\
    \ [x,w]=points[i];\n        if(x<-bound || x>bound || w<0 || w>bound-total)\n\
    \            throw std::out_of_range(\"line k-median data bound\");\n        total+=w;a.push_back({x,w,i});\n\
    \    }\n    std::sort(a.begin(),a.end(),[](auto x,auto y){return x.x==y.x?x.id<y.id:x.x<y.x;});\n\
    \    const int n=static_cast<int>(a.size()),groups=static_cast<int>(std::min(k,a.size()));\n\
    \    std::vector<I> w(n+1),p(n+1);\n    for(int i=0;i<n;++i){w[i+1]=w[i]+a[i].w;p[i+1]=p[i]+a[i].x*a[i].w;}\n\
    \    const auto median=[&](int l,int r){\n        auto mass=w[r]-w[l];\n     \
    \   const auto target=w[l]+(mass+1)/2;\n        return static_cast<int>(std::lower_bound(w.begin()+l+1,w.begin()+r+1,target)-w.begin())-1;\n\
    \    };\n    const auto cost=[&](int l,int r){\n        auto q=median(l,r);\n\
    \        auto x=a[q].x;\n        return x*(w[q]-w[l])-(p[q]-p[l])+(p[r]-p[q+1])-x*(w[r]-w[q+1]);\n\
    \    };\n    if(groups==n){\n        WeightedLineKMedianResult ans{0,{},std::vector<std::size_t>(n)};\n\
    \        for(int i=0;i<n;++i){ans.centers.push_back(a[i].x);ans.cluster[a[i].id]=i;}\n\
    \        return ans;\n    }\n    constexpr I inf=std::numeric_limits<I>::max();\n\
    \    std::vector<I> old(n+1,inf),next(n+1,inf);\n    std::vector<std::vector<int>>\
    \ cut(groups,std::vector<int>(n+1));\n    old[0]=0;\n    for(int t=1;t<=groups;++t){\n\
    \        const auto value=[&](int row,int col){\n            int l=col+t-1,r=row+t;\n\
    \            return l>=r||old[l]==inf?inf:old[l]+cost(l,r);\n        };\n    \
    \    const int m=n-t+1;\n        auto best=monotone_row_minima(m,m,value);\n \
    \       for(int i=0;i<m;++i){cut[t-1][i+t]=best[i]+t-1;next[i+t]=value(i,best[i]);}\n\
    \        old.swap(next);\n    }\n    WeightedLineKMedianResult ans{old[n],std::vector<I>(groups),std::vector<std::size_t>(n)};\n\
    \    for(int t=groups,r=n;t--;){\n        const int l=cut[t][r];\n        ans.centers[t]=a[median(l,r)].x;\n\
    \        for(int j=l;j<r;++j)ans.cluster[a[j].id]=t;\n        r=l;\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/dp/DivideConquerDP.hpp
  isVerificationFile: false
  path: daily/optimization/WeightedLineKMedian.hpp
  requiredBy:
  - tests/daily_cluster_and_ranked_assignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedLineKMedian.hpp
layout: document
title: "\u76F4\u7DDA\u4E0A\u306E\u91CD\u307F\u4ED8\u304DK\u30E1\u30C7\u30A3\u30A2\u30F3"
---

直線上の重み付き点列に対して、高々 $K$ 個の中心を選び、各点から最寄りの中心までの距離と重みの積の総和を最小にする。

## API

- `weighted_line_k_median(points,k)`：各点は `WeightedLinePoint{position,weight}`。
- `cost` に最小値、`centers` に最適な中心の座標、`cluster[i]` に入力点 $i$ を割り当てた中心の番号を返す。中心は座標の昇順で、同じ座標も許す。`cluster` は0始まりで、並べ替え前の入力順。
  設置する中心数は $\min(K,N)$ 個。重み0の点もいずれかのクラスタに含め、クラスタの割当そのものは距離最小の中心を選ぶ規約ではない。
- 空点列の費用は $0$、非空で $K=0$ なら `nullopt`。

## 使用例

3点を1個の施設で担当する。重み付き中央値の座標3に置くと、距離の重み付き和は10。

~~~cpp
#include "daily/optimization/WeightedLineKMedian.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedLinePoint points[]{ {0,1}, {3,3}, {10,1}};
    const auto r = weighted_line_k_median(points, 1);
    assert(r && r->cost == 10 && r->centers[0] == 3);
}
~~~

## 制約（適用条件）

- 非空かつ $K>0$ で $N>10^6$ なら `std::length_error`。座標の絶対値が $10^9$ を超える場合、負の重み、または重みの総和が $10^9$ を超える場合は `std::out_of_range`。
- 座標順の連続クラスタへ分ける。重み付き中央値を区間費用とし、Monge 性から分割統治DPを用いる。
- $$K'=\min(K,N)$$ として、$N\ge2$、$$1\le K'<N$$ では時間 $$O(K'N\log^2 N)$$、領域 $$O(K'N)$$。$$K'=N$$ のときは整列だけで時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ または $K=0$ は定数。

検索例：一次元の最寄り施設配置、重み付きクラスタリング、weighted line k-median Monge DP.
