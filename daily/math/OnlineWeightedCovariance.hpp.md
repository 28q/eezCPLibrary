---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_weighted_covariance.cpp
    title: tests/daily_online_weighted_covariance.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/OnlineWeightedCovariance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/OnlineWeightedCovariance.hpp
  bundledCode: "#line 2 \"daily/math/OnlineWeightedCovariance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/OnlineWeightedCovariance.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <optional>\n#include <utility>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nclass OnlineWeightedCovariance\
    \ {\n    using R=long double;\n\npublic:\n    struct Moments { R variance_x,variance_y,covariance;\
    \ };\n\nprivate:\n    R weight_=0,x_=0,y_=0,bias_=0;\n    Moments m_{0,0,0};\n\
    \n    static R scaled_difference(R a,R b,R scale) {\n        const R d=a-b;\n\
    \        return std::isfinite(d)?d*scale:a*scale-b*scale;\n    }\n    static bool\
    \ finite(Moments m) {\n        return std::isfinite(m.variance_x)&&std::isfinite(m.variance_y)&&std::isfinite(m.covariance);\n\
    \    }\n\npublic:\n    R total_weight() const noexcept { return weight_; }\n\n\
    \    std::optional<std::pair<R,R>> mean() const {\n        if (!weight_) return\
    \ std::nullopt;\n        return std::pair{x_,y_};\n    }\n\n    std::optional<Moments>\
    \ population() const {\n        if (!weight_) return std::nullopt;\n        return\
    \ m_;\n    }\n\n    // Reliability-weight estimate: divide central sums by W-sum(w_i^2)/W.\n\
    \    std::optional<Moments> reliability_unbiased() const {\n        if (!(bias_>0))\
    \ return std::nullopt;\n        const Moments out{m_.variance_x/bias_,m_.variance_y/bias_,m_.covariance/bias_};\n\
    \        if (!finite(out)) throw std::overflow_error(\"unbiased covariance overflow\"\
    );\n        return out;\n    }\n\n    std::optional<R> correlation() const {\n\
    \        if (!(m_.variance_x>0&&m_.variance_y>0)) return std::nullopt;\n     \
    \   return std::clamp((m_.covariance/std::sqrt(m_.variance_x))/std::sqrt(m_.variance_y),-1.L,1.L);\n\
    \    }\n\n    void add(R x,R y,R weight=1) {\n        if (!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid weighted observation\");\n\
    \        OnlineWeightedCovariance point;\n        point.weight_=weight;\n    \
    \    point.x_=x;\n        point.y_=y;\n        merge(point);\n    }\n\n    void\
    \ merge(const OnlineWeightedCovariance& other) {\n        if (!other.weight_)\
    \ return;\n        if (!weight_) { *this=other; return; }\n        const R total=weight_+other.weight_;\n\
    \        if (!std::isfinite(total)) throw std::overflow_error(\"covariance weight\
    \ sum overflow\");\n        const R a=weight_/total,b=other.weight_/total;\n \
    \       const R scale=std::sqrt(a)*std::sqrt(b);\n        const R dx=scaled_difference(other.x_,x_,scale),dy=scaled_difference(other.y_,y_,scale);\n\
    \        const Moments m{a*m_.variance_x+b*other.m_.variance_x+dx*dx,\n      \
    \                  a*m_.variance_y+b*other.m_.variance_y+dy*dy,\n            \
    \            a*m_.covariance+b*other.m_.covariance+dx*dy};\n        if (!finite(m))\
    \ throw std::overflow_error(\"covariance moments overflow\");\n        // Interpolate\
    \ from the heavier sample to preserve small interpolation parameters.\n      \
    \  const R x=a>=b?std::lerp(x_,other.x_,b):std::lerp(other.x_,x_,a);\n       \
    \ const R y=a>=b?std::lerp(y_,other.y_,b):std::lerp(other.y_,y_,a);\n        const\
    \ R bias=a*a*bias_+b*b*other.bias_+2*(a*b);\n        weight_=total;\n        x_=x;\n\
    \        y_=y;\n        bias_=bias;\n        m_=m;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/OnlineWeightedCovariance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/OnlineWeightedCovariance.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <optional>\n#include <utility>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nclass OnlineWeightedCovariance\
    \ {\n    using R=long double;\n\npublic:\n    struct Moments { R variance_x,variance_y,covariance;\
    \ };\n\nprivate:\n    R weight_=0,x_=0,y_=0,bias_=0;\n    Moments m_{0,0,0};\n\
    \n    static R scaled_difference(R a,R b,R scale) {\n        const R d=a-b;\n\
    \        return std::isfinite(d)?d*scale:a*scale-b*scale;\n    }\n    static bool\
    \ finite(Moments m) {\n        return std::isfinite(m.variance_x)&&std::isfinite(m.variance_y)&&std::isfinite(m.covariance);\n\
    \    }\n\npublic:\n    R total_weight() const noexcept { return weight_; }\n\n\
    \    std::optional<std::pair<R,R>> mean() const {\n        if (!weight_) return\
    \ std::nullopt;\n        return std::pair{x_,y_};\n    }\n\n    std::optional<Moments>\
    \ population() const {\n        if (!weight_) return std::nullopt;\n        return\
    \ m_;\n    }\n\n    // Reliability-weight estimate: divide central sums by W-sum(w_i^2)/W.\n\
    \    std::optional<Moments> reliability_unbiased() const {\n        if (!(bias_>0))\
    \ return std::nullopt;\n        const Moments out{m_.variance_x/bias_,m_.variance_y/bias_,m_.covariance/bias_};\n\
    \        if (!finite(out)) throw std::overflow_error(\"unbiased covariance overflow\"\
    );\n        return out;\n    }\n\n    std::optional<R> correlation() const {\n\
    \        if (!(m_.variance_x>0&&m_.variance_y>0)) return std::nullopt;\n     \
    \   return std::clamp((m_.covariance/std::sqrt(m_.variance_x))/std::sqrt(m_.variance_y),-1.L,1.L);\n\
    \    }\n\n    void add(R x,R y,R weight=1) {\n        if (!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid weighted observation\");\n\
    \        OnlineWeightedCovariance point;\n        point.weight_=weight;\n    \
    \    point.x_=x;\n        point.y_=y;\n        merge(point);\n    }\n\n    void\
    \ merge(const OnlineWeightedCovariance& other) {\n        if (!other.weight_)\
    \ return;\n        if (!weight_) { *this=other; return; }\n        const R total=weight_+other.weight_;\n\
    \        if (!std::isfinite(total)) throw std::overflow_error(\"covariance weight\
    \ sum overflow\");\n        const R a=weight_/total,b=other.weight_/total;\n \
    \       const R scale=std::sqrt(a)*std::sqrt(b);\n        const R dx=scaled_difference(other.x_,x_,scale),dy=scaled_difference(other.y_,y_,scale);\n\
    \        const Moments m{a*m_.variance_x+b*other.m_.variance_x+dx*dx,\n      \
    \                  a*m_.variance_y+b*other.m_.variance_y+dy*dy,\n            \
    \            a*m_.covariance+b*other.m_.covariance+dx*dy};\n        if (!finite(m))\
    \ throw std::overflow_error(\"covariance moments overflow\");\n        // Interpolate\
    \ from the heavier sample to preserve small interpolation parameters.\n      \
    \  const R x=a>=b?std::lerp(x_,other.x_,b):std::lerp(other.x_,x_,a);\n       \
    \ const R y=a>=b?std::lerp(y_,other.y_,b):std::lerp(other.y_,y_,a);\n        const\
    \ R bias=a*a*bias_+b*b*other.bias_+2*(a*b);\n        weight_=total;\n        x_=x;\n\
    \        y_=y;\n        bias_=bias;\n        m_=m;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/OnlineWeightedCovariance.hpp
  requiredBy:
  - tests/daily_online_weighted_covariance.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/OnlineWeightedCovariance.hpp
