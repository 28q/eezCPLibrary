---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_01.cpp
    title: tests/sequence_text2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordEditsAndPagination.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordEditsAndPagination.hpp
  bundledCode: "#line 2 \"daily/string/WordEditsAndPagination.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordEditsAndPagination.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Remove adjacent ab or ba for their respective nonnegative rewards.\n\
    // Other bytes separate independent blocks.\ninline std::uint64_t opposite_pair_erase_gain(std::string_view\
    \ s, char a, char b,\n                                               std::uint64_t\
    \ ab, std::uint64_t ba) {\n    if (a == b) throw std::invalid_argument(\"two different\
    \ symbols required\");\n    if (ab < ba) { std::swap(ab, ba); std::swap(a, b);\
    \ }\n    std::size_t left = 0, right = 0;\n    std::uint64_t ans = 0;\n    auto\
    \ add = [&](std::size_t n, std::uint64_t value) {\n        if (value && n > (std::numeric_limits<std::uint64_t>::max()\
    \ - ans) / value)\n            throw std::overflow_error(\"pair score\");\n  \
    \      ans += n * value;\n    };\n    for (char c : s) {\n        if (c == a)\
    \ ++left;\n        else if (c == b && left) { --left; add(1,ab); }\n        else\
    \ if (c == b) ++right;\n        else { add(std::min(left, right),ba); left = right\
    \ = 0; }\n    }\n    add(std::min(left, right),ba);\n    return ans;\n}\n\n//\
    \ Lexicographically smallest index sequence spelling t with at most one mismatch.\n\
    inline std::optional<std::vector<std::size_t>> one_mismatch_subsequence_indices(\n\
    \        std::string_view s, std::string_view t) {\n    const auto m = t.size(),\
    \ n = s.size();\n    if (m > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ latest(m + 1, n), answer;\n    std::size_t j = m;\n    for (std::size_t i =\
    \ n; i && j;) { --i; if (s[i] == t[j-1]) latest[--j] = i; }\n    j = 0;\n    bool\
    \ used = false;\n    for (std::size_t i=0; i<n && j<m; ++i) {\n        if (s[i]\
    \ != t[j]) {\n            if (used || (j+1 < m && (latest[j+1] == n || latest[j+1]\
    \ <= i))) continue;\n            used = true;\n        }\n        ++j; answer.push_back(i);\n\
    \    }\n    if (j != m) return std::nullopt;\n    return answer;\n}\n\n// Split\
    \ nonempty content with <index/total> suffixes. All nonfinal pieces\n// have exactly\
    \ width bytes; the final piece has positive payload.\ninline std::optional<std::vector<std::string>>\
    \ split_numbered_message(\n        std::string_view s, std::size_t width) {\n\
    \    if (s.empty()) return std::vector<std::string>{};\n    const auto digits\
    \ = [](std::size_t x) { std::size_t d=1; while (x>=10) { x/=10; ++d; } return\
    \ d; };\n    std::size_t prev_d = 0, remain = s.size();\n    for (std::size_t\
    \ k=1; k<=s.size(); ++k) {\n        const auto d=digits(k);\n        if (width\
    \ <= 3+2*d) break;\n        if (prev_d != d) {\n            remain = s.size();\n\
    \            for (std::size_t i=1; i<k; ++i) remain -= std::min(remain, width-3-d-digits(i));\n\
    \            prev_d = d;\n        }\n        const auto available = width-3-2*d;\n\
    \        if (remain && remain <= available) {\n            std::vector<std::string>\
    \ result;\n            const auto denominator=std::to_string(k);\n           \
    \ std::size_t pos=0;\n            for (std::size_t i=1; i<=k; ++i) {\n       \
    \         auto suffix=\"<\"+std::to_string(i)+\"/\"+denominator+\">\";\n     \
    \           const auto take=std::min(s.size()-pos,width-suffix.size());\n    \
    \            result.push_back(std::string(s.substr(pos,take))+suffix); pos+=take;\n\
    \            }\n            return result;\n        }\n        remain -= std::min(remain,available);\n\
    \    }\n    return std::nullopt;\n}\n\n// Maximize number of mutually distinct\
    \ nonempty factors; return exclusive ends.\n// A separate resource error is never\
    \ reported as \"no partition\".\ninline std::vector<std::size_t> distinct_factor_partition(\n\
    \        std::string_view s, std::size_t max_length=22) {\n    if (s.size() >\
    \ max_length) throw std::length_error(\"distinct partition cap\");\n    std::vector<std::size_t>\
    \ ends, best;\n    std::vector<std::string_view> pieces;\n    auto dfs=[&](auto&&\
    \ self, std::size_t i)->void {\n        if (ends.size() + (s.size()-i) <= best.size())\
    \ return;\n        if (i == s.size()) { if (ends.size()>best.size()) best=ends;\
    \ return; }\n        for (auto j=i+1; j<=s.size(); ++j) {\n            auto p=s.substr(i,j-i);\n\
    \            if (std::find(pieces.begin(),pieces.end(),p)!=pieces.end()) continue;\n\
    \            pieces.push_back(p); ends.push_back(j); self(self,j);\n         \
    \   ends.pop_back(); pieces.pop_back();\n        }\n    };\n    dfs(dfs,0);\n\
    \    return best;\n}\n\n// Decode a digit sequence as a list of positive integers\
    \ in [1,bound].\ninline std::uint64_t bounded_decimal_partitions(std::string_view\
    \ s, std::uint64_t bound,\n                                               std::uint64_t\
    \ mod=1000000007) {\n    if (!mod) throw std::invalid_argument(\"positive modulus\
    \ required\");\n    for (char c:s) if(c<'0'||c>'9') throw std::invalid_argument(\"\
    decimal digits required\");\n    std::vector<std::uint64_t> count(s.size()+1);\n\
    \    count[0]=1%mod;\n    for (std::size_t i=0;i<s.size();++i) if(s[i]!='0' &&\
    \ count[i]) {\n        std::uint64_t x=0;\n        for(std::size_t j=i;j<s.size();++j)\
    \ {\n            const auto d=std::uint64_t(s[j]-'0');\n            if(d>bound\
    \ || x>(bound-d)/10) break;\n            x=10*x+d;\n            auto& dst=count[j+1];\n\
    \            dst=dst>=mod-count[i] ? dst-(mod-count[i]) : dst+count[i];\n    \
    \    }\n    }\n    return count.back();\n}\n\n// Greedily pack maximal word prefixes;\
    \ spread extra spaces leftmost first.\n// Last and single-word lines are left\
    \ aligned and padded to width bytes.\ninline std::vector<std::string> justify_packed_words(std::span<const\
    \ std::string> words, std::size_t width) {\n    for (const auto& w:words)\n  \
    \      if(w.empty() || w.size()>width || w.find(' ')!=std::string::npos)\n   \
    \         throw std::invalid_argument(\"expected nonempty fitting words without\
    \ spaces\");\n    std::vector<std::string> lines;\n    for(std::size_t i=0; i<words.size();)\
    \ {\n        std::size_t j=i+1, used=words[i].size();\n        while(j<words.size()\
    \ && used<width && words[j].size() <= width-used-1) {\n            used+=words[j].size()+1;\
    \ ++j;\n        }\n        const auto gaps=j-i-1, extra=width-used;\n        std::string\
    \ line;\n        line.reserve(width);\n        for(std::size_t k=i;k<j;++k) {\n\
    \            if(k>i) line.append(1+(j<words.size()?extra/gaps+(k-i<=extra%gaps):0),'\
    \ ');\n            line+=words[k];\n        }\n        line.append(width-line.size(),'\
    \ '); lines.push_back(std::move(line)); i=j;\n    }\n    return lines;\n}\n\n\
    // Push the next input byte or pop the stack to output; minimize unsigned byte\
    \ order.\ninline std::string lexicographic_stack_print(std::string_view s) {\n\
    \    std::vector<unsigned> suffix(s.size()+1,256);\n    for(std::size_t i=s.size();i--;)\
    \ suffix[i]=std::min(suffix[i+1],unsigned(static_cast<unsigned char>(s[i])));\n\
    \    std::string buffer, out;\n    for(std::size_t i=0;i<s.size();++i) {\n   \
    \     buffer.push_back(s[i]);\n        while(!buffer.empty() && static_cast<unsigned\
    \ char>(buffer.back())<=suffix[i+1]) {\n            out.push_back(buffer.back());\
    \ buffer.pop_back();\n        }\n    }\n    return out;\n}\n\n// One simultaneous\
    \ operation promotes any chosen lowercase ASCII letters by one\n// (z -> a). Return\
    \ lexicographically earliest indices and promoted positions.\nstruct CyclicPromotionSubsequence\
    \ { std::vector<std::size_t> indices, promoted; };\ninline std::optional<CyclicPromotionSubsequence>\
    \ cyclic_promotion_subsequence(std::string_view s,std::string_view t) {\n    for(auto\
    \ word:{s,t}) for(char c:word) if(c<'a'||c>'z') throw std::invalid_argument(\"\
    lowercase required\");\n    CyclicPromotionSubsequence plan;\n    std::size_t\
    \ j=0;\n    for(std::size_t i=0; i<s.size() && j<t.size(); ++i) {\n        if(s[i]!=t[j])\
    \ {\n            if(char('a'+(s[i]-'a'+1)%26)!=t[j]) continue;\n            plan.promoted.push_back(i);\n\
    \        }\n        plan.indices.push_back(i); ++j;\n    }\n    if(j!=t.size())\
    \ return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordEditsAndPagination.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordEditsAndPagination.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Remove adjacent ab or ba for their respective nonnegative rewards.\n\
    // Other bytes separate independent blocks.\ninline std::uint64_t opposite_pair_erase_gain(std::string_view\
    \ s, char a, char b,\n                                               std::uint64_t\
    \ ab, std::uint64_t ba) {\n    if (a == b) throw std::invalid_argument(\"two different\
    \ symbols required\");\n    if (ab < ba) { std::swap(ab, ba); std::swap(a, b);\
    \ }\n    std::size_t left = 0, right = 0;\n    std::uint64_t ans = 0;\n    auto\
    \ add = [&](std::size_t n, std::uint64_t value) {\n        if (value && n > (std::numeric_limits<std::uint64_t>::max()\
    \ - ans) / value)\n            throw std::overflow_error(\"pair score\");\n  \
    \      ans += n * value;\n    };\n    for (char c : s) {\n        if (c == a)\
    \ ++left;\n        else if (c == b && left) { --left; add(1,ab); }\n        else\
    \ if (c == b) ++right;\n        else { add(std::min(left, right),ba); left = right\
    \ = 0; }\n    }\n    add(std::min(left, right),ba);\n    return ans;\n}\n\n//\
    \ Lexicographically smallest index sequence spelling t with at most one mismatch.\n\
    inline std::optional<std::vector<std::size_t>> one_mismatch_subsequence_indices(\n\
    \        std::string_view s, std::string_view t) {\n    const auto m = t.size(),\
    \ n = s.size();\n    if (m > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ latest(m + 1, n), answer;\n    std::size_t j = m;\n    for (std::size_t i =\
    \ n; i && j;) { --i; if (s[i] == t[j-1]) latest[--j] = i; }\n    j = 0;\n    bool\
    \ used = false;\n    for (std::size_t i=0; i<n && j<m; ++i) {\n        if (s[i]\
    \ != t[j]) {\n            if (used || (j+1 < m && (latest[j+1] == n || latest[j+1]\
    \ <= i))) continue;\n            used = true;\n        }\n        ++j; answer.push_back(i);\n\
    \    }\n    if (j != m) return std::nullopt;\n    return answer;\n}\n\n// Split\
    \ nonempty content with <index/total> suffixes. All nonfinal pieces\n// have exactly\
    \ width bytes; the final piece has positive payload.\ninline std::optional<std::vector<std::string>>\
    \ split_numbered_message(\n        std::string_view s, std::size_t width) {\n\
    \    if (s.empty()) return std::vector<std::string>{};\n    const auto digits\
    \ = [](std::size_t x) { std::size_t d=1; while (x>=10) { x/=10; ++d; } return\
    \ d; };\n    std::size_t prev_d = 0, remain = s.size();\n    for (std::size_t\
    \ k=1; k<=s.size(); ++k) {\n        const auto d=digits(k);\n        if (width\
    \ <= 3+2*d) break;\n        if (prev_d != d) {\n            remain = s.size();\n\
    \            for (std::size_t i=1; i<k; ++i) remain -= std::min(remain, width-3-d-digits(i));\n\
    \            prev_d = d;\n        }\n        const auto available = width-3-2*d;\n\
    \        if (remain && remain <= available) {\n            std::vector<std::string>\
    \ result;\n            const auto denominator=std::to_string(k);\n           \
    \ std::size_t pos=0;\n            for (std::size_t i=1; i<=k; ++i) {\n       \
    \         auto suffix=\"<\"+std::to_string(i)+\"/\"+denominator+\">\";\n     \
    \           const auto take=std::min(s.size()-pos,width-suffix.size());\n    \
    \            result.push_back(std::string(s.substr(pos,take))+suffix); pos+=take;\n\
    \            }\n            return result;\n        }\n        remain -= std::min(remain,available);\n\
    \    }\n    return std::nullopt;\n}\n\n// Maximize number of mutually distinct\
    \ nonempty factors; return exclusive ends.\n// A separate resource error is never\
    \ reported as \"no partition\".\ninline std::vector<std::size_t> distinct_factor_partition(\n\
    \        std::string_view s, std::size_t max_length=22) {\n    if (s.size() >\
    \ max_length) throw std::length_error(\"distinct partition cap\");\n    std::vector<std::size_t>\
    \ ends, best;\n    std::vector<std::string_view> pieces;\n    auto dfs=[&](auto&&\
    \ self, std::size_t i)->void {\n        if (ends.size() + (s.size()-i) <= best.size())\
    \ return;\n        if (i == s.size()) { if (ends.size()>best.size()) best=ends;\
    \ return; }\n        for (auto j=i+1; j<=s.size(); ++j) {\n            auto p=s.substr(i,j-i);\n\
    \            if (std::find(pieces.begin(),pieces.end(),p)!=pieces.end()) continue;\n\
    \            pieces.push_back(p); ends.push_back(j); self(self,j);\n         \
    \   ends.pop_back(); pieces.pop_back();\n        }\n    };\n    dfs(dfs,0);\n\
    \    return best;\n}\n\n// Decode a digit sequence as a list of positive integers\
    \ in [1,bound].\ninline std::uint64_t bounded_decimal_partitions(std::string_view\
    \ s, std::uint64_t bound,\n                                               std::uint64_t\
    \ mod=1000000007) {\n    if (!mod) throw std::invalid_argument(\"positive modulus\
    \ required\");\n    for (char c:s) if(c<'0'||c>'9') throw std::invalid_argument(\"\
    decimal digits required\");\n    std::vector<std::uint64_t> count(s.size()+1);\n\
    \    count[0]=1%mod;\n    for (std::size_t i=0;i<s.size();++i) if(s[i]!='0' &&\
    \ count[i]) {\n        std::uint64_t x=0;\n        for(std::size_t j=i;j<s.size();++j)\
    \ {\n            const auto d=std::uint64_t(s[j]-'0');\n            if(d>bound\
    \ || x>(bound-d)/10) break;\n            x=10*x+d;\n            auto& dst=count[j+1];\n\
    \            dst=dst>=mod-count[i] ? dst-(mod-count[i]) : dst+count[i];\n    \
    \    }\n    }\n    return count.back();\n}\n\n// Greedily pack maximal word prefixes;\
    \ spread extra spaces leftmost first.\n// Last and single-word lines are left\
    \ aligned and padded to width bytes.\ninline std::vector<std::string> justify_packed_words(std::span<const\
    \ std::string> words, std::size_t width) {\n    for (const auto& w:words)\n  \
    \      if(w.empty() || w.size()>width || w.find(' ')!=std::string::npos)\n   \
    \         throw std::invalid_argument(\"expected nonempty fitting words without\
    \ spaces\");\n    std::vector<std::string> lines;\n    for(std::size_t i=0; i<words.size();)\
    \ {\n        std::size_t j=i+1, used=words[i].size();\n        while(j<words.size()\
    \ && used<width && words[j].size() <= width-used-1) {\n            used+=words[j].size()+1;\
    \ ++j;\n        }\n        const auto gaps=j-i-1, extra=width-used;\n        std::string\
    \ line;\n        line.reserve(width);\n        for(std::size_t k=i;k<j;++k) {\n\
    \            if(k>i) line.append(1+(j<words.size()?extra/gaps+(k-i<=extra%gaps):0),'\
    \ ');\n            line+=words[k];\n        }\n        line.append(width-line.size(),'\
    \ '); lines.push_back(std::move(line)); i=j;\n    }\n    return lines;\n}\n\n\
    // Push the next input byte or pop the stack to output; minimize unsigned byte\
    \ order.\ninline std::string lexicographic_stack_print(std::string_view s) {\n\
    \    std::vector<unsigned> suffix(s.size()+1,256);\n    for(std::size_t i=s.size();i--;)\
    \ suffix[i]=std::min(suffix[i+1],unsigned(static_cast<unsigned char>(s[i])));\n\
    \    std::string buffer, out;\n    for(std::size_t i=0;i<s.size();++i) {\n   \
    \     buffer.push_back(s[i]);\n        while(!buffer.empty() && static_cast<unsigned\
    \ char>(buffer.back())<=suffix[i+1]) {\n            out.push_back(buffer.back());\
    \ buffer.pop_back();\n        }\n    }\n    return out;\n}\n\n// One simultaneous\
    \ operation promotes any chosen lowercase ASCII letters by one\n// (z -> a). Return\
    \ lexicographically earliest indices and promoted positions.\nstruct CyclicPromotionSubsequence\
    \ { std::vector<std::size_t> indices, promoted; };\ninline std::optional<CyclicPromotionSubsequence>\
    \ cyclic_promotion_subsequence(std::string_view s,std::string_view t) {\n    for(auto\
    \ word:{s,t}) for(char c:word) if(c<'a'||c>'z') throw std::invalid_argument(\"\
    lowercase required\");\n    CyclicPromotionSubsequence plan;\n    std::size_t\
    \ j=0;\n    for(std::size_t i=0; i<s.size() && j<t.size(); ++i) {\n        if(s[i]!=t[j])\
    \ {\n            if(char('a'+(s[i]-'a'+1)%26)!=t[j]) continue;\n            plan.promoted.push_back(i);\n\
    \        }\n        plan.indices.push_back(i); ++j;\n    }\n    if(j!=t.size())\
    \ return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordEditsAndPagination.hpp
  requiredBy:
  - tests/sequence_text2_01.cpp
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordEditsAndPagination.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u96A3\u63A5\u524A\u9664\u30FB\u90E8\u5206\u5217\u30FB\
  \u5206\u5272\u3068\u6574\u5F62"
