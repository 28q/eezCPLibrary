---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_prefix_average.cpp
    title: tests/daily_dynamic_prefix_average.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPrefixAverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPrefixAverage.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicPrefixAverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPrefixAverage.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPrefixAverage {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    using Len = std::uint32_t;\n\
    \    struct Point { Len length; I sum; };\n    struct Block {\n        I sum =\
    \ 0;\n        std::vector<Point> lower,upper;\n    };\n    struct Product {\n\
    \        U high,low;\n        auto operator<=>(const Product&) const = default;\n\
    \    };\n\npublic:\n    struct Prefix {\n        std::size_t end;    // Exclusive.\n\
    \        I sum;\n        Len length;\n    };\n    struct Extremes { Prefix minimum,maximum;\
    \ };\n\n    explicit DynamicPrefixAverage(std::vector<std::int32_t> values,std::size_t\
    \ block_size = 0)\n        : a_(std::move(values)), width_(block_size ? block_size\
    \ : default_width(size())) {\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicPrefixAverage size\");\n        blocks_.resize(size()/width_+(size()%width_\
    \ != 0));\n        for (std::size_t i = 0; i < blocks_.size(); ++i) rebuild(i);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n    std::int32_t\
    \ get(std::size_t i) const { return a_.at(i); }\n    void set(std::size_t i,std::int32_t\
    \ x) {\n        if (a_.at(i) == x) return;\n        a_[i] = x;\n        rebuild(i/width_);\n\
    \    }\n\n    std::optional<Extremes> query(std::size_t l,std::size_t r,std::size_t\
    \ min_length = 1) const {\n        check(l,r,min_length);\n        if (min_length\
    \ > r-l) return std::nullopt;\n        std::optional<Extremes> ans;\n        const\
    \ auto update = [&](const Prefix& p) {\n            if (!ans) ans = Extremes{p,p};\n\
    \            const auto below = compare(p.sum,p.length,ans->minimum.sum,ans->minimum.length);\n\
    \            const auto above = compare(p.sum,p.length,ans->maximum.sum,ans->maximum.length);\n\
    \            if (below < 0 || (below == 0 && p.end < ans->minimum.end)) ans->minimum\
    \ = p;\n            if (above > 0 || (above == 0 && p.end < ans->maximum.end))\
    \ ans->maximum = p;\n            return false;\n        };\n        visit(l,r,min_length,[&](const\
    \ Block& b,std::size_t i,I sum) {\n            update(tangent<false>(b.lower,i,l,sum));\n\
    \            update(tangent<true>(b.upper,i,l,sum));\n            return false;\n\
    \        },update);\n        return ans;\n    }\n\n    std::optional<Prefix> first_at_least(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \            std::size_t min_length = 1) const {\n        return first<true>(l,r,numerator,denominator,min_length);\n\
    \    }\n\n    std::optional<Prefix> first_at_most(std::size_t l,std::size_t r,I\
    \ numerator,Len denominator,\n                                        std::size_t\
    \ min_length = 1) const {\n        return first<false>(l,r,numerator,denominator,min_length);\n\
    \    }\n\nprivate:\n    std::vector<std::int32_t> a_;\n    std::size_t width_;\n\
    \    std::vector<Block> blocks_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n/s) ++s;\n        return\
    \ s;\n    }\n\n    static U magnitude(I x) { return x < 0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\n\n    static Product multiply(U x,Len y) {\n       \
    \ const U a = (x & 0xffffffffULL)*y;\n        const U b = (x >> 32)*y;\n     \
    \   const U low = a+(b << 32);\n        return {(b >> 32)+(low < a),low};\n  \
    \  }\n\n    static int compare(I a,Len b,I c,Len d) {\n        if ((a < 0) !=\
    \ (c < 0)) return a < 0 ? -1 : 1;\n        const auto x = multiply(magnitude(a),d),y\
    \ = multiply(magnitude(c),b);\n        if (x == y) return 0;\n        return ((x\
    \ < y) != (a < 0)) ? -1 : 1;\n    }\n\n    void check(std::size_t l,std::size_t\
    \ r,std::size_t min_length) const {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    DynamicPrefixAverage range\");\n        if (!min_length) throw std::invalid_argument(\"\
    DynamicPrefixAverage minimum length\");\n    }\n\n    template<bool Upper>\n \
    \   static void add_point(std::vector<Point>& hull,Point p) {\n        while (hull.size()\
    \ >= 2) {\n            const auto a = hull[hull.size()-2],b = hull.back();\n \
    \           const auto q = compare(b.sum-a.sum,b.length-a.length,p.sum-b.sum,p.length-b.length);\n\
    \            if (Upper ? q > 0 : q < 0) break;\n            hull.pop_back();\n\
    \        }\n        hull.push_back(p);\n    }\n\n    void rebuild(std::size_t\
    \ b) {\n        const auto start = b*width_,len = std::min(size()-start,width_);\n\
    \        auto& block = blocks_[b];\n        block.lower.clear();\n        block.upper.clear();\n\
    \        block.lower.reserve(len);\n        block.upper.reserve(len);\n      \
    \  I sum = 0;\n        for (std::size_t i = 0; i < len; ++i) {\n            sum\
    \ += a_[start+i];\n            const Point p{static_cast<Len>(i+1),sum};\n   \
    \         add_point<false>(block.lower,p);\n            add_point<true>(block.upper,p);\n\
    \        }\n        block.sum = sum;\n    }\n\n    template<bool Upper>\n    static\
    \ Prefix tangent(const std::vector<Point>& hull,std::size_t i,std::size_t l,I\
    \ sum) {\n        const auto make = [&](Point p) {\n            return Prefix{i+p.length,sum+p.sum,static_cast<Len>(i-l+p.length)};\n\
    \        };\n        std::size_t low = 0,high = hull.size()-1;\n        while\
    \ (low < high) {\n            const auto m = low+(high-low)/2;\n            const\
    \ auto a = make(hull[m]),b = make(hull[m+1]);\n            const auto q = compare(a.sum,a.length,b.sum,b.length);\n\
    \            if (Upper ? q < 0 : q > 0) low = m+1;\n            else high = m;\n\
    \        }\n        return make(hull[low]);\n    }\n\n    template<class Full,class\
    \ Partial>\n    void visit(std::size_t l,std::size_t r,std::size_t min_length,Full\
    \ full,Partial partial) const {\n        I sum = 0;\n        std::size_t i = l;\n\
    \        while (i < r) {\n            const auto b = i/width_,start = b*width_,end\
    \ = start+std::min(width_,size()-start);\n            const auto stop = std::min(r,end);\n\
    \            if (i == start && stop == end) {\n                if (end-l < min_length\
    \ ||\n                    (i-l+1 >= min_length && !full(blocks_[b],i,sum))) {\n\
    \                    sum += blocks_[b].sum;\n                    i = stop;\n \
    \                   continue;\n                }\n            }\n            while\
    \ (i < stop) {\n                sum += a_[i++];\n                if (i-l >= min_length\
    \ && partial(Prefix{i,sum,static_cast<Len>(i-l)})) return;\n            }\n  \
    \      }\n    }\n\n    template<bool AtLeast>\n    std::optional<Prefix> first(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \   std::size_t min_length) const {\n        check(l,r,min_length);\n        if\
    \ (!denominator) throw std::invalid_argument(\"DynamicPrefixAverage denominator\"\
    );\n        if (min_length > r-l) return std::nullopt;\n        std::optional<Prefix>\
    \ answer;\n        const auto accepts = [&](Prefix p) {\n            const auto\
    \ q = compare(p.sum,p.length,numerator,denominator);\n            return AtLeast\
    \ ? q >= 0 : q <= 0;\n        };\n        visit(l,r,min_length,[&](const Block&\
    \ b,std::size_t i,I sum) {\n            if constexpr (AtLeast) return accepts(tangent<true>(b.upper,i,l,sum));\n\
    \            else return accepts(tangent<false>(b.lower,i,l,sum));\n        },[&](Prefix\
    \ p) {\n            if (!accepts(p)) return false;\n            answer = p;\n\
    \            return true;\n        });\n        return answer;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPrefixAverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPrefixAverage.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPrefixAverage {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    using Len = std::uint32_t;\n\
    \    struct Point { Len length; I sum; };\n    struct Block {\n        I sum =\
    \ 0;\n        std::vector<Point> lower,upper;\n    };\n    struct Product {\n\
    \        U high,low;\n        auto operator<=>(const Product&) const = default;\n\
    \    };\n\npublic:\n    struct Prefix {\n        std::size_t end;    // Exclusive.\n\
    \        I sum;\n        Len length;\n    };\n    struct Extremes { Prefix minimum,maximum;\
    \ };\n\n    explicit DynamicPrefixAverage(std::vector<std::int32_t> values,std::size_t\
    \ block_size = 0)\n        : a_(std::move(values)), width_(block_size ? block_size\
    \ : default_width(size())) {\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicPrefixAverage size\");\n        blocks_.resize(size()/width_+(size()%width_\
    \ != 0));\n        for (std::size_t i = 0; i < blocks_.size(); ++i) rebuild(i);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n    std::int32_t\
    \ get(std::size_t i) const { return a_.at(i); }\n    void set(std::size_t i,std::int32_t\
    \ x) {\n        if (a_.at(i) == x) return;\n        a_[i] = x;\n        rebuild(i/width_);\n\
    \    }\n\n    std::optional<Extremes> query(std::size_t l,std::size_t r,std::size_t\
    \ min_length = 1) const {\n        check(l,r,min_length);\n        if (min_length\
    \ > r-l) return std::nullopt;\n        std::optional<Extremes> ans;\n        const\
    \ auto update = [&](const Prefix& p) {\n            if (!ans) ans = Extremes{p,p};\n\
    \            const auto below = compare(p.sum,p.length,ans->minimum.sum,ans->minimum.length);\n\
    \            const auto above = compare(p.sum,p.length,ans->maximum.sum,ans->maximum.length);\n\
    \            if (below < 0 || (below == 0 && p.end < ans->minimum.end)) ans->minimum\
    \ = p;\n            if (above > 0 || (above == 0 && p.end < ans->maximum.end))\
    \ ans->maximum = p;\n            return false;\n        };\n        visit(l,r,min_length,[&](const\
    \ Block& b,std::size_t i,I sum) {\n            update(tangent<false>(b.lower,i,l,sum));\n\
    \            update(tangent<true>(b.upper,i,l,sum));\n            return false;\n\
    \        },update);\n        return ans;\n    }\n\n    std::optional<Prefix> first_at_least(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \            std::size_t min_length = 1) const {\n        return first<true>(l,r,numerator,denominator,min_length);\n\
    \    }\n\n    std::optional<Prefix> first_at_most(std::size_t l,std::size_t r,I\
    \ numerator,Len denominator,\n                                        std::size_t\
    \ min_length = 1) const {\n        return first<false>(l,r,numerator,denominator,min_length);\n\
    \    }\n\nprivate:\n    std::vector<std::int32_t> a_;\n    std::size_t width_;\n\
    \    std::vector<Block> blocks_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n/s) ++s;\n        return\
    \ s;\n    }\n\n    static U magnitude(I x) { return x < 0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\n\n    static Product multiply(U x,Len y) {\n       \
    \ const U a = (x & 0xffffffffULL)*y;\n        const U b = (x >> 32)*y;\n     \
    \   const U low = a+(b << 32);\n        return {(b >> 32)+(low < a),low};\n  \
    \  }\n\n    static int compare(I a,Len b,I c,Len d) {\n        if ((a < 0) !=\
    \ (c < 0)) return a < 0 ? -1 : 1;\n        const auto x = multiply(magnitude(a),d),y\
    \ = multiply(magnitude(c),b);\n        if (x == y) return 0;\n        return ((x\
    \ < y) != (a < 0)) ? -1 : 1;\n    }\n\n    void check(std::size_t l,std::size_t\
    \ r,std::size_t min_length) const {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    DynamicPrefixAverage range\");\n        if (!min_length) throw std::invalid_argument(\"\
    DynamicPrefixAverage minimum length\");\n    }\n\n    template<bool Upper>\n \
    \   static void add_point(std::vector<Point>& hull,Point p) {\n        while (hull.size()\
    \ >= 2) {\n            const auto a = hull[hull.size()-2],b = hull.back();\n \
    \           const auto q = compare(b.sum-a.sum,b.length-a.length,p.sum-b.sum,p.length-b.length);\n\
    \            if (Upper ? q > 0 : q < 0) break;\n            hull.pop_back();\n\
    \        }\n        hull.push_back(p);\n    }\n\n    void rebuild(std::size_t\
    \ b) {\n        const auto start = b*width_,len = std::min(size()-start,width_);\n\
    \        auto& block = blocks_[b];\n        block.lower.clear();\n        block.upper.clear();\n\
    \        block.lower.reserve(len);\n        block.upper.reserve(len);\n      \
    \  I sum = 0;\n        for (std::size_t i = 0; i < len; ++i) {\n            sum\
    \ += a_[start+i];\n            const Point p{static_cast<Len>(i+1),sum};\n   \
    \         add_point<false>(block.lower,p);\n            add_point<true>(block.upper,p);\n\
    \        }\n        block.sum = sum;\n    }\n\n    template<bool Upper>\n    static\
    \ Prefix tangent(const std::vector<Point>& hull,std::size_t i,std::size_t l,I\
    \ sum) {\n        const auto make = [&](Point p) {\n            return Prefix{i+p.length,sum+p.sum,static_cast<Len>(i-l+p.length)};\n\
    \        };\n        std::size_t low = 0,high = hull.size()-1;\n        while\
    \ (low < high) {\n            const auto m = low+(high-low)/2;\n            const\
    \ auto a = make(hull[m]),b = make(hull[m+1]);\n            const auto q = compare(a.sum,a.length,b.sum,b.length);\n\
    \            if (Upper ? q < 0 : q > 0) low = m+1;\n            else high = m;\n\
    \        }\n        return make(hull[low]);\n    }\n\n    template<class Full,class\
    \ Partial>\n    void visit(std::size_t l,std::size_t r,std::size_t min_length,Full\
    \ full,Partial partial) const {\n        I sum = 0;\n        std::size_t i = l;\n\
    \        while (i < r) {\n            const auto b = i/width_,start = b*width_,end\
    \ = start+std::min(width_,size()-start);\n            const auto stop = std::min(r,end);\n\
    \            if (i == start && stop == end) {\n                if (end-l < min_length\
    \ ||\n                    (i-l+1 >= min_length && !full(blocks_[b],i,sum))) {\n\
    \                    sum += blocks_[b].sum;\n                    i = stop;\n \
    \                   continue;\n                }\n            }\n            while\
    \ (i < stop) {\n                sum += a_[i++];\n                if (i-l >= min_length\
    \ && partial(Prefix{i,sum,static_cast<Len>(i-l)})) return;\n            }\n  \
    \      }\n    }\n\n    template<bool AtLeast>\n    std::optional<Prefix> first(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \   std::size_t min_length) const {\n        check(l,r,min_length);\n        if\
    \ (!denominator) throw std::invalid_argument(\"DynamicPrefixAverage denominator\"\
    );\n        if (min_length > r-l) return std::nullopt;\n        std::optional<Prefix>\
    \ answer;\n        const auto accepts = [&](Prefix p) {\n            const auto\
    \ q = compare(p.sum,p.length,numerator,denominator);\n            return AtLeast\
    \ ? q >= 0 : q <= 0;\n        };\n        visit(l,r,min_length,[&](const Block&\
    \ b,std::size_t i,I sum) {\n            if constexpr (AtLeast) return accepts(tangent<true>(b.upper,i,l,sum));\n\
    \            else return accepts(tangent<false>(b.lower,i,l,sum));\n        },[&](Prefix\
    \ p) {\n            if (!accepts(p)) return false;\n            answer = p;\n\
    \            return true;\n        });\n        return answer;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicPrefixAverage.hpp
  requiredBy:
  - tests/daily_dynamic_prefix_average.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicPrefixAverage.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u3064\u304D\u306E\u6700\u5C0F\u30FB\u6700\u5927\u63A5\u982D\
  \u5E73\u5747"
---

符号付き整数列と、要素の置換・添字区間の照会が与えられる。
指定区間の左端から始まる部分区間のうち、長さが指定値以上で平均が最小または最大となる区間を求める。
また、平均が指定した有理数以上または以下となる、終了位置が最も早い区間を求める。

平均を浮動小数点数に丸めず、元の和と長さで返す。
開始位置は照会区間の左端に固定する。任意の開始位置を同時に最適化するものではない。

## API

- `DynamicPrefixAverage(values,block_size=0)`： `int32_t` の値列から構築。ブロック幅 $0$ は自動。
- `size()`、 `get(i)`、 `set(i,x)`：列長、位置の参照、点置換。
- `query(l,r,min_length=1)`：半開区間 $[l,r)$ 内で、左端 $l$ から始まる長さ `min_length` 以上の接頭辞のうち、平均が最小・最大のもの。
- `first_at_least(l,r,p,q,min_length=1)`、 `first_at_most(l,r,p,q,min_length=1)`：
  平均が $p/q$ 以上・以下となる最初の接頭辞。 $q$ は正。
- `Prefix` は排他的な終了位置 `end`、符号付き64ビットの `sum`、 `length` を持つ。
  平均は $\mathrm{sum}/\mathrm{length}$。同率の最適値は終了位置が最も小さいものを返す。
  条件を満たす非空接頭辞がなければ `nullopt`。

列長は $2^{32}-1$ 以下、最小長は正。閾値の分子は `int64_t`、分母は正の `uint32_t`。
積の比較は符号と整数の上下2部分を使い、浮動小数点や処理系依存の128ビット型は不要。

## 計算量

ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。既定では $S$ は $\sqrt N$ 程度。

- 構築と領域 $O(N)$。格納するブロック内接頭点は、上下の凸包それぞれで最大 $N$ 個。
- 点置換 $O(S)$。一点参照 $O(1)$。
- 区間の最小・最大および境界照会 $O(S+M\log(S+1))$。

各ブロックの接頭辞を、点 $(\mathrm{length},\mathrm{sum})$ として上下の凸包にまとめる。
指定の左端から接頭平均を求めると、各ブロックの候補は外側の点から凸包への傾きになる。
凸包上で二分探索し、照会端や最小長で分断されたブロックだけ直接調べる。
最初に閾値を満たす位置を求める場合は、候補が見つかったブロックの中も直接調べる。
