---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_subset_product_bracketed_root.cpp
    title: tests/daily_subset_product_bracketed_root.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/ExactSubsetProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ExactSubsetProduct.hpp
  bundledCode: "#line 2 \"daily/dp/ExactSubsetProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/ExactSubsetProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct ExactSubsetProduct {\n    std::uint64_t\
    \ count=0;\n    std::optional<std::vector<std::size_t>> indices;\n};\n\ninline\
    \ ExactSubsetProduct exact_subset_product(std::span<const std::uint64_t> values,\n\
    \                                               std::uint64_t target) {\n    using\
    \ U=std::uint64_t;\n    if (values.size()>=std::numeric_limits<U>::digits)\n \
    \       throw std::length_error(\"subset product count can exceed uint64_t\");\n\
    \    if (!target) {\n        std::size_t nonzero=0, first_zero=values.size();\n\
    \        for (std::size_t i=0;i<values.size();++i) {\n            if (values[i])\
    \ ++nonzero;\n            else if (first_zero==values.size()) first_zero=i;\n\
    \        }\n        if (first_zero==values.size()) return {};\n        return\
    \ {(U{1}<<values.size())-(U{1}<<nonzero),std::vector<std::size_t>{first_zero}};\n\
    \    }\n    struct State { U count; U previous; std::size_t picked; };\n    std::map<U,State>\
    \ states;\n    states.emplace(1,State{1,0,0});\n    for (std::size_t i=0;i<values.size();++i)\
    \ {\n        const auto v=values[i];\n        if (!v||target%v) continue;\n  \
    \      if (v==1) {\n            for (auto& [product,state]:states) state.count*=2;\n\
    \            continue;\n        }\n        // Every new product is larger, so\
    \ descending traversal cannot use i twice.\n        for (auto it=states.end();it!=states.begin();)\
    \ {\n            --it;\n            const auto p=it->first;\n            if (p>target/v)\
    \ continue;\n            const auto next=p*v;\n            if (target%next) continue;\n\
    \            states.try_emplace(next,State{0,p,i}).first->second.count+=it->second.count;\n\
    \        }\n    }\n    const auto hit=states.find(target);\n    if (hit==states.end())\
    \ return {};\n    ExactSubsetProduct out{hit->second.count,std::vector<std::size_t>{}};\n\
    \    for (auto p=target;p!=1;) {\n        const auto& state=states.find(p)->second;\n\
    \        out.indices->push_back(state.picked);\n        p=state.previous;\n  \
    \  }\n    // Reverse the witness so that indices are in input order.\n    std::reverse(out.indices->begin(),out.indices->end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ExactSubsetProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/ExactSubsetProduct.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct ExactSubsetProduct {\n    std::uint64_t\
    \ count=0;\n    std::optional<std::vector<std::size_t>> indices;\n};\n\ninline\
    \ ExactSubsetProduct exact_subset_product(std::span<const std::uint64_t> values,\n\
    \                                               std::uint64_t target) {\n    using\
    \ U=std::uint64_t;\n    if (values.size()>=std::numeric_limits<U>::digits)\n \
    \       throw std::length_error(\"subset product count can exceed uint64_t\");\n\
    \    if (!target) {\n        std::size_t nonzero=0, first_zero=values.size();\n\
    \        for (std::size_t i=0;i<values.size();++i) {\n            if (values[i])\
    \ ++nonzero;\n            else if (first_zero==values.size()) first_zero=i;\n\
    \        }\n        if (first_zero==values.size()) return {};\n        return\
    \ {(U{1}<<values.size())-(U{1}<<nonzero),std::vector<std::size_t>{first_zero}};\n\
    \    }\n    struct State { U count; U previous; std::size_t picked; };\n    std::map<U,State>\
    \ states;\n    states.emplace(1,State{1,0,0});\n    for (std::size_t i=0;i<values.size();++i)\
    \ {\n        const auto v=values[i];\n        if (!v||target%v) continue;\n  \
    \      if (v==1) {\n            for (auto& [product,state]:states) state.count*=2;\n\
    \            continue;\n        }\n        // Every new product is larger, so\
    \ descending traversal cannot use i twice.\n        for (auto it=states.end();it!=states.begin();)\
    \ {\n            --it;\n            const auto p=it->first;\n            if (p>target/v)\
    \ continue;\n            const auto next=p*v;\n            if (target%next) continue;\n\
    \            states.try_emplace(next,State{0,p,i}).first->second.count+=it->second.count;\n\
    \        }\n    }\n    const auto hit=states.find(target);\n    if (hit==states.end())\
    \ return {};\n    ExactSubsetProduct out{hit->second.count,std::vector<std::size_t>{}};\n\
    \    for (auto p=target;p!=1;) {\n        const auto& state=states.find(p)->second;\n\
    \        out.indices->push_back(state.picked);\n        p=state.previous;\n  \
    \  }\n    // Reverse the witness so that indices are in input order.\n    std::reverse(out.indices->begin(),out.indices->end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/ExactSubsetProduct.hpp
  requiredBy:
  - tests/daily_subset_product_bracketed_root.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/ExactSubsetProduct.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u306E\u7A4D\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\
  \u500B\u6570"
---

## 問題

非負整数の列と目標値に対して、選んだ要素の積が目標値になる添字の部分集合を数え、存在する場合は一例を求める。

## API

`exact_subset_product(values, target)`: `std::span<const std::uint64_t>` と `std::uint64_t` の目標値を受け取る。`count` は剰余ではなく符号なし64ビットの正確な個数。
値が同じでも添字が違えば別の要素。`indices` は一例の0始まり昇順添字列で、解なしなら `std::nullopt`。空集合の積は1で、目標1のときは解の一例として空の添字列を返す。要素数は63以下（超過は `std::length_error`）。

目標が 0 なら少なくとも一つゼロを含む集合を数える。目標が正ならゼロは選べない。

## 計算量

$N$ を要素数、$D$ を正の目標値の約数で DP が訪れた状態数とする。
正の目標・非空の入力では時間 $O(ND\log D)$、出力込みの領域 $O(D+N)$。$D=1$ なら時間は $O(N)$。入力が空なら定数時間。ゼロ目標は走査 $O(N)$ で、補助領域・例の長さはいずれも定数。

正の目標に到達できる途中の積は必ずその約数。
約数をあらかじめ列挙・因数分解する必要はない。2以上の要素では上限以下と確認してから掛ける。更新先の積は増えるため、降順更新なら同じ要素は二度使われない。
1 では各状態の個数を倍増する。新しい状態を初めて作った遷移を保存して添字を復元する。
目標がゼロでは、全部分集合からゼロを含まない部分集合を引く。

## 使用例

~~~cpp
#include "daily/dp/ExactSubsetProduct.hpp"
#include <cassert>
int main() {
    const std::uint64_t values[]={2,3,6,1,0};
    const auto result=eez::daily::exact_subset_product(values,6);
    assert(result.count==4&&result.indices);
}
~~~