---

各操作は独立した固定規則です。名前空間は `eez::daily`。特記のない $N,M$ は入力のバイト長です。

<a id="text-opposite-pair-reward"></a>

## 隣接部分 ab・ba の削除による最大重み和

バイト列と相異なる2文字、向き別の非負報酬に対し、隣接する指定対を消して得る最大報酬を求める。

- **API:** `opposite_pair_erase_gain(s,a,b,ab,ba)`。報酬は uint64_t。2文字が等しければ invalid_argument、真の和が表現できなければ overflow_error。
- **根拠:** 他の文字は障壁になる。各ブロックの総ペア数は両文字数の小さい方。高得点の向きだけを左から貪欲に対応させれば、その順序で作れる互いに素な対の最大数を達成する。余りは低得点の向きで回収できる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-one-mismatch-index-witness"></a>

## 1文字まで違ってよい部分列の辞書順最小添字

元列と目標列に対し、選んだ部分列と目標の不一致が高々1か所になる辞書順最小の添字列を求める。

- **API:** `one_mismatch_subsequence_indices(s,t)`。戻り値は optional。空の目標には空の添字列を返す。最小化するのは綴りではなく添字列。
- **根拠:** 目標の各接尾辞を完全一致で置ける最も右の開始位置を逆走査で求める。左から、一致する位置は即採用し、不一致は残りを右側に完全一致で置ける場合にだけ採用する。最初の可能な位置を採っても後続の候補は減らない。
- **計算量:** $O(N+M)$ 時間、$O(M)$ 空間。