layout: document
title: "\u30AA\u30F3\u30E9\u30A4\u30F3\u91CD\u307F\u4ED8\u304D\u5171\u5206\u6563"
---

## 問題

非負の重みを持つ二変量観測が一つずつ与えられる。
観測を保存せず、重み付き平均、二つの分散、共分散、相関係数を求める。
別々に集計した観測群の結果をあとから結合できる。

## API

- `add(x,y,weight=1)`: 有限の観測と有限の非負重みを受け取る。ゼロ重みの観測は集計に加えないが、値と重みの検査は行う。
- `merge(other)`: 二群を連結した観測として集計を結合する。入力群が重なる場合はその分を重複して数える。
- `total_weight()` / `mean()` / `population()`: 総重み、平均、総重みで割った母分散・母共分散。
  最初の有効な観測の前に平均とモーメントを求めると std::nullopt。
- `reliability_unbiased()`: 観測ごとの信頼度重みの補正。中心和を
  \\(W-\sum_i w_i^2/W\\) で割る。補正の分母が正でなければ `std::nullopt`。補正結果が非有限の場合は `std::overflow_error`。
  頻度重みを複製回数と見なす \\(W-1\\) の補正とは異なる。
- `correlation()`: Pearson 相関係数。両分散が正の場合のみ値を返し、丸めで範囲を越えた結果は $[-1,1]$ に収める。

数値型は long double。不正な観測値・重みは std::invalid_argument。
結合時に総重みまたは分散・共分散が非有限になると `std::overflow_error`。失敗した追加・結合は元の集計を変えない。
丸め誤差はあり、極端に小さい補正が丸めで消える場合がある。

## 計算量

各操作は時間・補助空間ともに \\(O(1)\\)。
重みの比を \\(a,b\\) とすると、二群結合後の中心二次モーメントは
既存モーメントの重み付き和に \\(ab\\) 倍の平均差の積を加えたものになる。
信頼度の補正係数は \\(1-\sum_i(w_i/W)^2\\) の直接減算を避け、同じ結合時に再帰更新する。

## 使用例

~~~cpp
#include "daily/math/OnlineWeightedCovariance.hpp"
#include <cassert>
#include <cmath>
int main() {
    eez::daily::OnlineWeightedCovariance a,b;
    a.add(0,0);
    b.add(2,4);
    a.merge(b);
    const auto m=a.population();
    assert(m&&std::abs(m->variance_x-1)<1e-12L&&std::abs(m->covariance-2)<1e-12L);
}
~~~
