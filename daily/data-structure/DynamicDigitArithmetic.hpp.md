---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_digit_arithmetic.cpp
    title: tests/daily_dynamic_digit_arithmetic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicDigitArithmetic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicDigitArithmetic.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicDigitArithmetic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicDigitArithmetic.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Both operands have the same fixed length, least\
    \ significant digit first.\nclass DynamicDigitArithmetic {\npublic:\n    using\
    \ Word = std::uint64_t;\n    enum class Operation { add, subtract };\n    struct\
    \ Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ s;\n            bool more;\n            do {\n                Word rem = 0;\n\
    \                more = false;\n                for (auto i = words.size(); i--;)\
    \ {\n                    const auto v = (rem<<32)|words[i];\n                \
    \    words[i] = std::uint32_t(v/10);\n                    rem = v%10;\n      \
    \              more |= words[i] != 0;\n                }\n                s.push_back(char('0'+rem));\n\
    \            } while (more);\n            std::reverse(s.begin(),s.end());\n \
    \           return s;\n        }\n    };\n    struct Slice {\n        Sum digit_sum;\n\
    \        std::size_t nonzero = 0;\n        bool outgoing = false;\n        friend\
    \ bool operator==(Slice,Slice) = default;\n    };\n\nprivate:\n    using Transfer\
    \ = std::array<Slice,2>;\n    using Node = std::array<Transfer,2>;\n    Word radix_;\n\
    \    std::size_t base_ = 1;\n    std::vector<std::pair<Word,Word>> digits_;\n\
    \    std::vector<Node> tree_;\n\n    static unsigned id(Operation op) { return\
    \ op == Operation::add ? 0 : 1; }\n    static Transfer identity() { return {Slice{},Slice{{},0,true}};\
    \ }\n    static Sum add(Sum a,Sum b) {\n        const auto lo = a.lo+b.lo;\n \
    \       return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Transfer then(const\
    \ Transfer& a,const Transfer& b) {\n        Transfer out;\n        for (unsigned\
    \ i = 0; i < 2; ++i) {\n            const auto x = a[i],y = b[x.outgoing];\n \
    \           out[i] = {add(x.digit_sum,y.digit_sum),x.nonzero+y.nonzero,y.outgoing};\n\
    \        }\n        return out;\n    }\n    void check_digit(Word x) const {\n\
    \        if (x >= radix_) throw std::out_of_range(\"digit outside radix\");\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"digit slice\");\n    }\n    std::pair<Word,bool>\
    \ single(Word a,Word b,Operation op,bool incoming) const {\n        if (op ==\
    \ Operation::subtract) {\n            bool borrow = a < b;\n            auto digit\
    \ = borrow ? radix_-(b-a) : a-b;\n            if (incoming) {\n              \
    \  if (!digit) return {radix_-1,true};\n                --digit;\n           \
    \ }\n            return {digit,borrow};\n        }\n        const bool carry =\
    \ a >= radix_-b;\n        auto digit = carry ? a-(radix_-b) : a+b;\n        if\
    \ (incoming) {\n            if (digit == radix_-1) return {0,true};\n        \
    \    ++digit;\n        }\n        return {digit,carry};\n    }\n    Node point(Word\
    \ a,Word b) const {\n        Node n;\n        for (unsigned s = 0; s < 2; ++s)\
    \ for (unsigned i = 0; i < 2; ++i) {\n            const auto [v,out] = single(a,b,s\
    \ ? Operation::subtract : Operation::add,i != 0);\n            n[s][i] = {{0,v},std::size_t(v!=0),out};\n\
    \        }\n        return n;\n    }\n    void pull(std::size_t p) {\n       \
    \ for (unsigned s = 0; s < 2; ++s) tree_[p][s] = then(tree_[2*p][s],tree_[2*p+1][s]);\n\
    \    }\n    Slice range(std::size_t l,std::size_t r,unsigned s,bool incoming)\
    \ const {\n        Transfer a = identity(), b = identity();\n        for (l +=\
    \ base_,r += base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = then(a,tree_[l++][s]);\n\
    \            if (r%2) b = then(tree_[--r][s],b);\n        }\n        return then(a,b)[incoming];\n\
    \    }\n    std::size_t pick(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                     unsigned s,bool& incoming,std::size_t&\
    \ k) const {\n        if (b <= l || r <= a) return size();\n        if (l <= a\
    \ && b <= r) {\n            const auto x = tree_[p][s][incoming];\n          \
    \  if (k >= x.nonzero) { k -= x.nonzero; incoming = x.outgoing; return size();\
    \ }\n            if (b-a == 1) return a;\n        }\n        const auto m = a+(b-a)/2;\n\
    \        const auto x = pick(2*p,a,m,l,r,s,incoming,k);\n        return x == size()\
    \ ? pick(2*p+1,m,b,l,r,s,incoming,k) : x;\n    }\n\npublic:\n    explicit DynamicDigitArithmetic(Word\
    \ radix,std::span<const Word> left,std::span<const Word> right)\n        : radix_(radix)\
    \ {\n        if (radix_ < 2 || left.size() != right.size()) throw std::invalid_argument(\"\
    digit arithmetic shape\");\n        if (left.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"digit length\");\n        digits_.reserve(left.size());\n\
    \        for (std::size_t i = 0; i < left.size(); ++i) {\n            check_digit(left[i]);\n\
    \            check_digit(right[i]);\n            digits_.emplace_back(left[i],right[i]);\n\
    \        }\n        while (base_ < size()) {\n            if (base_ > tree_.max_size()/4)\
    \ throw std::length_error(\"digit arithmetic tree\");\n            base_ *= 2;\n\
    \        }\n        tree_.resize(2*base_,Node{identity(),identity()});\n     \
    \   for (std::size_t i = 0; i < size(); ++i)\n            tree_[base_+i] = point(digits_[i].first,digits_[i].second);\n\
    \        for (auto p = base_; p > 1;) pull(--p);\n    }\n    std::size_t size()\
    \ const { return digits_.size(); }\n    Word radix() const { return radix_; }\n\
    \n    void set(std::size_t i,Word a,Word b) {\n        check_digit(a);\n     \
    \   check_digit(b);\n        digits_.at(i) = {a,b};\n        auto p = base_+i;\n\
    \        tree_[p] = point(a,b);\n        while ((p /= 2) != 0) pull(p);\n    }\n\
    \    void set_left(std::size_t i,Word x) { set(i,x,digits_.at(i).second); }\n\
    \    void set_right(std::size_t i,Word x) { set(i,digits_.at(i).first,x); }\n\n\
    \    Slice total(Operation op = Operation::add) const { return tree_[1][id(op)][0];\
    \ }\n    Slice summarize(std::size_t l,std::size_t r,Operation op = Operation::add,bool\
    \ incoming = false) const {\n        bounds(l,r);\n        return range(l,r,id(op),incoming);\n\
    \    }\n    Slice result_slice(std::size_t l,std::size_t r,Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        const auto s = id(op);\n        return\
    \ range(l,r,s,range(0,l,s,false).outgoing);\n    }\n    Word digit(std::size_t\
    \ i,Operation op = Operation::add) const {\n        const auto [a,b] = digits_.at(i);\n\
    \        return single(a,b,op,range(0,i,id(op),false).outgoing).first;\n    }\n\
    \    std::optional<std::size_t> kth_nonzero(std::size_t l,std::size_t r,std::size_t\
    \ k,\n                                           Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        if (l == r) return std::nullopt;\n  \
    \      const auto s = id(op);\n        bool incoming = range(0,l,s,false).outgoing;\n\
    \        const auto i = pick(1,0,base_,l,r,s,incoming,k);\n        if (i == size())\
    \ return std::nullopt;\n        return i;\n    }\n    std::strong_ordering compare()\
    \ const {\n        const auto s = total(Operation::subtract);\n        if (s.outgoing)\
    \ return std::strong_ordering::less;\n        return s.nonzero ? std::strong_ordering::greater\
    \ : std::strong_ordering::equal;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicDigitArithmetic.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicDigitArithmetic.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Both operands have the same fixed length, least\
    \ significant digit first.\nclass DynamicDigitArithmetic {\npublic:\n    using\
    \ Word = std::uint64_t;\n    enum class Operation { add, subtract };\n    struct\
    \ Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ s;\n            bool more;\n            do {\n                Word rem = 0;\n\
    \                more = false;\n                for (auto i = words.size(); i--;)\
    \ {\n                    const auto v = (rem<<32)|words[i];\n                \
    \    words[i] = std::uint32_t(v/10);\n                    rem = v%10;\n      \
    \              more |= words[i] != 0;\n                }\n                s.push_back(char('0'+rem));\n\
    \            } while (more);\n            std::reverse(s.begin(),s.end());\n \
    \           return s;\n        }\n    };\n    struct Slice {\n        Sum digit_sum;\n\
    \        std::size_t nonzero = 0;\n        bool outgoing = false;\n        friend\
    \ bool operator==(Slice,Slice) = default;\n    };\n\nprivate:\n    using Transfer\
    \ = std::array<Slice,2>;\n    using Node = std::array<Transfer,2>;\n    Word radix_;\n\
    \    std::size_t base_ = 1;\n    std::vector<std::pair<Word,Word>> digits_;\n\
    \    std::vector<Node> tree_;\n\n    static unsigned id(Operation op) { return\
    \ op == Operation::add ? 0 : 1; }\n    static Transfer identity() { return {Slice{},Slice{{},0,true}};\
    \ }\n    static Sum add(Sum a,Sum b) {\n        const auto lo = a.lo+b.lo;\n \
    \       return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Transfer then(const\
    \ Transfer& a,const Transfer& b) {\n        Transfer out;\n        for (unsigned\
    \ i = 0; i < 2; ++i) {\n            const auto x = a[i],y = b[x.outgoing];\n \
    \           out[i] = {add(x.digit_sum,y.digit_sum),x.nonzero+y.nonzero,y.outgoing};\n\
    \        }\n        return out;\n    }\n    void check_digit(Word x) const {\n\
    \        if (x >= radix_) throw std::out_of_range(\"digit outside radix\");\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"digit slice\");\n    }\n    std::pair<Word,bool>\
    \ single(Word a,Word b,Operation op,bool incoming) const {\n        if (op ==\
    \ Operation::subtract) {\n            bool borrow = a < b;\n            auto digit\
    \ = borrow ? radix_-(b-a) : a-b;\n            if (incoming) {\n              \
    \  if (!digit) return {radix_-1,true};\n                --digit;\n           \
    \ }\n            return {digit,borrow};\n        }\n        const bool carry =\
    \ a >= radix_-b;\n        auto digit = carry ? a-(radix_-b) : a+b;\n        if\
    \ (incoming) {\n            if (digit == radix_-1) return {0,true};\n        \
    \    ++digit;\n        }\n        return {digit,carry};\n    }\n    Node point(Word\
    \ a,Word b) const {\n        Node n;\n        for (unsigned s = 0; s < 2; ++s)\
    \ for (unsigned i = 0; i < 2; ++i) {\n            const auto [v,out] = single(a,b,s\
    \ ? Operation::subtract : Operation::add,i != 0);\n            n[s][i] = {{0,v},std::size_t(v!=0),out};\n\
    \        }\n        return n;\n    }\n    void pull(std::size_t p) {\n       \
    \ for (unsigned s = 0; s < 2; ++s) tree_[p][s] = then(tree_[2*p][s],tree_[2*p+1][s]);\n\
    \    }\n    Slice range(std::size_t l,std::size_t r,unsigned s,bool incoming)\
    \ const {\n        Transfer a = identity(), b = identity();\n        for (l +=\
    \ base_,r += base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = then(a,tree_[l++][s]);\n\
    \            if (r%2) b = then(tree_[--r][s],b);\n        }\n        return then(a,b)[incoming];\n\
    \    }\n    std::size_t pick(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                     unsigned s,bool& incoming,std::size_t&\
    \ k) const {\n        if (b <= l || r <= a) return size();\n        if (l <= a\
    \ && b <= r) {\n            const auto x = tree_[p][s][incoming];\n          \
    \  if (k >= x.nonzero) { k -= x.nonzero; incoming = x.outgoing; return size();\
    \ }\n            if (b-a == 1) return a;\n        }\n        const auto m = a+(b-a)/2;\n\
    \        const auto x = pick(2*p,a,m,l,r,s,incoming,k);\n        return x == size()\
    \ ? pick(2*p+1,m,b,l,r,s,incoming,k) : x;\n    }\n\npublic:\n    explicit DynamicDigitArithmetic(Word\
    \ radix,std::span<const Word> left,std::span<const Word> right)\n        : radix_(radix)\
    \ {\n        if (radix_ < 2 || left.size() != right.size()) throw std::invalid_argument(\"\
    digit arithmetic shape\");\n        if (left.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"digit length\");\n        digits_.reserve(left.size());\n\
    \        for (std::size_t i = 0; i < left.size(); ++i) {\n            check_digit(left[i]);\n\
    \            check_digit(right[i]);\n            digits_.emplace_back(left[i],right[i]);\n\
    \        }\n        while (base_ < size()) {\n            if (base_ > tree_.max_size()/4)\
    \ throw std::length_error(\"digit arithmetic tree\");\n            base_ *= 2;\n\
    \        }\n        tree_.resize(2*base_,Node{identity(),identity()});\n     \
    \   for (std::size_t i = 0; i < size(); ++i)\n            tree_[base_+i] = point(digits_[i].first,digits_[i].second);\n\
    \        for (auto p = base_; p > 1;) pull(--p);\n    }\n    std::size_t size()\
    \ const { return digits_.size(); }\n    Word radix() const { return radix_; }\n\
    \n    void set(std::size_t i,Word a,Word b) {\n        check_digit(a);\n     \
    \   check_digit(b);\n        digits_.at(i) = {a,b};\n        auto p = base_+i;\n\
    \        tree_[p] = point(a,b);\n        while ((p /= 2) != 0) pull(p);\n    }\n\
    \    void set_left(std::size_t i,Word x) { set(i,x,digits_.at(i).second); }\n\
    \    void set_right(std::size_t i,Word x) { set(i,digits_.at(i).first,x); }\n\n\
    \    Slice total(Operation op = Operation::add) const { return tree_[1][id(op)][0];\
    \ }\n    Slice summarize(std::size_t l,std::size_t r,Operation op = Operation::add,bool\
    \ incoming = false) const {\n        bounds(l,r);\n        return range(l,r,id(op),incoming);\n\
    \    }\n    Slice result_slice(std::size_t l,std::size_t r,Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        const auto s = id(op);\n        return\
    \ range(l,r,s,range(0,l,s,false).outgoing);\n    }\n    Word digit(std::size_t\
    \ i,Operation op = Operation::add) const {\n        const auto [a,b] = digits_.at(i);\n\
    \        return single(a,b,op,range(0,i,id(op),false).outgoing).first;\n    }\n\
    \    std::optional<std::size_t> kth_nonzero(std::size_t l,std::size_t r,std::size_t\
    \ k,\n                                           Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        if (l == r) return std::nullopt;\n  \
    \      const auto s = id(op);\n        bool incoming = range(0,l,s,false).outgoing;\n\
    \        const auto i = pick(1,0,base_,l,r,s,incoming,k);\n        if (i == size())\
    \ return std::nullopt;\n        return i;\n    }\n    std::strong_ordering compare()\
    \ const {\n        const auto s = total(Operation::subtract);\n        if (s.outgoing)\
    \ return std::strong_ordering::less;\n        return s.nonzero ? std::strong_ordering::greater\
    \ : std::strong_ordering::equal;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicDigitArithmetic.hpp
  requiredBy:
  - tests/daily_dynamic_digit_arithmetic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicDigitArithmetic.hpp
layout: document
title: "\u6841\u3092\u70B9\u66F4\u65B0\u3057\u305F\u52A0\u7B97\u30FB\u6E1B\u7B97\u306E\
  \u7167\u4F1A"
---

同じ基数 $B$・同じ桁数の二つの非負整数が、下位桁から順番に与えられる。
いずれかの数の一桁を置換しながら、二数の和または差の桁や、指定桁範囲の集計を求める。

長い繰り上がり・借りが発生しても、元の整数全体を作り直さない。

## API

- `DynamicDigitArithmetic(radix,left,right)`：下位桁を添字 $0$ とする二つの桁列で初期化する。 `size()`、`radix()`：桁数と基数。
- `set(i,a,b)`：両方の第 $i$ 桁を置換。 `set_left(i,a)`、`set_right(i,b)`：片方だけ置換。
- `Operation::add` は和、 `Operation::subtract` は左辺から右辺を引いた差。既定は和。
- `digit(i,op)`：下位桁からの繰り上がり・借りを反映した、第 $i$ 桁の値。
- `result_slice(l,r,op)`：下位桁からの繰り上がり・借りを反映した区間 $[l,r)$ の `Slice`。
- `summarize(l,r,op,incoming)`：下位桁と切り離し、 $l$ 桁へ明示的に `incoming` を入れたときの `Slice`。
- `total(op)`：下位 $N$ 桁の `Slice`。 `compare()`：入力二数の大小関係。
- `kth_nonzero(l,r,k,op)`：指定桁範囲で下位側から $0$ 始まりの第 $k$ 非零桁の位置。存在しなければ `nullopt`。
- `Slice`：数値そのものではなく、範囲内の**桁の値の和** `digit_sum`、非零桁数 `nonzero`、次の桁に出る繰り上がりまたは借り `outgoing`。桁和は符号なし128ビット相当で、 `decimal()` で十進文字列にできる。

$2\le B\le 2^{64}-1$、各桁は $0$ 以上 $B$ 未満、桁数は $N\le 2^{32}-1$。
総和の上位への繰り上がりは `total().outgoing` で取得し、下位 $N$ 桁の桁和には含めない。
差の各桁は $B^N$ を法として下位 $N$ 桁を表す。全桁を通じて借りが出れば、左辺の元の数が右辺より小さい。
空の桁区間は入力フラグをそのまま次へ渡す。

## 計算量

構築・領域 $O(N)$。
桁の更新・桁値の照会・桁範囲の集計・非零桁の順位探索は $O(\log N)$（$N\le1$ では定数時間）。
全体の集計と二数の比較は $O(1)$。

各区間を「繰り上がり・借りの入力が $0$ または $1$ の場合の、出力フラグと桁集計」の表で表す。
下位側区間の出力フラグを上位側への入力として合成するため、一桁の変更だけなら祖先節点だけを計算し直せばよい。

[HackerRank: Changing Bits](https://www.hackerrank.com/challenges/changing-bits/problem) は、
基数 $2$ の加算・一点更新・結果の桁照会に対応する。