<a id="text-numbered-message-split"></a>

## 各区間末尾に番号を付加する長さ制限付き最小分割数

文字列と最大バイト長が与えられる。各分割区間の末尾にその1始まり番号 i と総区間数 k からなる `<i/k>` を付加し、合計長が上限以内になる最少個数の分割を求める。

- **API:** `split_numbered_message(s,width)`。番号形式は <i/k>。各通の本文は非空、最後以外は幅ちょうど。空入力は0通。UTF-8もバイト単位で扱う。
- **根拠:** 総数を小さい順に試す。総数の桁数が一定なら旧通の容量は変わらず、末尾の1通だけ加算する。桁上がりのときだけ既存通を数え直す。容量は桁境界で下がりうるため全域の二分探索は使わない。
- **計算量:** $O(N\log(N+2))$ 時間、出力以外は $O(\log(N+2))$ 空間。

<a id="text-distinct-factor-cut"></a>

## 互いに異なる非空部分文字列への最大分割数

1本のバイト列に対し、互いに異なる非空の連続片へ分けられる最大個数と、その分割を求める。

- **API:** `distinct_factor_partition(s,max_length=22)`。返すのは各区間の排他的右端。空入力は空の列。長さ上限を超えると length_error、不可能とは区別する。
- **根拠:** 次の切断点を全探索し、既に使った内容を再使用しない。現在の片数と残りの文字数を足しても既知解以下なら、その枝は最適値を改善しない。
- **計算量:** $O(N^2 2^N)$ 時間、$O(N)$ 補助空間。

