---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSupplierPackageWaste.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSupplierPackageWaste.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleSupplierPackageWaste.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSupplierPackageWaste.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace minimum_supplier_waste_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_supplier_waste_detail\n\
    inline std::optional<std::pair<std::size_t, std::uint64_t>>\nminimum_supplier_waste(std::span<const\
    \ std::uint32_t> packages,\n                       std::span<const std::vector<std::uint32_t>>\
    \ catalogs) {\n    using namespace minimum_supplier_waste_detail;\n\n    check(packages.size());\n\
    \    check(catalogs.size());\n    std::vector<std::uint32_t> a(packages.begin(),\
    \ packages.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U> pref{0};\n\
    \    for (U x : a)\n        pref.push_back(pref.back() + x);\n    std::optional<std::pair<std::size_t,\
    \ U>> best;\n    for (std::size_t i = 0; i < catalogs.size(); ++i) {\n       \
    \ auto boxes = catalogs[i];\n        check(boxes.size());\n        std::sort(boxes.begin(),\
    \ boxes.end());\n        U waste = 0;\n        std::size_t j = 0;\n        for\
    \ (U x : boxes) {\n            auto k = std::size_t(std::upper_bound(a.begin()\
    \ + j, a.end(), x) - a.begin());\n            waste += U(k - j) * x - (pref[k]\
    \ - pref[j]);\n            j = k;\n            if (j == a.size())\n          \
    \      break;\n        }\n        if (j == a.size() && (!best || waste < best->second))\n\
    \            best = std::pair{i, waste};\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSupplierPackageWaste.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSupplierPackageWaste.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace minimum_supplier_waste_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_supplier_waste_detail\n\
    inline std::optional<std::pair<std::size_t, std::uint64_t>>\nminimum_supplier_waste(std::span<const\
    \ std::uint32_t> packages,\n                       std::span<const std::vector<std::uint32_t>>\
    \ catalogs) {\n    using namespace minimum_supplier_waste_detail;\n\n    check(packages.size());\n\
    \    check(catalogs.size());\n    std::vector<std::uint32_t> a(packages.begin(),\
    \ packages.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U> pref{0};\n\
    \    for (U x : a)\n        pref.push_back(pref.back() + x);\n    std::optional<std::pair<std::size_t,\
    \ U>> best;\n    for (std::size_t i = 0; i < catalogs.size(); ++i) {\n       \
    \ auto boxes = catalogs[i];\n        check(boxes.size());\n        std::sort(boxes.begin(),\
    \ boxes.end());\n        U waste = 0;\n        std::size_t j = 0;\n        for\
    \ (U x : boxes) {\n            auto k = std::size_t(std::upper_bound(a.begin()\
    \ + j, a.end(), x) - a.begin());\n            waste += U(k - j) * x - (pref[k]\
    \ - pref[j]);\n            j = k;\n            if (j == a.size())\n          \
    \      break;\n        }\n        if (j == a.size() && (!best || waste < best->second))\n\
    \            best = std::pair{i, waste};\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleSupplierPackageWaste.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleSupplierPackageWaste.hpp
layout: document
title: "\u5019\u88DC\u306E\u5BB9\u91CF\u96C6\u5408\u304B\u3089\u4E00\u96C6\u5408\u3092\
  \u9078\u3076\u6700\u5C0F\u7A7A\u304D\u5BB9\u91CF\u5272\u5F53"
---

荷物はそれぞれ箱 1 個を必要とする。指定した一社だけの箱を使い、その会社の各サイズは何個でも使える。 総空き容量最小の仕入先番号と空き容量を返す。

## API

名前空間は `eez::daily`。`minimum_supplier_waste(packages,catalogs)`。同率なら元の最小番号。対応できる会社がなければ `nullopt`。空荷でも会社を一つ選ぶ。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SingleSupplierPackageWaste.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    std::vector<A> c{A{4,8},A{3,6}}; auto r=minimum_supplier_waste(A{2,5},c); assert(r && r->first==1 && r->second==2);
}
~~~

## 正当性と計算量

会社が固定なら荷物を収められる最小サイズを選ぶのが独立に最適。荷物を整列し累積和を作れば、ある箱サイズで新たに収まる荷物数と総荷量を二分探索でまとめて求められる。各社をこの方法で比較する。

荷物数 $N$、全社の箱サイズ総件数 $B$、会社数 $C$ として時間 $O(C+N\log N+B\log(B+N))$、追加空間 $O(N+B)$。 対数の引数は計算量表記では最低 2 とする。
