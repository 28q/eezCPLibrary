---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_thompson_regex.cpp
    title: tests/daily_thompson_regex.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ThompsonRegex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ThompsonRegex.hpp
  bundledCode: "#line 2 \"daily/string/ThompsonRegex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ThompsonRegex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass ThompsonRegex\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    enum class Kind { epsilon,byte,any,accept };\n    struct State { Kind kind;\
    \ Z x,y; unsigned char byte; };\n    struct Frag { Z first,last; };\n    std::vector<State>\
    \ states_;\n    Z start_=0,accept_=0;\n\n    Z state(Kind kind=Kind::epsilon,Z\
    \ x=none,Z y=none,unsigned char c=0) {\n        states_.push_back({kind,x,y,c});\n\
    \        return states_.size()-1;\n    }\n    template<class Visit>\n    bool\
    \ scan(std::string_view text,bool restart,Visit visit) const {\n        std::vector<unsigned\
    \ char> seen(states_.size());\n        std::vector<Z> active,next,work;\n    \
    \    auto add=[&](std::vector<Z>& dst,Z v) {\n            if (seen[v]) return;\n\
    \            seen[v]=1;\n            work.push_back(v);\n            while (!work.empty())\
    \ {\n                const auto i=work.back();\n                work.pop_back();\n\
    \                const auto s=states_[i];\n                if (s.kind!=Kind::epsilon)\
    \ {\n                    dst.push_back(i);\n                    continue;\n  \
    \              }\n                for (auto j:{s.x,s.y}) if (j!=none && !seen[j])\
    \ {\n                    seen[j]=1;\n                    work.push_back(j);\n\
    \                }\n            }\n        };\n        add(active,start_);\n \
    \       if (seen[accept_] && visit(Z{0})) return true;\n        for (Z i=0;i<text.size();++i)\
    \ {\n            const auto byte=static_cast<unsigned char>(text[i]);\n      \
    \      next.clear();\n            std::fill(seen.begin(),seen.end(),0);\n    \
    \        for (auto q:active) {\n                const auto s=states_[q];\n   \
    \             if (s.kind==Kind::any || (s.kind==Kind::byte && s.byte==byte)) add(next,s.x);\n\
    \            }\n            if (restart) add(next,start_);\n            active.swap(next);\n\
    \            if (seen[accept_] && visit(i+1)) return true;\n            if (active.empty())\
    \ break;\n        }\n        return false;\n    }\n\npublic:\n    explicit ThompsonRegex(std::string_view\
    \ pattern) {\n        std::vector<Frag> vals;\n        std::vector<char> ops;\n\
    \        bool have=false,quantified=false;\n        auto empty=[&]() { const auto\
    \ q=state(); vals.push_back({q,q}); };\n        auto invalid=[](){throw std::invalid_argument(\"\
    invalid Thompson regex\");};\n        auto reduce=[&]() {\n            if (vals.size()<2)\
    \ invalid();\n            const auto b=vals.back(); vals.pop_back();\n       \
    \     const auto a=vals.back(); vals.pop_back();\n            const auto op=ops.back();\
    \ ops.pop_back();\n            if (op=='&') { states_[a.last].x=b.first; vals.push_back({a.first,b.last});\
    \ }\n            else {\n                const auto s=state(Kind::epsilon,a.first,b.first),t=state();\n\
    \                states_[a.last].x=states_[b.last].x=t;\n                vals.push_back({s,t});\n\
    \            }\n        };\n        auto binary=[&](char op) {\n            while\
    \ (!ops.empty() && ops.back()!='(' && (op=='|' || ops.back()=='&')) reduce();\n\
    \            ops.push_back(op);\n        };\n        auto atom=[&](Kind kind,unsigned\
    \ char c) {\n            if (have) binary('&');\n            const auto end=state(),s=state(kind,end,none,c);\n\
    \            vals.push_back({s,end});\n            have=true; quantified=false;\n\
    \        };\n        for (Z i=0;i<pattern.size();++i) {\n            const auto\
    \ c=static_cast<unsigned char>(pattern[i]);\n            if (c=='\\\\') {\n  \
    \              if (++i==pattern.size()) invalid();\n                atom(Kind::byte,static_cast<unsigned\
    \ char>(pattern[i]));\n            } else if (c=='(') {\n                if (have)\
    \ binary('&');\n                ops.push_back('(');\n                have=false;\
    \ quantified=false;\n            } else if (c==')') {\n                if (!have)\
    \ empty();\n                while (!ops.empty() && ops.back()!='(') reduce();\n\
    \                if (ops.empty()) invalid();\n                ops.pop_back();\n\
    \                have=true; quantified=false;\n            } else if (c=='|')\
    \ {\n                if (!have) empty();\n                binary('|'); have=false;\
    \ quantified=false;\n            } else if (c=='*' || c=='+' || c=='?') {\n  \
    \              if (!have || quantified) invalid();\n                const auto\
    \ old=vals.back();\n                const auto t=state();\n                states_[old.last].x=t;\n\
    \                if (c!='?') states_[old.last].y=old.first;\n                const\
    \ auto s=c=='+'?old.first:state(Kind::epsilon,old.first,t);\n                vals.back()={s,t};\n\
    \                quantified=true;\n            } else atom(c=='.'?Kind::any:Kind::byte,c);\n\
    \        }\n        if (!have) empty();\n        while (!ops.empty()) {\n    \
    \        if (ops.back()=='(') invalid();\n            reduce();\n        }\n \
    \       if (vals.size()!=1) invalid();\n        start_=vals.back().first; accept_=vals.back().last;\n\
    \        states_[accept_].kind=Kind::accept;\n    }\n\n    bool full_match(std::string_view\
    \ text) const {\n        return scan(text,false,[&](Z end){return end==text.size();});\n\
    \    }\n    bool contains_match(std::string_view text) const {\n        return\
    \ scan(text,true,[](Z){return true;});\n    }\n    std::vector<Z> prefix_lengths(std::string_view\
    \ text) const {\n        std::vector<Z> out;\n        scan(text,false,[&](Z end){out.push_back(end);return\
    \ false;});\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ThompsonRegex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ThompsonRegex.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass ThompsonRegex\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    enum class Kind { epsilon,byte,any,accept };\n    struct State { Kind kind;\
    \ Z x,y; unsigned char byte; };\n    struct Frag { Z first,last; };\n    std::vector<State>\
    \ states_;\n    Z start_=0,accept_=0;\n\n    Z state(Kind kind=Kind::epsilon,Z\
    \ x=none,Z y=none,unsigned char c=0) {\n        states_.push_back({kind,x,y,c});\n\
    \        return states_.size()-1;\n    }\n    template<class Visit>\n    bool\
    \ scan(std::string_view text,bool restart,Visit visit) const {\n        std::vector<unsigned\
    \ char> seen(states_.size());\n        std::vector<Z> active,next,work;\n    \
    \    auto add=[&](std::vector<Z>& dst,Z v) {\n            if (seen[v]) return;\n\
    \            seen[v]=1;\n            work.push_back(v);\n            while (!work.empty())\
    \ {\n                const auto i=work.back();\n                work.pop_back();\n\
    \                const auto s=states_[i];\n                if (s.kind!=Kind::epsilon)\
    \ {\n                    dst.push_back(i);\n                    continue;\n  \
    \              }\n                for (auto j:{s.x,s.y}) if (j!=none && !seen[j])\
    \ {\n                    seen[j]=1;\n                    work.push_back(j);\n\
    \                }\n            }\n        };\n        add(active,start_);\n \
    \       if (seen[accept_] && visit(Z{0})) return true;\n        for (Z i=0;i<text.size();++i)\
    \ {\n            const auto byte=static_cast<unsigned char>(text[i]);\n      \
    \      next.clear();\n            std::fill(seen.begin(),seen.end(),0);\n    \
    \        for (auto q:active) {\n                const auto s=states_[q];\n   \
    \             if (s.kind==Kind::any || (s.kind==Kind::byte && s.byte==byte)) add(next,s.x);\n\
    \            }\n            if (restart) add(next,start_);\n            active.swap(next);\n\
    \            if (seen[accept_] && visit(i+1)) return true;\n            if (active.empty())\
    \ break;\n        }\n        return false;\n    }\n\npublic:\n    explicit ThompsonRegex(std::string_view\
    \ pattern) {\n        std::vector<Frag> vals;\n        std::vector<char> ops;\n\
    \        bool have=false,quantified=false;\n        auto empty=[&]() { const auto\
    \ q=state(); vals.push_back({q,q}); };\n        auto invalid=[](){throw std::invalid_argument(\"\
    invalid Thompson regex\");};\n        auto reduce=[&]() {\n            if (vals.size()<2)\
    \ invalid();\n            const auto b=vals.back(); vals.pop_back();\n       \
    \     const auto a=vals.back(); vals.pop_back();\n            const auto op=ops.back();\
    \ ops.pop_back();\n            if (op=='&') { states_[a.last].x=b.first; vals.push_back({a.first,b.last});\
    \ }\n            else {\n                const auto s=state(Kind::epsilon,a.first,b.first),t=state();\n\
    \                states_[a.last].x=states_[b.last].x=t;\n                vals.push_back({s,t});\n\
    \            }\n        };\n        auto binary=[&](char op) {\n            while\
    \ (!ops.empty() && ops.back()!='(' && (op=='|' || ops.back()=='&')) reduce();\n\
    \            ops.push_back(op);\n        };\n        auto atom=[&](Kind kind,unsigned\
    \ char c) {\n            if (have) binary('&');\n            const auto end=state(),s=state(kind,end,none,c);\n\
    \            vals.push_back({s,end});\n            have=true; quantified=false;\n\
    \        };\n        for (Z i=0;i<pattern.size();++i) {\n            const auto\
    \ c=static_cast<unsigned char>(pattern[i]);\n            if (c=='\\\\') {\n  \
    \              if (++i==pattern.size()) invalid();\n                atom(Kind::byte,static_cast<unsigned\
    \ char>(pattern[i]));\n            } else if (c=='(') {\n                if (have)\
    \ binary('&');\n                ops.push_back('(');\n                have=false;\
    \ quantified=false;\n            } else if (c==')') {\n                if (!have)\
    \ empty();\n                while (!ops.empty() && ops.back()!='(') reduce();\n\
    \                if (ops.empty()) invalid();\n                ops.pop_back();\n\
    \                have=true; quantified=false;\n            } else if (c=='|')\
    \ {\n                if (!have) empty();\n                binary('|'); have=false;\
    \ quantified=false;\n            } else if (c=='*' || c=='+' || c=='?') {\n  \
    \              if (!have || quantified) invalid();\n                const auto\
    \ old=vals.back();\n                const auto t=state();\n                states_[old.last].x=t;\n\
    \                if (c!='?') states_[old.last].y=old.first;\n                const\
    \ auto s=c=='+'?old.first:state(Kind::epsilon,old.first,t);\n                vals.back()={s,t};\n\
    \                quantified=true;\n            } else atom(c=='.'?Kind::any:Kind::byte,c);\n\
    \        }\n        if (!have) empty();\n        while (!ops.empty()) {\n    \
    \        if (ops.back()=='(') invalid();\n            reduce();\n        }\n \
    \       if (vals.size()!=1) invalid();\n        start_=vals.back().first; accept_=vals.back().last;\n\
    \        states_[accept_].kind=Kind::accept;\n    }\n\n    bool full_match(std::string_view\
    \ text) const {\n        return scan(text,false,[&](Z end){return end==text.size();});\n\
    \    }\n    bool contains_match(std::string_view text) const {\n        return\
    \ scan(text,true,[](Z){return true;});\n    }\n    std::vector<Z> prefix_lengths(std::string_view\
    \ text) const {\n        std::vector<Z> out;\n        scan(text,false,[&](Z end){out.push_back(end);return\
    \ false;});\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ThompsonRegex.hpp
  requiredBy:
  - tests/daily_thompson_regex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ThompsonRegex.hpp