<a id="text-bounded-decimal-cut-count"></a>

## 整数上限以下の正整数に十進数字列を分割する方法数

数字列と整数上限に対し、先頭ゼロなしの正整数だけに分割する方法数を指定法で求める。

- **API:** `bounded_decimal_partitions(s,bound,mod=1000000007)`。bound は uint64_t、法は正の uint64_t。空入力は空分割1通り、法1なら0。数字以外や法0は invalid_argument。
- **根拠:** 各区切りから次の数を1桁ずつ伸ばし、上限以内の終端へ分割数を加える。0で始まる区間は作らない。積を計算する前に上限を調べ、法が最大値の場合も加算のオーバーフローを避ける。
- **計算量:** $O(ND)$ 時間、$O(N)$ 空間。$D$ は上限の十進桁数。

<a id="text-greedy-text-justification"></a>

## 単語を最長行に詰めて両端揃えする

語列と行幅に対し、各行に最大個数の語を詰め、余った空白を均等に配した表示行を求める。

- **API:** `justify_packed_words(words,width)`。語は空でなくASCII空白を含まず、指定バイト幅以内とする。条件外は invalid_argument。最終行や単語1個の行は左寄せ。
- **根拠:** 各行の終端は1空白ずつ仮置きして入る最後の語で決まる。複数語の非最終行では残りを隙間数で割り、余りを左から1個ずつ配る。二乗ペナルティを最適化する折返しとは別の規則。
- **計算量:** $O(N+L)$ 時間、出力を含め $O(L)$ 空間。$N$ は全入力バイト数、$L$ は出力バイト数。

