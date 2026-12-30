---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_06.cpp
    title: tests/fixed_string_operations_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DictionarySpellingOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySpellingOperations.hpp
  bundledCode: "#line 2 \"daily/string/DictionarySpellingOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DictionarySpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #line 10 \"daily/string/AhoCorasick.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ LowercaseAlphabet {\n    int operator()(char c) const { return c >= 'a' && c\
    \ <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma > 0);\n \
    \   using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 17 \"daily/string/DictionarySpellingOperations.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct WordPiece {std::size_t word,begin,end;};\n\
    // Exact dictionary OCCURRENCES; overlaps permitted; spell every position of q.\n\
    inline std::optional<std::vector<WordPiece>> overlap_word_cover(std::span<const\
    \ std::string_view> words,std::string_view q){\n    for(auto s:words)if(s.empty())throw\
    \ std::invalid_argument(\"empty cover word\");\n    AhoCorasick<> ac(words);std::vector<WordPiece>\
    \ far(q.size());\n    ac.for_each_match(q,[&](std::size_t id,std::size_t l,std::size_t\
    \ r){if(r>far[l].end)far[l]={id,l,r};});\n    std::vector<WordPiece> out;\n  \
    \  for(std::size_t current=0,next=0;current<q.size();){WordPiece best{0,0,current};\n\
    \        while(next<=current){if(far[next].end>best.end)best=far[next];++next;}\n\
    \        if(best.end==current)return std::nullopt;\n        out.push_back(best);current=best.end;\n\
    \    }return out;\n}\n// Pieces may be any nonempty PREFIX of a dictionary word,\
    \ with no overlap.\ninline std::optional<std::vector<WordPiece>> dictionary_prefix_pieces(std::span<const\
    \ std::string_view> words,std::string_view q){\n    AhoCorasick<> ac(words);std::vector<std::size_t>\
    \ owner(ac.states()),depth(ac.states()),last(q.size());\n    for(std::size_t id=0;id<words.size();id++){int\
    \ v=0;for(char c:words[id]){\n        v=ac.advance(v,c);owner[v]=id;depth[v]=depth[ac.parent(v)]+1;}}\n\
    \    int v=0;for(std::size_t i=0;i<q.size();i++){v=ac.advance(v,q[i]);last[i]=std::size_t(v);}\n\
    \    std::vector<WordPiece> out;for(auto r=q.size();r;){auto u=last[r-1],d=depth[u];if(!d)return\
    \ std::nullopt;\n        out.push_back({owner[u],r-d,r});r-=d;}\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Choose strictly increasing column indices; for each chosen column\
    \ select any row.\ninline std::uint64_t column_word_spell_count(std::span<const\
    \ std::string_view> words,std::string_view q,std::uint64_t mod){\n    if(!mod)throw\
    \ std::invalid_argument(\"zero modulus\");\n    const auto n=words.empty()?0:words[0].size(),m=q.size();\n\
    \    for(auto s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\"\
    );\n    if(m>n)return 0;\n    auto add=[&](std::uint64_t a,std::uint64_t b){return\
    \ a>=mod-b?a-(mod-b):a+b;};\n    auto times=[&](std::uint64_t a,std::size_t b){std::uint64_t\
    \ x=0;while(b){if(b&1)x=add(x,a);a=add(a,a);b>>=1;}return x;};\n    std::vector<std::uint64_t>d(m+1);d[0]=1%mod;\n\
    \    for(std::size_t col=0;col<n;++col){std::array<std::size_t,256> cnt{};for(auto\
    \ w:words)++cnt[static_cast<unsigned char>(w[col])];\n        for(auto j=std::min(m,col+1);j;j--){auto\
    \ count=cnt[static_cast<unsigned char>(q[j-1])];d[j]=add(d[j],times(d[j-1],count));}}\n\
    \    return d[m];\n}\n// Delete same column indices from every row so the resulting\
    \ rows, in GIVEN order,\n// form a lexicographically nondecreasing list. Return\
    \ a minimum list of deleted columns.\ninline std::vector<std::size_t> lexicographic_column_erases(std::span<const\
    \ std::string_view> words){\n    if(words.empty())return {};\n    const auto n=words.front().size();for(auto\
    \ s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\");\n\
    \    std::vector<bool> strict(words.size()-1);std::vector<std::size_t> out;\n\
    \    for(std::size_t j=0;j<n;++j){bool bad=false;for(std::size_t i=0;i+1<words.size();++i){\n\
    \            if(!strict[i] && static_cast<unsigned char>(words[i][j])>static_cast<unsigned\
    \ char>(words[i+1][j]))bad=true;\n        }\n        if(bad){out.push_back(j);continue;}\n\
    \        for(std::size_t i=0;i+1<words.size();++i)if(words[i][j]!=words[i+1][j])strict[i]=true;\n\
    \    }return out;\n}\n// Start anywhere in the supplied dictionary and insert\
    \ one byte per step.\ninline std::vector<std::size_t> dictionary_insertion_chain(std::span<const\
    \ std::string_view> words){\n    std::vector<std::size_t> ids(words.size());for(std::size_t\
    \ i=0;i<ids.size();++i)ids[i]=i;\n    std::stable_sort(ids.begin(),ids.end(),[&](auto\
    \ a,auto b){return words[a].size()<words[b].size();});\n    struct Link {std::size_t\
    \ length=1;std::optional<std::size_t> parent;};\n    std::map<std::string_view,std::size_t>\
    \ best;std::vector<Link> dp(ids.size());\n    std::optional<std::size_t> last;\n\
    \    for(auto i:ids){const auto s=words[i];std::string cut;\n        for(std::size_t\
    \ j=0;j<s.size();j++){cut.assign(s.substr(0,j));cut.append(s.substr(j+1));auto\
    \ it=best.find(cut);\n            if(it!=best.end()&&dp[it->second].length+1>dp[i].length){dp[i]={dp[it->second].length+1,it->second};}}\n\
    \        if(!best.count(s))best[s]=i;\n        if(!last||dp[i].length>dp[*last].length)last=i;\n\
    \    }\n    std::vector<std::size_t> out;while(last){out.push_back(*last);last=dp[*last].parent;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySpellingOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DictionarySpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#include \"AhoCorasick.hpp\"\n\nnamespace eez::daily {\n\n\
    struct WordPiece {std::size_t word,begin,end;};\n// Exact dictionary OCCURRENCES;\
    \ overlaps permitted; spell every position of q.\ninline std::optional<std::vector<WordPiece>>\
    \ overlap_word_cover(std::span<const std::string_view> words,std::string_view\
    \ q){\n    for(auto s:words)if(s.empty())throw std::invalid_argument(\"empty cover\
    \ word\");\n    AhoCorasick<> ac(words);std::vector<WordPiece> far(q.size());\n\
    \    ac.for_each_match(q,[&](std::size_t id,std::size_t l,std::size_t r){if(r>far[l].end)far[l]={id,l,r};});\n\
    \    std::vector<WordPiece> out;\n    for(std::size_t current=0,next=0;current<q.size();){WordPiece\
    \ best{0,0,current};\n        while(next<=current){if(far[next].end>best.end)best=far[next];++next;}\n\
    \        if(best.end==current)return std::nullopt;\n        out.push_back(best);current=best.end;\n\
    \    }return out;\n}\n// Pieces may be any nonempty PREFIX of a dictionary word,\
    \ with no overlap.\ninline std::optional<std::vector<WordPiece>> dictionary_prefix_pieces(std::span<const\
    \ std::string_view> words,std::string_view q){\n    AhoCorasick<> ac(words);std::vector<std::size_t>\
    \ owner(ac.states()),depth(ac.states()),last(q.size());\n    for(std::size_t id=0;id<words.size();id++){int\
    \ v=0;for(char c:words[id]){\n        v=ac.advance(v,c);owner[v]=id;depth[v]=depth[ac.parent(v)]+1;}}\n\
    \    int v=0;for(std::size_t i=0;i<q.size();i++){v=ac.advance(v,q[i]);last[i]=std::size_t(v);}\n\
    \    std::vector<WordPiece> out;for(auto r=q.size();r;){auto u=last[r-1],d=depth[u];if(!d)return\
    \ std::nullopt;\n        out.push_back({owner[u],r-d,r});r-=d;}\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Choose strictly increasing column indices; for each chosen column\
    \ select any row.\ninline std::uint64_t column_word_spell_count(std::span<const\
    \ std::string_view> words,std::string_view q,std::uint64_t mod){\n    if(!mod)throw\
    \ std::invalid_argument(\"zero modulus\");\n    const auto n=words.empty()?0:words[0].size(),m=q.size();\n\
    \    for(auto s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\"\
    );\n    if(m>n)return 0;\n    auto add=[&](std::uint64_t a,std::uint64_t b){return\
    \ a>=mod-b?a-(mod-b):a+b;};\n    auto times=[&](std::uint64_t a,std::size_t b){std::uint64_t\
    \ x=0;while(b){if(b&1)x=add(x,a);a=add(a,a);b>>=1;}return x;};\n    std::vector<std::uint64_t>d(m+1);d[0]=1%mod;\n\
    \    for(std::size_t col=0;col<n;++col){std::array<std::size_t,256> cnt{};for(auto\
    \ w:words)++cnt[static_cast<unsigned char>(w[col])];\n        for(auto j=std::min(m,col+1);j;j--){auto\
    \ count=cnt[static_cast<unsigned char>(q[j-1])];d[j]=add(d[j],times(d[j-1],count));}}\n\
    \    return d[m];\n}\n// Delete same column indices from every row so the resulting\
    \ rows, in GIVEN order,\n// form a lexicographically nondecreasing list. Return\
    \ a minimum list of deleted columns.\ninline std::vector<std::size_t> lexicographic_column_erases(std::span<const\
    \ std::string_view> words){\n    if(words.empty())return {};\n    const auto n=words.front().size();for(auto\
    \ s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\");\n\
    \    std::vector<bool> strict(words.size()-1);std::vector<std::size_t> out;\n\
    \    for(std::size_t j=0;j<n;++j){bool bad=false;for(std::size_t i=0;i+1<words.size();++i){\n\
    \            if(!strict[i] && static_cast<unsigned char>(words[i][j])>static_cast<unsigned\
    \ char>(words[i+1][j]))bad=true;\n        }\n        if(bad){out.push_back(j);continue;}\n\
    \        for(std::size_t i=0;i+1<words.size();++i)if(words[i][j]!=words[i+1][j])strict[i]=true;\n\
    \    }return out;\n}\n// Start anywhere in the supplied dictionary and insert\
    \ one byte per step.\ninline std::vector<std::size_t> dictionary_insertion_chain(std::span<const\
    \ std::string_view> words){\n    std::vector<std::size_t> ids(words.size());for(std::size_t\
    \ i=0;i<ids.size();++i)ids[i]=i;\n    std::stable_sort(ids.begin(),ids.end(),[&](auto\
    \ a,auto b){return words[a].size()<words[b].size();});\n    struct Link {std::size_t\
    \ length=1;std::optional<std::size_t> parent;};\n    std::map<std::string_view,std::size_t>\
    \ best;std::vector<Link> dp(ids.size());\n    std::optional<std::size_t> last;\n\
    \    for(auto i:ids){const auto s=words[i];std::string cut;\n        for(std::size_t\
    \ j=0;j<s.size();j++){cut.assign(s.substr(0,j));cut.append(s.substr(j+1));auto\
    \ it=best.find(cut);\n            if(it!=best.end()&&dp[it->second].length+1>dp[i].length){dp[i]={dp[it->second].length+1,it->second};}}\n\
    \        if(!best.count(s))best[s]=i;\n        if(!last||dp[i].length>dp[*last].length)last=i;\n\
    \    }\n    std::vector<std::size_t> out;while(last){out.push_back(*last);last=dp[*last].parent;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/DictionarySpellingOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_06.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DictionarySpellingOperations.hpp
