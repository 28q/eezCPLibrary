---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_pythagorean_triples.cpp
    title: tests/daily_pythagorean_triples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PythagoreanTriples.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <optional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct PythagoreanTriple { std::uint64_t a,b,c; };\nenum class PythagoreanBound\
    \ { hypotenuse,perimeter };\nenum class PythagoreanMode { primitive,all };\n\n\
    namespace pythagorean_detail {\nusing U=std::uint64_t;\n\n// Input preserves the\
    \ Berggren orientation: a odd, b even.\ninline std::optional<PythagoreanTriple>\
    \ child(PythagoreanTriple p,int branch,U limit) {\n    const auto [a,b,c]=p;\n\
    \    const U room=(limit-c)/2;\n    const U x=branch==2?b:a;\n    const U y=branch==0?c-b:branch==1?b:c-a;\n\
    \    const U z=branch==1?c:0;\n    if (x>room||y>room-x||z>room-x-y) return std::nullopt;\n\
    \    const U sum=x+y+z,next_c=c+2*sum;\n    if (branch==0) return PythagoreanTriple{a+2*(c-b),b+2*sum,next_c};\n\
    \    if (branch==1) return PythagoreanTriple{a+2*(b+c),b+2*(a+c),next_c};\n  \
    \  return PythagoreanTriple{a+2*sum,b+2*(c-a),next_c};\n}\n\ninline U weight(PythagoreanTriple\
    \ p,PythagoreanBound bound,U limit) {\n    if (bound==PythagoreanBound::hypotenuse)\
    \ return p.c<=limit?p.c:0;\n    if (p.c>limit||p.a>limit-p.c||p.b>limit-p.c-p.a)\
    \ return 0;\n    return p.a+p.b+p.c;\n}\n\n} // namespace pythagorean_detail\n\
    \n// Calls visit(triple) with a <= b, no specified output order. False stops the\
    \ walk.\ntemplate<class Callback>\nbool for_each_pythagorean_triple(std::uint64_t\
    \ limit,PythagoreanBound bound,\n                                PythagoreanMode\
    \ mode,Callback&& visit) {\n    using U=std::uint64_t;\n    const PythagoreanTriple\
    \ root{3,4,5};\n    if (!pythagorean_detail::weight(root,bound,limit)) return\
    \ true;\n    std::vector<PythagoreanTriple> stack{root};\n    while (!stack.empty())\
    \ {\n        const auto p=stack.back();\n        stack.pop_back();\n        const\
    \ U w=pythagorean_detail::weight(p,bound,limit);\n        const auto a=std::min(p.a,p.b),b=std::max(p.a,p.b);\n\
    \        const U scales=mode==PythagoreanMode::primitive?1:limit/w;\n        for\
    \ (U k=1;k<=scales;++k)\n            if (!visit(PythagoreanTriple{a*k,b*k,p.c*k}))\
    \ return false;\n        for (int branch=2;branch>=0;--branch)\n            if\
    \ (const auto next=pythagorean_detail::child(p,branch,limit);\n              \
    \  next&&pythagorean_detail::weight(*next,bound,limit))\n                stack.push_back(*next);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstdint>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PythagoreanTriple { std::uint64_t\
    \ a,b,c; };\nenum class PythagoreanBound { hypotenuse,perimeter };\nenum class\
    \ PythagoreanMode { primitive,all };\n\nnamespace pythagorean_detail {\nusing\
    \ U=std::uint64_t;\n\n// Input preserves the Berggren orientation: a odd, b even.\n\
    inline std::optional<PythagoreanTriple> child(PythagoreanTriple p,int branch,U\
    \ limit) {\n    const auto [a,b,c]=p;\n    const U room=(limit-c)/2;\n    const\
    \ U x=branch==2?b:a;\n    const U y=branch==0?c-b:branch==1?b:c-a;\n    const\
    \ U z=branch==1?c:0;\n    if (x>room||y>room-x||z>room-x-y) return std::nullopt;\n\
    \    const U sum=x+y+z,next_c=c+2*sum;\n    if (branch==0) return PythagoreanTriple{a+2*(c-b),b+2*sum,next_c};\n\
    \    if (branch==1) return PythagoreanTriple{a+2*(b+c),b+2*(a+c),next_c};\n  \
    \  return PythagoreanTriple{a+2*sum,b+2*(c-a),next_c};\n}\n\ninline U weight(PythagoreanTriple\
    \ p,PythagoreanBound bound,U limit) {\n    if (bound==PythagoreanBound::hypotenuse)\
    \ return p.c<=limit?p.c:0;\n    if (p.c>limit||p.a>limit-p.c||p.b>limit-p.c-p.a)\
    \ return 0;\n    return p.a+p.b+p.c;\n}\n\n} // namespace pythagorean_detail\n\
    \n// Calls visit(triple) with a <= b, no specified output order. False stops the\
    \ walk.\ntemplate<class Callback>\nbool for_each_pythagorean_triple(std::uint64_t\
    \ limit,PythagoreanBound bound,\n                                PythagoreanMode\
    \ mode,Callback&& visit) {\n    using U=std::uint64_t;\n    const PythagoreanTriple\
    \ root{3,4,5};\n    if (!pythagorean_detail::weight(root,bound,limit)) return\
    \ true;\n    std::vector<PythagoreanTriple> stack{root};\n    while (!stack.empty())\
    \ {\n        const auto p=stack.back();\n        stack.pop_back();\n        const\
    \ U w=pythagorean_detail::weight(p,bound,limit);\n        const auto a=std::min(p.a,p.b),b=std::max(p.a,p.b);\n\
    \        const U scales=mode==PythagoreanMode::primitive?1:limit/w;\n        for\
    \ (U k=1;k<=scales;++k)\n            if (!visit(PythagoreanTriple{a*k,b*k,p.c*k}))\
    \ return false;\n        for (int branch=2;branch>=0;--branch)\n            if\
    \ (const auto next=pythagorean_detail::child(p,branch,limit);\n              \
    \  next&&pythagorean_detail::weight(*next,bound,limit))\n                stack.push_back(*next);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PythagoreanTriples.hpp
  requiredBy:
  - tests/daily_pythagorean_triples.cpp
  timestamp: '2026-12-19 04:46:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PythagoreanTriples.hpp
layout: document
title: "\u30D4\u30BF\u30B4\u30E9\u30B9\u6570\u306E\u5217\u6319"
---

## 問題

斜辺または周長の上限に対して、正整数の辺長を持つ直角三角形
\\((a,b,c)\\) を重複なく列挙する。原始ピタゴラス数だけを列挙することもできる。

## API

`for_each_pythagorean_triple(limit, bound, mode, visit)`:
上限は uint64_t。bound は PythagoreanBound::hypotenuse または
PythagoreanBound::perimeter。mode は PythagoreanMode::primitive または
PythagoreanMode::all。上限値そのものは含む。`primitive` は $\gcd(a,b,c)=1$ の組のみ、`all` は同じ形の整数倍も別の組として列挙する。

visit は a<=b に整えた PythagoreanTriple を 1 個ずつ受け取る。
戻り値が偽なら、その呼び出しを最後に直ちに打ち切って `false` を返す。該当する三角形が0件の場合も含め、完走時は `true`。
出力順は保証しない。斜辺や周長の大小順が必要なら呼び出し側で処理する。

## 計算量

出力件数を \\(T\\)、訪問した Berggren 木の最大深さを \\(H\\) として、
時間 \\(O(T+1)\\)、補助空間 \\(O(H+1)\\)（コールバック内の処理を除く）。

原始ピタゴラス数は \\((3,4,5)\\) を根とする Berggren の三分木に一度ずつ現れる。
三つの変換はいずれも斜辺と周長を増やすため、上限を超える子は部分木ごと省略できる。
非原始の三角形の列挙では、各原始三角形の正整数倍を追加する。
64 ビットの上限付近では子の値を作る前に、変換式の非負項が上限内かを確認する。

## 使用例

~~~cpp
#include "daily/math/PythagoreanTriples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    unsigned count=0;
    const auto complete=for_each_pythagorean_triple(
        30,PythagoreanBound::perimeter,PythagoreanMode::all,
        [&](PythagoreanTriple){++count;return true;});
    assert(complete&&count==3);
}
~~~