layout: document
title: "\u30D0\u30C3\u30AF\u30C8\u30E9\u30C3\u30AF\u3057\u306A\u3044\u30D0\u30A4\u30C8\
  \u6B63\u898F\u8868\u73FE"
---

## 問題

バイト列の正規表現と本文が与えられる。本文全体、任意の接頭辞、または任意の連続部分列が受理されるかを求める。

## API

- `ThompsonRegex(pattern)`：連結、選択 `|`、括弧、直前の要素の反復 `*`（0回以上）、`+`（1回以上）、`?`（0回または1回）を扱う。優先順位は反復、連結、選択の順。
- `.` は改行やNULを含む任意の1バイト。入力・パターンとも `string_view` で受け取り、Unicodeの文字単位には分割しない。バックスラッシュは直後のバイトを文字どおり扱う。空式や空の選択肢は空列に一致する。
- ほかのバイトはリテラル。たとえば `[ab]`、`^a$` は文字クラス・アンカーとして解釈しない。後方参照・キャプチャも提供しない。対応しない括弧、末尾の単独バックスラッシュ、連続した反復記号などは `std::invalid_argument`。
- `full_match(text)`：全体一致。`contains_match(text)`：空を含む連続部分列への一致の有無。`prefix_lengths(text)`：一致する接頭辞のバイト長を昇順で返す。空式を受理する場合は0も含む（`contains_match` は本文を消費する前に真）。

~~~cpp
#include "daily/string/ThompsonRegex.hpp"
#include <cassert>
int main() {
    const eez::daily::ThompsonRegex re("(ab|c)+d?");
    assert(re.full_match("abcabd") && !re.full_match("xxab"));
    assert(re.contains_match("xxab") && re.prefix_lengths("abcx").size()==2);
}
~~~

## 計算量

パターン長 $P$ に対し、構築時間・領域は $O(P)$（空式は定数時間・領域）。本文長 $N$ の照会は、本文・式がともに非空なら時間 $O(NP)$。片方だけが空なら高々長い側に対して線形、両方空なら定数時間。出力を除く追加領域は $O(P)$（空式では定数）。

Thompson 構成で空遷移付き非決定性有限オートマトンに変換する。各入力位置で到達可能な状態をまとめて更新し、選択肢をバックトラックで個別に探索しない。
