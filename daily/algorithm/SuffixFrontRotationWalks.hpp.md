---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_suffix_front_rotation_walks.cpp
    title: tests/daily_suffix_front_rotation_walks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixFrontRotationWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixFrontRotationWalks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SuffixFrontRotationWalks.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixFrontRotationWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixFrontRotationWalks.hpp.html\n\
    #pragma once\n#include \"../string/PrefixFunction.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\nclass SuffixFrontRotationWalks {\n    using U=std::uint64_t;\n\
    \    std::size_t n_, other_=0, smallest_=0;\n    bool same_=false;\n    static\
    \ U add(U a,U b,U m) { return a>=m-b ? a-(m-b) : a+b; } // a,b < m\n    static\
    \ U mul(U a,U b,U m) {\n        if (!b || a<=std::numeric_limits<U>::max()/b)\
    \ return a*b%m;\n        U c=0;\n        while(b){if(b&1)c=add(c,a,m);a=add(a,a,m);b>>=1;}return\
    \ c;\n    }\npublic:\n    // Only equality is used. Matches are indexed offsets,\
    \ including duplicates under periodicity.\n    template<class P,class Q>\n   \
    \ SuffixFrontRotationWalks(const P& p,const Q& q) : n_(p.size()) {\n        if(n_!=q.size())return;\n\
    \        if(n_==0){same_=true;return;}\n        const auto pi=eez::daily::prefix_function(q);\n\
    \        std::size_t k=0;\n        auto feed=[&](std::size_t i) {\n          \
    \  while(k && !(p[i]==q[k]))k=pi[k-1];\n            if(p[i]==q[k])++k;\n     \
    \       if(k<n_)return false;\n            k=pi[k-1];return true;\n        };\n\
    \        // Stream P followed by its first N-1 elements, avoiding 2*N arithmetic.\n\
    \        for(std::size_t i=0;i<n_;++i)if(feed(i))same_=true;\n        for(std::size_t\
    \ i=0;i<n_-1;++i)if(feed(i)){\n            ++other_;smallest_=n_-1-i; // right\
    \ shift = N minus the starting index\n        }\n    }\n    std::size_t matching_offsets()\
    \ const { return other_+same_; } // empty pair has one identity offset\n    //\
    \ 0 denotes the empty shortest sequence; a positive value is the single suffix\
    \ length to move.\n    std::optional<std::size_t> shortest_suffix() const {\n\
    \        if(same_)return 0;\n        if(other_)return smallest_;\n        return\
    \ std::nullopt;\n    }\n    bool reachable_exactly(U k) const {\n        if(!k)return\
    \ same_;\n        if(n_<=1)return false;\n        if(n_==2)return (k&1) ? other_!=0\
    \ : same_;\n        return k==1 ? other_!=0 : matching_offsets()!=0;\n    }\n\
    \    // Count ordered sequences of suffix lengths, not distinct intermediate words;\
    \ mod may be composite.\n    U ways_exactly(U k,U mod=1000000007) const {\n  \
    \      if(!mod)throw std::invalid_argument(\"rotation walk modulus must be positive\"\
    );\n        if(mod==1 || !reachable_exactly(k))return 0;\n        if(k==0 || n_==2)return\
    \ 1;\n        const U z=(n_-1)%mod;\n        // B[k] is the count per given nonzero\
    \ offset. For even k:\n        // B[k+2] = (N-1)^2 B[k] + (N-2). Iterate the affine\
    \ map by squaring.\n        U scale=mul(z,z,mod), offset=(n_-2)%mod, b=0;\n  \
    \      for(U r=k/2;r;r>>=1){\n            if(r&1)b=add(mul(scale,b,mod),offset,mod);\n\
    \            offset=add(mul(scale,offset,mod),offset,mod);\n            scale=mul(scale,scale,mod);\n\
    \        }\n        if(k&1)b=add(mul(z,b,mod),1,mod);\n        U answer=mul(matching_offsets()%mod,b,mod);\n\
    \        // At offset zero the per-offset count satisfies A[k]-B[k]=(-1)^k.\n\
    \        if(same_)answer=add(answer,(k&1)?mod-1:1,mod);\n        return answer;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/algorithm/SuffixFrontRotationWalks.hpp
  requiredBy:
  - tests/daily_suffix_front_rotation_walks.cpp
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SuffixFrontRotationWalks.hpp
layout: document
title: "\u63A5\u5C3E\u8F9E\u3092\u5148\u982D\u306B\u79FB\u3059\u64CD\u4F5C\u3067\u3061\
  \u3087\u3046\u3069 K \u624B\u5F8C\u306B\u76EE\u6A19\u5217\u3092\u5F97\u308B\u901A\
  \u308A\u6570"
---

## 問題

列 $P,Q$ と非負整数 $K$ が与えられる。長さ $N$ の列から、長さ $1$ 以上 $N-1$ 以下の接尾辞を切り取って先頭に移す。ちょうど $K$ 回で $P$ を $Q$ にできるかと、そのような**接尾辞の長さの列**の個数を法 $m$ で求める。

例えば `ababab` は、長さ 2 の接尾辞でも長さ 4 の接尾辞でも、1 手で元の列に戻る。途中や最後の列が同じでも選んだ長さが違えば別の手順である。`abcd` から `cdab` へは 2 手では $(1,1),(3,3)$ の 2 通り。

## API

- `SuffixFrontRotationWalks w(P,Q)`：定数時間で添字アクセスと等値比較ができる列を受け取る。構築後に元の列を保持しない。
- `w.matching_offsets()`：$P$ の右回転のうち $Q$ と一致するずらし幅の個数。空列同士は恒等の 1 個と数える。
- `w.shortest_suffix()`：到達不能なら `nullopt`、$P=Q$ なら 0（操作なし）。それ以外で可能なら、1 手解のうち最小の接尾辞長を返す。
- `w.reachable_exactly(K)`：ちょうど $K$ 手で到達できるか。個数の剰余が 0 であることは到達不能を意味しない。
- `w.ways_exactly(K,m=1000000007)`：長さ $K$ の操作列の個数を $m$ で割った余り。$K,m$ は `uint64_t`、$m$ は正整数。$m=1$ なら常に 0、$m=0$ は `invalid_argument`。素数性や $N$ との互いに素性は不要。

長さが異なる場合は常に到達不能。$K=0$ は恒等のみ。$N=0,1$ では 1 回も操作できない。$N=2$ なら毎回 1 つしか選択肢がなく、偶奇で結果が決まる。$N\ge3$ なら 2 手以上で任意のずらし幅に到達できる。異なる始点・終点のどちらでもない中継点を選べるためである。以後も任意の手数で可能。

~~~cpp
#include "daily/algorithm/SuffixFrontRotationWalks.hpp"
#include <cassert>
#include <string>
int main() {
    eez::daily::SuffixFrontRotationWalks w(std::string("ababab"),std::string("ababab"));
    assert(w.matching_offsets()==3 && w.shortest_suffix()==0);
    assert(w.reachable_exactly(1));
    assert(w.ways_exactly(1)==2 && w.ways_exactly(1,2)==0);
}
~~~

## 計算方法

$P$ を 1 周と、さらに先頭から $N-1$ 要素だけ読んだ列に対して KMP で $Q$ を照合する。列を複製せずに一致するずらし幅の総数 $C$ と恒等回転の一致を記録する。同じ列が複数のずらし幅で現れても、それらは異なる終点である。

各ずらし幅からは、自身を除く全てのずらし幅へちょうど 1 種類の操作で移る。$N\ge3$ のとき、$k$ 手で恒等に戻る個数を $A_k$、固定した 1 個の非零のずらし幅に着く個数を $B_k$ とする。$A_0=1,B_0=0$ から、$A_{k+1}=(N-1)B_k$、$B_{k+1}=A_k+(N-2)B_k$。差を取ると $A_k-B_k=(-1)^k$ となる。従って偶数 $k$ で $B_{k+2}=(N-1)^2 B_k+(N-2)$。この一変数の漸化式を反復二乗でまとめ、最後に必要なら奇数の 1 手を加える。答えは $CB_K$ に、恒等回転が一致するときだけ $(-1)^K$ を加えたもの。法上の割り算を使わない。

構築は時間・一時領域 $O(N)$、構築後の保存領域は $O(1)$。照会は可否・最短が $O(1)$。個数は $K>1$ で $O(\log K)$ 回の剰余乗算、$K\le1$ は定数回。積が 64 ビットを超える場合だけ、1 回の剰余乗算を最大 64 回の倍加で行う。

[LeetCode 2851: String Transformation](https://leetcode.com/problems/string-transformation/) の操作。文字列に限らず、整数列などの等値比較できる列にも使える。
