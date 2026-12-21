---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_range_inversions.cpp
    title: tests/daily_online_range_inversions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeInversions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeInversions.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineRangeInversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeInversions.hpp.html\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/OnlineRangeInversions.hpp\"\
    \n#include <bit>\n#line 7 \"daily/data-structure/OnlineRangeInversions.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#line 10 \"daily/data-structure/OnlineRangeInversions.hpp\"\
    \n#include <stdexcept>\n#line 13 \"daily/data-structure/OnlineRangeInversions.hpp\"\
    \n\nnamespace eez::daily {\n\nclass OnlineRangeInversions {\npublic:\n    using\
    \ Key = long long;\n    using Count = std::uint64_t;\n    using Assignment = std::pair<std::size_t,Key>;\n\
    \nprivate:\n    using Pos = RegisteredFenwick2D<long long>;\n    std::vector<Key>\
    \ a_;\n    std::size_t width_, blocks_, stride_;\n    Pos positions_;\n    std::vector<std::vector<Key>>\
    \ sorted_;\n    // Differences are modulo 2^64. The final nonnegative inversion\
    \ count fits.\n    std::vector<Count> baseline_, rows_, columns_;\n\n    static\
    \ std::size_t choose_width(std::size_t n, std::size_t b) {\n        if (n > std::numeric_limits<std::int32_t>::max()\
    \ || n == std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    inversion array size\");\n        if (b) return std::min(b,std::max(std::size_t{1},n));\n\
    \        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);\n \
    \   }\n    static std::size_t table_size(std::size_t n, std::size_t stride) {\n\
    \        if (n > std::vector<Count>().max_size()/stride)\n            throw std::length_error(\"\
    inversion block table\");\n        return n*stride;\n    }\n    static std::vector<Pos::Point>\
    \ support(const std::vector<Key>& a,\n                                       \
    \   std::span<const Assignment> allowed) {\n        std::vector<Pos::Point> nodes;\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) nodes.emplace_back(Key(i),a[i]);\n\
    \        for (auto [i,x] : allowed) {\n            if (i >= a.size()) throw std::out_of_range(\"\
    inversion registered position\");\n            nodes.emplace_back(Key(i),x);\n\
    \        }\n        return nodes;\n    }\n    std::size_t end(std::size_t b) const\
    \ {\n        const auto begin = b*width_;\n        return begin + std::min(width_,size()-begin);\n\
    \    }\n    static std::size_t lowbit(std::size_t i) { return i&(0-i); }\n   \
    \ void delta(std::vector<Count>& t, std::size_t row, std::size_t at, Count v)\
    \ {\n        for (auto j = at+1; j <= blocks_; j += lowbit(j)) t[row*stride_+j]\
    \ += v;\n    }\n    Count offset(const std::vector<Count>& t, std::size_t row,\
    \ std::size_t at) const {\n        Count v = 0;\n        for (auto j = at+1; j;\
    \ j -= lowbit(j)) v += t[row*stride_+j];\n        return v;\n    }\n    Count\
    \ rank_less(std::size_t l, std::size_t r, Key x) const {\n        return Count(positions_.prefix(Key(r),x)-positions_.prefix(Key(l),x));\n\
    \    }\n    Count rank_leq(std::size_t l, std::size_t r, Key x) const {\n    \
    \    return x == std::numeric_limits<Key>::max() ? r-l : rank_less(l,r,x+1);\n\
    \    }\n    static Count less(const std::vector<Key>& a, Key x) {\n        return\
    \ Count(std::lower_bound(a.begin(),a.end(),x)-a.begin());\n    }\n    static Count\
    \ greater(const std::vector<Key>& a, Key x) {\n        return Count(a.end()-std::upper_bound(a.begin(),a.end(),x));\n\
    \    }\n    static Count cross(const std::vector<Key>& a, const std::vector<Key>&\
    \ b) {\n        Count v = 0;\n        auto p = b.begin();\n        for (const\
    \ auto x : a) {\n            while (p != b.end() && *p < x) ++p;\n           \
    \ v += Count(p-b.begin());\n        }\n        return v;\n    }\n\npublic:\n \
    \   explicit OnlineRangeInversions(std::vector<Key> a, std::span<const Assignment>\
    \ allowed = {},\n                                  std::size_t block_width = 0)\n\
    \        : a_(std::move(a)), width_(choose_width(a_.size(),block_width)),\n  \
    \        blocks_(a_.size()/width_ + (a_.size()%width_ != 0)), stride_(blocks_+1),\n\
    \          positions_(support(a_,allowed)), sorted_(blocks_),\n          baseline_(table_size(blocks_,stride_)),\
    \ rows_(baseline_.size()), columns_(baseline_.size()) {\n        for (std::size_t\
    \ b = 0; b < blocks_; ++b) {\n            auto& v = sorted_[b];\n            v.assign(a_.begin()+b*width_,a_.begin()+end(b));\n\
    \            std::sort(v.begin(),v.end());\n        }\n        for (auto l = blocks_;\
    \ l != 0;) {\n            --l;\n            Count partial = 0;\n            for\
    \ (std::size_t i = l*width_; i < end(l); ++i)\n                for (std::size_t\
    \ j = i+1; j < end(l); ++j) partial += a_[i] > a_[j];\n            baseline_[l*stride_+l]\
    \ = partial;\n            for (auto r = l+1; r < blocks_; ++r) {\n           \
    \     partial += cross(sorted_[l],sorted_[r]);\n                baseline_[l*stride_+r]\
    \ = baseline_[(l+1)*stride_+r]+partial;\n            }\n        }\n        for\
    \ (std::size_t i = 0; i < size(); ++i) (void)positions_.add(Key(i),a_[i],1);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n    Key get(std::size_t\
    \ i) const { return a_.at(i); }\n\n    bool set(std::size_t i, Key x) {\n    \
    \    const auto old = a_.at(i);\n        if (old == x) return true;\n        if\
    \ (!positions_.add(Key(i),x,1)) return false;\n        (void)positions_.add(Key(i),old,-1);\n\
    \        const auto b = i/width_;\n        Count prefix = 0;\n        for (std::size_t\
    \ j = b*width_; j < i; ++j) prefix += Count(a_[j]>x)-Count(a_[j]>old);\n     \
    \   for (auto j = i+1; j < end(b); ++j) prefix += Count(x>a_[j])-Count(old>a_[j]);\n\
    \        delta(rows_,b,b,prefix);\n        for (auto l = b; l != 0;) {\n     \
    \       --l;\n            prefix += greater(sorted_[l],x)-greater(sorted_[l],old);\n\
    \            delta(rows_,l,b,prefix);\n        }\n        Count suffix = 0;\n\
    \        for (auto r = b+1; r < blocks_; ++r) {\n            suffix += less(sorted_[r],x)-less(sorted_[r],old);\n\
    \            delta(columns_,r,0,suffix);\n            delta(columns_,r,b+1,Count{0}-suffix);\n\
    \        }\n        auto& v = sorted_[b];\n        v.erase(std::lower_bound(v.begin(),v.end(),old));\n\
    \        v.insert(std::lower_bound(v.begin(),v.end(),x),x);\n        a_[i] = x;\n\
    \        return true;\n    }\n\n    Count count(std::size_t l, std::size_t r)\
    \ const {\n        if (l > r || r > size()) throw std::out_of_range(\"inversion\
    \ query range\");\n        if (r-l < 2) return 0;\n        const auto a = l/width_\
    \ + (l%width_ != 0);\n        const auto b = r == size() ? blocks_ : r/width_;\n\
    \        Count v = 0;\n        if (a >= b) {\n            for (auto i = l; i <\
    \ r; ++i) v += rank_less(i+1,r,a_[i]);\n        } else {\n            const auto\
    \ mid_l = a*width_, mid_r = end(b-1);\n            v = baseline_[a*stride_+b-1]+offset(rows_,a,b-1)+offset(columns_,b-1,a);\n\
    \            for (auto i = l; i < mid_l; ++i) v += rank_less(i+1,r,a_[i]);\n \
    \           for (auto i = mid_r; i < r; ++i) v += (i-mid_l)-rank_leq(mid_l,i,a_[i]);\n\
    \        }\n        return v;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeInversions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeInversions.hpp.html\n\
    #include \"RegisteredFenwick2D.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass OnlineRangeInversions {\npublic:\n    using Key = long long;\n    using\
    \ Count = std::uint64_t;\n    using Assignment = std::pair<std::size_t,Key>;\n\
    \nprivate:\n    using Pos = RegisteredFenwick2D<long long>;\n    std::vector<Key>\
    \ a_;\n    std::size_t width_, blocks_, stride_;\n    Pos positions_;\n    std::vector<std::vector<Key>>\
    \ sorted_;\n    // Differences are modulo 2^64. The final nonnegative inversion\
    \ count fits.\n    std::vector<Count> baseline_, rows_, columns_;\n\n    static\
    \ std::size_t choose_width(std::size_t n, std::size_t b) {\n        if (n > std::numeric_limits<std::int32_t>::max()\
    \ || n == std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    inversion array size\");\n        if (b) return std::min(b,std::max(std::size_t{1},n));\n\
    \        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);\n \
    \   }\n    static std::size_t table_size(std::size_t n, std::size_t stride) {\n\
    \        if (n > std::vector<Count>().max_size()/stride)\n            throw std::length_error(\"\
    inversion block table\");\n        return n*stride;\n    }\n    static std::vector<Pos::Point>\
    \ support(const std::vector<Key>& a,\n                                       \
    \   std::span<const Assignment> allowed) {\n        std::vector<Pos::Point> nodes;\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) nodes.emplace_back(Key(i),a[i]);\n\
    \        for (auto [i,x] : allowed) {\n            if (i >= a.size()) throw std::out_of_range(\"\
    inversion registered position\");\n            nodes.emplace_back(Key(i),x);\n\
    \        }\n        return nodes;\n    }\n    std::size_t end(std::size_t b) const\
    \ {\n        const auto begin = b*width_;\n        return begin + std::min(width_,size()-begin);\n\
    \    }\n    static std::size_t lowbit(std::size_t i) { return i&(0-i); }\n   \
    \ void delta(std::vector<Count>& t, std::size_t row, std::size_t at, Count v)\
    \ {\n        for (auto j = at+1; j <= blocks_; j += lowbit(j)) t[row*stride_+j]\
    \ += v;\n    }\n    Count offset(const std::vector<Count>& t, std::size_t row,\
    \ std::size_t at) const {\n        Count v = 0;\n        for (auto j = at+1; j;\
    \ j -= lowbit(j)) v += t[row*stride_+j];\n        return v;\n    }\n    Count\
    \ rank_less(std::size_t l, std::size_t r, Key x) const {\n        return Count(positions_.prefix(Key(r),x)-positions_.prefix(Key(l),x));\n\
    \    }\n    Count rank_leq(std::size_t l, std::size_t r, Key x) const {\n    \
    \    return x == std::numeric_limits<Key>::max() ? r-l : rank_less(l,r,x+1);\n\
    \    }\n    static Count less(const std::vector<Key>& a, Key x) {\n        return\
    \ Count(std::lower_bound(a.begin(),a.end(),x)-a.begin());\n    }\n    static Count\
    \ greater(const std::vector<Key>& a, Key x) {\n        return Count(a.end()-std::upper_bound(a.begin(),a.end(),x));\n\
    \    }\n    static Count cross(const std::vector<Key>& a, const std::vector<Key>&\
    \ b) {\n        Count v = 0;\n        auto p = b.begin();\n        for (const\
    \ auto x : a) {\n            while (p != b.end() && *p < x) ++p;\n           \
    \ v += Count(p-b.begin());\n        }\n        return v;\n    }\n\npublic:\n \
    \   explicit OnlineRangeInversions(std::vector<Key> a, std::span<const Assignment>\
    \ allowed = {},\n                                  std::size_t block_width = 0)\n\
    \        : a_(std::move(a)), width_(choose_width(a_.size(),block_width)),\n  \
    \        blocks_(a_.size()/width_ + (a_.size()%width_ != 0)), stride_(blocks_+1),\n\
    \          positions_(support(a_,allowed)), sorted_(blocks_),\n          baseline_(table_size(blocks_,stride_)),\
    \ rows_(baseline_.size()), columns_(baseline_.size()) {\n        for (std::size_t\
    \ b = 0; b < blocks_; ++b) {\n            auto& v = sorted_[b];\n            v.assign(a_.begin()+b*width_,a_.begin()+end(b));\n\
    \            std::sort(v.begin(),v.end());\n        }\n        for (auto l = blocks_;\
    \ l != 0;) {\n            --l;\n            Count partial = 0;\n            for\
    \ (std::size_t i = l*width_; i < end(l); ++i)\n                for (std::size_t\
    \ j = i+1; j < end(l); ++j) partial += a_[i] > a_[j];\n            baseline_[l*stride_+l]\
    \ = partial;\n            for (auto r = l+1; r < blocks_; ++r) {\n           \
    \     partial += cross(sorted_[l],sorted_[r]);\n                baseline_[l*stride_+r]\
    \ = baseline_[(l+1)*stride_+r]+partial;\n            }\n        }\n        for\
    \ (std::size_t i = 0; i < size(); ++i) (void)positions_.add(Key(i),a_[i],1);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n    Key get(std::size_t\
    \ i) const { return a_.at(i); }\n\n    bool set(std::size_t i, Key x) {\n    \
    \    const auto old = a_.at(i);\n        if (old == x) return true;\n        if\
    \ (!positions_.add(Key(i),x,1)) return false;\n        (void)positions_.add(Key(i),old,-1);\n\
    \        const auto b = i/width_;\n        Count prefix = 0;\n        for (std::size_t\
    \ j = b*width_; j < i; ++j) prefix += Count(a_[j]>x)-Count(a_[j]>old);\n     \
    \   for (auto j = i+1; j < end(b); ++j) prefix += Count(x>a_[j])-Count(old>a_[j]);\n\
    \        delta(rows_,b,b,prefix);\n        for (auto l = b; l != 0;) {\n     \
    \       --l;\n            prefix += greater(sorted_[l],x)-greater(sorted_[l],old);\n\
    \            delta(rows_,l,b,prefix);\n        }\n        Count suffix = 0;\n\
    \        for (auto r = b+1; r < blocks_; ++r) {\n            suffix += less(sorted_[r],x)-less(sorted_[r],old);\n\
    \            delta(columns_,r,0,suffix);\n            delta(columns_,r,b+1,Count{0}-suffix);\n\
    \        }\n        auto& v = sorted_[b];\n        v.erase(std::lower_bound(v.begin(),v.end(),old));\n\
    \        v.insert(std::lower_bound(v.begin(),v.end(),x),x);\n        a_[i] = x;\n\
    \        return true;\n    }\n\n    Count count(std::size_t l, std::size_t r)\
    \ const {\n        if (l > r || r > size()) throw std::out_of_range(\"inversion\
    \ query range\");\n        if (r-l < 2) return 0;\n        const auto a = l/width_\
    \ + (l%width_ != 0);\n        const auto b = r == size() ? blocks_ : r/width_;\n\
    \        Count v = 0;\n        if (a >= b) {\n            for (auto i = l; i <\
    \ r; ++i) v += rank_less(i+1,r,a_[i]);\n        } else {\n            const auto\
    \ mid_l = a*width_, mid_r = end(b-1);\n            v = baseline_[a*stride_+b-1]+offset(rows_,a,b-1)+offset(columns_,b-1,a);\n\
    \            for (auto i = l; i < mid_l; ++i) v += rank_less(i+1,r,a_[i]);\n \
    \           for (auto i = mid_r; i < r; ++i) v += (i-mid_l)-rank_leq(mid_l,i,a_[i]);\n\
    \        }\n        return v;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: daily/data-structure/OnlineRangeInversions.hpp
  requiredBy:
  - tests/daily_online_range_inversions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineRangeInversions.hpp
