---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_05.cpp
    title: tests/fixed_string_operations_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/KeypadDisplayOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeypadDisplayOperations.hpp
  bundledCode: "#line 2 \"daily/string/KeypadDisplayOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/KeypadDisplayOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct CapsTyping {std::uint64_t cost=0;std::vector<bool>\
    \ toggled;};\n// Each byte: optionally toggle Caps Lock first, then press its\
    \ letter with or without Shift.\ninline std::optional<CapsTyping> caps_shift_typing(std::string_view\
    \ s,std::uint64_t plain,std::uint64_t shift,std::uint64_t toggle){\n    using\
    \ U=std::uint64_t;using O=std::optional<U>;\n    auto plus=[](O a,U b)->O{if(!a||b>std::numeric_limits<U>::max()-*a)return\
    \ {};return *a+b;};\n    std::array<O,2>d{0,std::nullopt};std::vector<std::array<unsigned,2>>\
    \ parent(s.size());\n    for(std::size_t i=0;i<s.size();++i){char c=s[i];bool\
    \ upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))return std::nullopt;\n      \
    \  std::array<O,2>nd{};\n        for(unsigned v=0;v<2;v++)for(unsigned old=0;old<2;old++){\n\
    \            auto cost=plus(plus(d[old],v==old?0:toggle),v==unsigned(upper)?plain:shift);\n\
    \            if(cost&&(!nd[v]||*nd[v]>*cost)){nd[v]=cost;parent[i][v]=old;}\n\
    \        }\n        d=nd;\n    }\n    if(!d[0]&&!d[1])throw std::overflow_error(\"\
    caps cost\");\n    unsigned v=!d[0]||(d[1]&&*d[1]<*d[0]);\n    CapsTyping out{*d[v],std::vector<bool>(s.size())};\n\
    \    for(auto i=s.size();i--;){auto old=parent[i][v];out.toggled[i]=v!=old;v=old;}return\
    \ out;\n}\nstruct TapBinding {unsigned char byte;std::size_t key,taps;};\nstruct\
    \ TapLayout {std::size_t presses=0;std::vector<TapBinding> bindings;};\n// Any\
    \ distinct byte may occupy one slot on one of k symmetric keys. Slot d costs d\
    \ taps.\ninline std::optional<TapLayout> best_multitap_layout(std::string_view\
    \ s,std::size_t k){\n    if(!k&&!s.empty())return std::nullopt;\n    std::array<std::size_t,256>\
    \ count{};for(unsigned char c:s)++count[c];\n    std::array<unsigned,256> idx;std::iota(idx.begin(),idx.end(),0u);\n\
    \    std::sort(idx.begin(),idx.end(),[&](unsigned a,unsigned b){return count[a]!=count[b]?count[a]>count[b]:a<b;});\n\
    \    TapLayout out;for(std::size_t i=0;i<256&&count[idx[i]];i++){auto depth=i/k+1;\n\
    \        if(count[idx[i]]>(std::numeric_limits<std::size_t>::max()-out.presses)/depth)throw\
    \ std::overflow_error(\"tap count\");\n        out.bindings.push_back({static_cast<unsigned\
    \ char>(idx[i]),i%k,depth});out.presses+=count[idx[i]]*depth;\n    }return out;\n\
    }\n// Interpret raw 2..9 key presses under classic phone layouts, without pause\
    \ marks.\n// Every maximal identical-key run may be split into legal character\
    \ groups.\ninline std::optional<std::uint64_t> multitap_message_count(std::string_view\
    \ keys,std::uint64_t mod){\n    if(!mod)throw std::invalid_argument(\"zero modulus\"\
    );\n    std::array<std::uint64_t,5>d{};d[0]=1%mod;\n    for(std::size_t i=0;i<keys.size();++i){auto\
    \ c=keys[i];if(c<'2'||c>'9')return std::nullopt;\n        unsigned cap=(c=='7'||c=='9')?4:3;std::uint64_t\
    \ v=0;\n        for(unsigned l=1;l<=cap && l<=i+1 && keys[i+1-l]==c;++l){auto\
    \ b=d[(i+1-l)%5];v=(v>=mod-b)?v-(mod-b):v+b;}\n        d[(i+1)%5]=v;\n    }return\
    \ d[keys.size()%5];\n}\n// Bit order: a,b,c,d,e,f,g = top, upper-right, lower-right,\
    \ bottom, lower-left,\n// upper-left, middle, at bits 0..6 respectively. Only\
    \ OFF -> ON is allowed.\ninline std::optional<std::string> brighten_seven_segments(std::span<const\
    \ std::uint8_t> masks,std::size_t k,std::size_t cells=20'000'000){\n    constexpr\
    \ std::array<unsigned,10> digit{63,6,91,79,102,109,125,7,127,111};\n    auto n=masks.size(),lim=std::numeric_limits<std::size_t>::max();for(auto\
    \ v:masks)if(v>127)return std::nullopt;\n    if(k/7>n || (k/7==n&&k%7))return\
    \ std::nullopt;\n    if(k==lim||n==lim||(n+1)>cells/(k+1))throw std::length_error(\"\
    seven segment DP limit\");\n    std::vector<signed char> pick((n+1)*(k+1),-1);pick[n*(k+1)]=0;\n\
    \    for(auto i=n;i--;)for(int d=0;d<=9;d++){\n        const auto v=digit[std::size_t(d)];if(masks[i]&~v)continue;\n\
    \        auto cost=unsigned(std::popcount(v^masks[i]));\n        for(auto j=std::size_t(cost);j<=k;++j)if(pick[(i+1)*(k+1)+j-cost]>=0)pick[i*(k+1)+j]=static_cast<signed\
    \ char>(d);\n    }\n    if(pick[k]<0)return std::nullopt;\n    std::string out;\n\
    \    const auto stride=k+1;for(std::size_t i=0;i<n;i++){auto d=unsigned(pick[i*stride+k]);out+=char('0'+d);k-=std::popcount(digit[d]^masks[i]);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeypadDisplayOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/KeypadDisplayOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct CapsTyping {std::uint64_t cost=0;std::vector<bool>\
    \ toggled;};\n// Each byte: optionally toggle Caps Lock first, then press its\
    \ letter with or without Shift.\ninline std::optional<CapsTyping> caps_shift_typing(std::string_view\
    \ s,std::uint64_t plain,std::uint64_t shift,std::uint64_t toggle){\n    using\
    \ U=std::uint64_t;using O=std::optional<U>;\n    auto plus=[](O a,U b)->O{if(!a||b>std::numeric_limits<U>::max()-*a)return\
    \ {};return *a+b;};\n    std::array<O,2>d{0,std::nullopt};std::vector<std::array<unsigned,2>>\
    \ parent(s.size());\n    for(std::size_t i=0;i<s.size();++i){char c=s[i];bool\
    \ upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))return std::nullopt;\n      \
    \  std::array<O,2>nd{};\n        for(unsigned v=0;v<2;v++)for(unsigned old=0;old<2;old++){\n\
    \            auto cost=plus(plus(d[old],v==old?0:toggle),v==unsigned(upper)?plain:shift);\n\
    \            if(cost&&(!nd[v]||*nd[v]>*cost)){nd[v]=cost;parent[i][v]=old;}\n\
    \        }\n        d=nd;\n    }\n    if(!d[0]&&!d[1])throw std::overflow_error(\"\
    caps cost\");\n    unsigned v=!d[0]||(d[1]&&*d[1]<*d[0]);\n    CapsTyping out{*d[v],std::vector<bool>(s.size())};\n\
    \    for(auto i=s.size();i--;){auto old=parent[i][v];out.toggled[i]=v!=old;v=old;}return\
    \ out;\n}\nstruct TapBinding {unsigned char byte;std::size_t key,taps;};\nstruct\
    \ TapLayout {std::size_t presses=0;std::vector<TapBinding> bindings;};\n// Any\
    \ distinct byte may occupy one slot on one of k symmetric keys. Slot d costs d\
    \ taps.\ninline std::optional<TapLayout> best_multitap_layout(std::string_view\
    \ s,std::size_t k){\n    if(!k&&!s.empty())return std::nullopt;\n    std::array<std::size_t,256>\
    \ count{};for(unsigned char c:s)++count[c];\n    std::array<unsigned,256> idx;std::iota(idx.begin(),idx.end(),0u);\n\
    \    std::sort(idx.begin(),idx.end(),[&](unsigned a,unsigned b){return count[a]!=count[b]?count[a]>count[b]:a<b;});\n\
    \    TapLayout out;for(std::size_t i=0;i<256&&count[idx[i]];i++){auto depth=i/k+1;\n\
    \        if(count[idx[i]]>(std::numeric_limits<std::size_t>::max()-out.presses)/depth)throw\
    \ std::overflow_error(\"tap count\");\n        out.bindings.push_back({static_cast<unsigned\
    \ char>(idx[i]),i%k,depth});out.presses+=count[idx[i]]*depth;\n    }return out;\n\
    }\n// Interpret raw 2..9 key presses under classic phone layouts, without pause\
    \ marks.\n// Every maximal identical-key run may be split into legal character\
    \ groups.\ninline std::optional<std::uint64_t> multitap_message_count(std::string_view\
    \ keys,std::uint64_t mod){\n    if(!mod)throw std::invalid_argument(\"zero modulus\"\
    );\n    std::array<std::uint64_t,5>d{};d[0]=1%mod;\n    for(std::size_t i=0;i<keys.size();++i){auto\
    \ c=keys[i];if(c<'2'||c>'9')return std::nullopt;\n        unsigned cap=(c=='7'||c=='9')?4:3;std::uint64_t\
    \ v=0;\n        for(unsigned l=1;l<=cap && l<=i+1 && keys[i+1-l]==c;++l){auto\
    \ b=d[(i+1-l)%5];v=(v>=mod-b)?v-(mod-b):v+b;}\n        d[(i+1)%5]=v;\n    }return\
    \ d[keys.size()%5];\n}\n// Bit order: a,b,c,d,e,f,g = top, upper-right, lower-right,\
    \ bottom, lower-left,\n// upper-left, middle, at bits 0..6 respectively. Only\
    \ OFF -> ON is allowed.\ninline std::optional<std::string> brighten_seven_segments(std::span<const\
    \ std::uint8_t> masks,std::size_t k,std::size_t cells=20'000'000){\n    constexpr\
    \ std::array<unsigned,10> digit{63,6,91,79,102,109,125,7,127,111};\n    auto n=masks.size(),lim=std::numeric_limits<std::size_t>::max();for(auto\
    \ v:masks)if(v>127)return std::nullopt;\n    if(k/7>n || (k/7==n&&k%7))return\
    \ std::nullopt;\n    if(k==lim||n==lim||(n+1)>cells/(k+1))throw std::length_error(\"\
    seven segment DP limit\");\n    std::vector<signed char> pick((n+1)*(k+1),-1);pick[n*(k+1)]=0;\n\
    \    for(auto i=n;i--;)for(int d=0;d<=9;d++){\n        const auto v=digit[std::size_t(d)];if(masks[i]&~v)continue;\n\
    \        auto cost=unsigned(std::popcount(v^masks[i]));\n        for(auto j=std::size_t(cost);j<=k;++j)if(pick[(i+1)*(k+1)+j-cost]>=0)pick[i*(k+1)+j]=static_cast<signed\
    \ char>(d);\n    }\n    if(pick[k]<0)return std::nullopt;\n    std::string out;\n\
    \    const auto stride=k+1;for(std::size_t i=0;i<n;i++){auto d=unsigned(pick[i*stride+k]);out+=char('0'+d);k-=std::popcount(digit[d]^masks[i]);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/KeypadDisplayOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_05.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/KeypadDisplayOperations.hpp