<a id="text-one-stack-print-minimum"></a>

## 単一スタックによる全要素出力の辞書順最小列

入力列の先頭をスタックへ追加するか、スタックの末尾から1要素を出力する。全要素を出力する操作列のうち、出力が辞書順最小のものを求める。

- **API:** `lexicographic_stack_print(s)`。符号なしバイト順で比較する。同じ記号を区別する必要はない。
- **根拠:** 未読部分の最小文字を後方走査で用意。頂上がその最小値以下なら今出して損をせず、頂上の方が大きければ未読最小文字を先に出す方が厳密に小さい。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-parallel-cyclic-promotion-embedding"></a>

## 選択した英小文字を一段進めて目標部分列を含む可否

2本の英小文字列に対し、元列の選んだ位置を同時に1文字進めた後で目標を部分列にできるか求める。

- **API:** `cyclic_promotion_subsequence(s,t)`。z の次は a。任意個の位置をそれぞれ高々1段だけ進める。結果の indices は0始まり、promoted はその部分列。英小文字以外は invalid_argument。
- **根拠:** 位置ごとに元の文字またはその次が使え、どの位置を進めても他には影響しない。次の目標文字に適合する最初の位置を選ぶことで残りに最大の接尾辞を残す。
- **計算量:** $O(N+M)$ 時間、出力以外は $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordEditsAndPagination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(opposite_pair_erase_gain("abba",'a','b',5,2)==7);
    assert(one_mismatch_subsequence_indices("cbad","bd")->front()==0);
    assert(split_numbered_message("abcdef",8)->at(1)=="def<2/2>");
    assert(distinct_factor_partition("aaaa").size()==2);
    assert(bounded_decimal_partitions("121",12)==2);
    std::vector<std::string> w{"ab","c","d"};
    assert(justify_packed_words(w,4).front()=="ab c");
    assert(lexicographic_stack_print("cba")=="abc");
    auto plan=cyclic_promotion_subsequence("zc","ad");
    assert(plan && plan->promoted.size()==2);
}
~~~