layout: document
title: "\u8F9E\u66F8\u306E\u63A5\u982D\u8F9E\u30FB\u51FA\u73FE\u30FB\u5217\u3092\u7528\
  \u3044\u305F\u7DB4\u308A"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="overlapping-dictionary-occurrence-cover"></a>

## 辞書文字列の出現区間による最小全点被覆数

目標 Q にそのまま出現する辞書語の区間を選び、全位置を最少個数で覆う。区間同士が重なってよい。

- **API:** `overlap_word_cover(words,Q)`。英小文字。WordPiece の word,begin,end が1つの出現。空の辞書語は不正、被覆不能は nullopt。
- **根拠:** Aho–Corasick で出現を列挙し、各開始位置では最も右まで届くものだけを残す。現在覆った接頭辞の次の文字を覆う選択のうち最も遠くまで進むものに交換しても損はない。
- **計算量:** 総辞書長 L、出現数 H、固定26文字で時間 $O(L+M+H)$、領域 $O(L+M)$。

<a id="append-dictionary-prefix-pieces"></a>

## 辞書文字列の非空接頭辞の連結による最小構成回数

各手で辞書語の空でない接頭辞を1つ追記する。目標 Q を作る最少手数を求める。

- **API:** `dictionary_prefix_pieces(words,Q)`。英小文字。WordPiece{word,begin,end} は Q の半開区間で、対応する語の先頭 end-begin 文字を使う。不能は nullopt。
- **根拠:** Aho–Corasick の現在状態はその位置で終わる最長の辞書接頭辞に対応する。右から最長片を取っても、元の分割の余った左の最後の片は接頭辞として切り詰められるため手数は増えない。
- **計算量:** 総辞書長 L、固定26文字で時間・領域 $O(L+M)$。