layout: document
title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u8EE2\u5012\u6570"
---

長さ $N$ の整数列が与えられる。
位置を指定する値の置換と、区間 $[l,r)$ 内の転倒数の照会を、入力順に処理する。

転倒数は $l\le i<j<r$ かつ $A_i>A_j$ を満たす位置の組 $(i,j)$ の個数。
同じ値の組は含まない。

## API

- `OnlineRangeInversions(values,allowed,block_width)`：初期列と、将来の置換で使う `{position,value}` を登録する。登録順は任意。初期値は登録済み。ブロック幅 $0$ は自動設定。
- `set(i,x)`：位置 $i$ の値を $x$ に置換する。未登録の組は変更せず `false`。現在値と同じ値への置換は何も変更せず `true`。
- `count(l,r)`：半開区間 $[l,r)$ の現在の転倒数。空区間は $0$。
- `get(i)`、`size()`：現在値と列長。

位置ごとに代入可能な値だけを事前登録する。置換・照会の実行順や照会の区間は事前に与える必要がない。
値は `long long` 全域を使える。列長は $N\le 2^{31}-1$、結果は `uint64_t`。
範囲外の位置・逆順の区間は `std::out_of_range`。初期登録に範囲外の位置を含めた場合も同じです。処理中にロールバックは行わない。