layout: document
title: "\u30AD\u30FC\u914D\u5217\u30FB\u30ED\u30C3\u30AF\u30FB\u4E03\u30BB\u30B0\u306E\
  \u56FA\u5B9A\u5165\u529B\u64CD\u4F5C"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="caps-lock-or-shift-cost-typing"></a>

## Shift と CapsLock を使い分けて最小費用で打つ

英字列の各文字を通常または Shift 付きで入力し、任意で打鍵前に CapsLock を切り替える。初期オフからの最小費用を求める。

- **API:** `caps_shift_typing(P,plain,shift,toggle)`。各費用は非負の uint64_t。CapsTyping の cost と toggled を返す。英字以外は nullopt、最適値の桁あふれのみ overflow_error。
- **根拠:** 打鍵後のロック状態を2状態とする。一つの打鍵前に2回以上切り替える利点はないため、切替なし/1回だけを調べる。
- **計算量:** 時間 $O(N)$、復元領域 $O(N)$。

<a id="optimize-multitap-key-layout"></a>

## 同一枠の第 d 文字の取得費用 d の最適文字割当

K 個の同形な枠に文字を割り当てる。枠内の第 d 位置の文字を使用する費用を d とするとき、入力文字列 P の使用費用の総和を最小化する。

- **API:** `best_multitap_layout(P,K)`。TapLayout の presses と bindings。キー番号は0始まり、深さは1始まり。キー不足は nullopt、桁あふれは overflow_error。
- **根拠:** 深いスロットの高頻度文字と浅いスロットの低頻度文字を入れ替えると改善できる。頻度降順で浅いスロットに置く。
- **計算量:** $A=256$ として時間 $O(N+A\log A)$、領域 $O(A)$。