<a id="select-increasing-columns-to-spell"></a>

## 狭義増加な列添字と任意行の選択による目標文字列の構成数

同じ幅の複数語から、列番号を単調に増やして1列ずつ選ぶ。各列で好きな行の文字を1つ読み、Q になる選択数を求める。

- **API:** `column_word_spell_count(words,Q,mod)`。同一語の複数行も別選択。幅不一致・法0は invalid_argument。空語の打ち方は1通り。
- **根拠:** 各列の文字頻度を数え、その列を使わない遷移と、対応文字の頻度倍を加える遷移を行う。表を右から更新するので同一列を2度使用しない。
- **計算量:** 列数 C、行数 R。時間 $O(CR+CM\log(R+2))$、領域 $O(M+256)$。乗算は桁あふれを避けた倍加法。

<a id="delete-shared-columns-sort-rows"></a>

## 全行の同じ列を削り、行列順を辞書順にする

同じ長さの語列から列を共通に削除する。残った語が元の並びのまま辞書順非減少になる最少削除列を求める。

- **API:** `lexicographic_column_erases(words)`。各行それ自体が昇順である必要はない。幅不一致は invalid_argument。
- **根拠:** 隣接2行が既に保持した列で大小確定済みかを持つ。未確定のどれかを逆転させる今の列は削除必須。そうでない列を残しても、未確定の制約が減るだけで不利にはならない。
- **計算量:** 時間 $O(RC)$、出力以外の領域 $O(R)$。