## 計算量

ブロック幅を $B$、ブロック数を $K=\lceil N/B\rceil$、初期値を含む登録組数を $P$ とする。
$L_N=\log(N+1)$、$L_P=\log(P+1)$ とすると、空列を除き次のとおり。

- 構築：$O(N(B+K)+P(L_P+L_N)+NL_NL_P)$。
- 一点置換：$O(B+K(\log(B+1)+\log(K+1))+L_NL_P)$。
- 区間照会：長さ $L$ として $O(1+\min(B,L)L_NL_P+\log(K+1))$。長さが $0,1$ なら定数時間。
- 領域：$O(K^2+PL_N)$。

固定のブロック幅を使うため、既定値は $\sqrt N$ 程度。
置換なしなら `OfflineRangeInversions`、全体の転倒数しか必要なければ `DynamicInversionCount` の方が適する。

## 仕組み

完全ブロックだけからなる区間について、初期状態で転倒数を前計算する。
一点置換で変わる転倒対は、その点を含むものだけ。
置換点のブロックを含む完全ブロック区間では、転倒数の変化を左境界だけに依存する項と、右境界だけに依存する項の和に分けられる。

この二つの項を行別・列別の Fenwick 木で保持し、端の不完全ブロックとの転倒対は登録済み座標の二次元 Fenwick 木で数える。

[Library Checker: Static Range Inversions Query](https://judge.yosupo.jp/problem/static_range_inversions_query) は置換を伴わない部分に対応する。