<a id="decode-unseparated-multitap-presses"></a>

## 同じ数字の長さ上限付き区間分割による復号数

2..9 のキー入力を同じ数字のグループに区切る。7 と 9 は最大4個、他は最大3個で1文字とする。復号文字列の数を求める。

- **API:** `multitap_message_count(keys,mod)`。不正キーは nullopt、法0は invalid_argument。空入力は1通り。合成数や UINT64_MAX も指定可能。
- **根拠:** 最後の文字を作るグループは同じ数字1..4個。それを除いた接頭辞の通り数を加える。最初に異なるグループ長が別々の文字に対応するので二重計数はない。
- **計算量:** 時間 $O(N)$、領域 $O(1)$。

<a id="seven-segment-add-exact-lights"></a>

## 七セグ表示にちょうど K 本点灯して最大化する

複数の七セグ表示で消えた区画を合計ちょうど K 本点灯し、全てを十進数字にする。辞書順最大の数字列を求める。

- **API:** `brighten_seven_segments(masks,K,cells=20000000)`。bit 0..6 は上、右上、右下、下、左下、左上、中央。不能・不正は nullopt。DP表上限超過は length_error。先頭0可。
- **根拠:** 元マスクを含む数字だけを各桁の候補にする。接尾辞で残り予算をちょうど使い切れる状態へ進む選択のうち最大の先頭数字を記録する。
- **計算量:** 正の予算で時間・領域 $O(NK)$。予算0では $O(N)$。

## 使用例

~~~cpp
#include "daily/string/KeypadDisplayOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::caps_shift_typing("AAA",1,5,2); assert(w && w->cost==5); }
    { auto w=eez::daily::best_multitap_layout("aaaabbc",2); assert(w && w->presses==8); }
    { assert(eez::daily::multitap_message_count("22233",1000)==8); }
    { std::array<std::uint8_t,1> a{6}; assert(eez::daily::brighten_seven_segments(a,1).value()=="7"); }
}
~~~
