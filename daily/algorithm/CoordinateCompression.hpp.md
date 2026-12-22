---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sequence.cpp
    title: tests/daily_sequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateCompression.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateCompression.hpp
  bundledCode: "#line 2 \"daily/algorithm/CoordinateCompression.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateCompression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Less = std::less<>>\nclass CoordinateCompression {\n    std::vector<T>\
    \ keys_;\n    Less less_;\npublic:\n    explicit CoordinateCompression(std::vector<T>\
    \ keys, Less less = {})\n        : keys_(std::move(keys)), less_(std::move(less))\
    \ {\n        std::sort(keys_.begin(), keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(),\
    \ keys_.end(), [&](const T& a, const T& b) {\n            return !less_(a,b) &&\
    \ !less_(b,a);\n        }), keys_.end());\n    }\n    std::size_t size() const\
    \ { return keys_.size(); }\n    const std::vector<T>& values() const { return\
    \ keys_; }\n    auto lower(const T& x) const -> std::size_t {\n        return\
    \ std::lower_bound(keys_.begin(), keys_.end(), x, less_) - keys_.begin();\n  \
    \  }\n    auto upper(const T& x) const -> std::size_t {\n        return std::upper_bound(keys_.begin(),\
    \ keys_.end(), x, less_) - keys_.begin();\n    }\n    bool contains(const T& x)\
    \ const {\n        auto i = lower(x);\n        return i < size() && !less_(x,\
    \ keys_[i]);\n    }\n    std::size_t rank(const T& x) const {\n        auto i\
    \ = lower(x);\n        if (i == size() || less_(x, keys_[i])) throw std::out_of_range(\"\
    unregistered coordinate\");\n        return i;\n    }\n    template<class Range>\n\
    \    std::vector<std::size_t> encode(const Range& a) const {\n        std::vector<std::size_t>\
    \ out;\n        for (const auto& x : a) out.push_back(rank(x));\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateCompression.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateCompression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Less = std::less<>>\nclass CoordinateCompression {\n    std::vector<T>\
    \ keys_;\n    Less less_;\npublic:\n    explicit CoordinateCompression(std::vector<T>\
    \ keys, Less less = {})\n        : keys_(std::move(keys)), less_(std::move(less))\
    \ {\n        std::sort(keys_.begin(), keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(),\
    \ keys_.end(), [&](const T& a, const T& b) {\n            return !less_(a,b) &&\
    \ !less_(b,a);\n        }), keys_.end());\n    }\n    std::size_t size() const\
    \ { return keys_.size(); }\n    const std::vector<T>& values() const { return\
    \ keys_; }\n    auto lower(const T& x) const -> std::size_t {\n        return\
    \ std::lower_bound(keys_.begin(), keys_.end(), x, less_) - keys_.begin();\n  \
    \  }\n    auto upper(const T& x) const -> std::size_t {\n        return std::upper_bound(keys_.begin(),\
    \ keys_.end(), x, less_) - keys_.begin();\n    }\n    bool contains(const T& x)\
    \ const {\n        auto i = lower(x);\n        return i < size() && !less_(x,\
    \ keys_[i]);\n    }\n    std::size_t rank(const T& x) const {\n        auto i\
    \ = lower(x);\n        if (i == size() || less_(x, keys_[i])) throw std::out_of_range(\"\
    unregistered coordinate\");\n        return i;\n    }\n    template<class Range>\n\
    \    std::vector<std::size_t> encode(const Range& a) const {\n        std::vector<std::size_t>\
    \ out;\n        for (const auto& x : a) out.push_back(rank(x));\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CoordinateCompression.hpp
  requiredBy:
  - tests/daily_sequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoordinateCompression.hpp
layout: document
title: "\u5EA7\u6A19\u5727\u7E2E\u3068\u5883\u754C\u306E\u691C\u7D22"
---

比較可能な座標の列に対して、同値な座標に同じ番号を割り当て、比較順を保つ $0$ 始まりの順位を求める。

## API

名前空間は `eez::daily`。

- `CoordinateCompression<T,Less> c(keys, less={})`：登録値を比較関数の順に整列し、比較上同値なら一つにまとめる。左辺値として渡した列はコピーし、`std::move(keys)` で渡せば所有権を移せます。
- `c.size()` は異なる値の数 $K$。`c.values()[i]` は順位 $i$ の代表値。添字は $0\le i<K$。
- `c.lower(x)` / `c.upper(x)` は $x$ と同値な登録値の範囲 $[l,r)$ の両端。未登録なら $l=r$ で、どちらも挿入位置です。たとえば閉区間 $[a,b]$ の座標は昇順辞書で $[c.lower(a),c.upper(b))$ に対応する。
- `c.contains(x)` は登録の有無。`c.rank(x)` は登録値の順位、`c.encode(a)` は順位の列。未登録値を変換すると `std::out_of_range`。
- 比較は狭義弱順序。照会で比較関数を `const` から呼び出せることが必要です。比較上同値な複数の異なるオブジェクトがあれば、どれが代表になるかは未規定。座標間の実距離は保存しない。

~~~cpp
#include "daily/algorithm/CoordinateCompression.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{40,10,40,20};
    CoordinateCompression c(a);
    assert((c.encode(a)==std::vector<std::size_t>{2,0,2,1}));
    assert(c.lower(15)==1 && c.upper(40)==3 && c.values()[1]==20);
}
~~~

## 計算量

入力数 $N$、異なる値の数 $K$。構築はソートと重複除去で $O(N\log N)$。順位・境界・存在判定は二分探索で $O(\log K)$、長さ $M$ の列の変換は $O(M\log K)$。
$N\leq 1$ の構築と、$K\leq 1$ の各照会は定数時間。$K=1$ の列の変換には $$O(M)$$ 時間がかかる。空辞書では `lower`・`upper` は $0$、`contains` は偽で、`rank` や空でない列の `encode` は `std::out_of_range`。
`values()[i]` での逆引きは $O(1)$。辞書は構築時に確保した $O(N)$ の領域を保持しうる。

## 検証

3 種類の値からなる長さ 0〜8 の全列について、昇順・降順の集合との順位・境界・逆引きを照合した。