<a id="dictionary-single-letter-insertion-chain"></a>

## 1文字挿入で辞書語をたどる最長鎖

辞書内の任意の語から始め、1文字挿入するたびに再び辞書内の語になる。最長の語列を求める。

- **API:** `dictionary_insertion_chain(words)`。空語を許し、重複語は同じ長さに留まる操作としては使えない。空辞書なら空列。
- **根拠:** 文字数で整列した DAG の最長路。後続語から1文字ずつ消して、それと完全一致する先行語があれば長さを更新する。
- **計算量:** 語数 T、最大長 W。比較コストを含め時間 $O(T(W+1)^2\log(T+2))$、一時領域 $O(T+W)$。

## 使用例

~~~cpp
#include "daily/string/DictionarySpellingOperations.hpp"
#include <cassert>
int main() {
    { std::array<std::string_view,2> a{"abc","bcd"}; auto w=eez::daily::overlap_word_cover(a,"abcd"); assert(w && w->size()==2); }
    { std::array<std::string_view,1> a{"abc"}; auto w=eez::daily::dictionary_prefix_pieces(a,"abab"); assert(w && w->size()==2); }
    { std::array<std::string_view,2> a{"aa","ab"}; assert(eez::daily::column_word_spell_count(a,"ab",101)==2); }
    { std::array<std::string_view,3> a{"ca","bb","ac"}; assert(eez::daily::lexicographic_column_erases(a).size()==1); }
    { std::array<std::string_view,4> a{"ab","z","a","cab"}; assert(eez::daily::dictionary_insertion_chain(a).size()==3); }
}
~~~
