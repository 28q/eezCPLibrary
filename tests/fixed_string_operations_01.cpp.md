---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/CaseAbbreviationPlan.hpp
    title: "\u5C0F\u6587\u5B57\u3092\u524A\u9664\u307E\u305F\u306F\u5927\u6587\u5B57\
      \u5316\u3057\u3066\u7565\u8A18\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/string/ChunkQueueRefill.hpp
    title: "\u5148\u982D\u3092\u56FA\u5B9A\u9577\u3060\u3051\u6368\u3066\u3001\u672B\
      \u5C3E\u306B\u540C\u3058\u9577\u3055\u3092\u8DB3\u3059"
  - icon: ':warning:'
    path: daily/string/EqualChunkNormalForm.hpp
    title: "\u540C\u5B57\u3092\u3061\u3087\u3046\u3069 K \u500B\u305A\u3064\u6D88\u3057\
      \u5C3D\u304F\u3059"
  - icon: ':warning:'
    path: daily/string/LeftmostWordCancellation.hpp
    title: "\u56FA\u5B9A\u8A9E\u306E\u5DE6\u7AEF\u51FA\u73FE\u3092\u7E70\u308A\u8FD4\
      \u3057\u6D88\u3059"
  - icon: ':warning:'
    path: daily/string/MinimumBlockErases.hpp
    title: "\u76EE\u6A19\u3092\u6B8B\u3059\u305F\u3081\u306E\u6700\u5C11\u533A\u9593\
      \u524A\u9664"
  - icon: ':warning:'
    path: daily/string/OptionalBackspaceKeys.hpp
    title: "\u5404\u5165\u529B\u6587\u5B57\u3092\u672B\u5C3E\u8FFD\u52A0\u304B\u672B\
      \u5C3E\u524A\u9664\u306B\u4F7F\u3046\u5217\u5909\u63DB\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/string/OrderedDeletionSubsequence.hpp
    title: "\u6307\u5B9A\u9806\u306B\u6D88\u3057\u3066\u90E8\u5206\u5217\u304C\u6B8B\
      \u308B\u6700\u7D42\u6642\u70B9\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/RunStretchPlan.hpp
    title: "\u6700\u5C0F\u540C\u5B57\u9023\u7D9A\u9577\u5236\u7D04\u4ED8\u304D\u6587\
      \u5B57\u8907\u88FD\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/string/SubsequenceGapRepair.hpp
    title: "\u76EE\u6A19\u306E 1 \u533A\u9593\u3092\u53D6\u308A\u9664\u3044\u3066\u90E8\
      \u5206\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/string/TandemPrefixDeletionPlan.hpp
    title: "\u63A5\u982D\u8F9E\u304C 2 \u56DE\u7D9A\u304F\u3068\u304D\u3060\u3051\u524D\
      \u534A\u3092\u6D88\u3059"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/RunStretchPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunStretchPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RunStretch { std::size_t\
    \ original_index, copies; };\n// Duplicate a byte of a run only when its current\
    \ length is at least threshold.\n// Indices refer to P, not to the expanding word.\
    \ A threshold of zero is valid.\ninline std::optional<std::vector<RunStretch>>\
    \ run_stretch_plan(\n        std::string_view p, std::string_view q, std::size_t\
    \ threshold = 2) {\n    std::vector<RunStretch> out;\n    std::size_t i = 0, j\
    \ = 0;\n    while (i < p.size() && j < q.size()) {\n        if (p[i] != q[j])\
    \ return std::nullopt;\n        auto a = i, b = j;\n        while (i < p.size()\
    \ && p[i] == p[a]) ++i;\n        while (j < q.size() && q[j] == q[b]) ++j;\n \
    \       const auto n = i-a, m = j-b;\n        if (m < n || (m > n && n < threshold))\
    \ return std::nullopt;\n        if (m > n) out.push_back({a, m-n});\n    }\n \
    \   if (i != p.size() || j != q.size()) return std::nullopt;\n    return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/string/OptionalBackspaceKeys.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/OptionalBackspaceKeys.hpp.html\n\
    #line 5 \"daily/string/OptionalBackspaceKeys.hpp\"\n#include <string>\n#line 7\
    \ \"daily/string/OptionalBackspaceKeys.hpp\"\n\nnamespace eez::daily {\n\n// Press\
    \ each key once, either typing its own byte ('T') or backspacing ('B').\n// A\
    \ backspace on an empty buffer is legal. Returns a minimum-backspace script.\n\
    inline std::optional<std::string> optional_backspace_keys(std::string_view p,\
    \ std::string_view q) {\n    std::string ops(p.size(),'T');\n    auto i = p.size(),\
    \ j = q.size();\n    while (j) {\n        if (!i) return std::nullopt;\n     \
    \   if (p[i-1] == q[j-1]) { --i; --j; }\n        else {\n            if (i < 2)\
    \ return std::nullopt;\n            ops[i-1] = 'B';\n            i -= 2;\n   \
    \     }\n    }\n    if (i % 2) ops[0] = 'B';\n    for (std::size_t end=i; end>=2;\
    \ end-=2) ops[end-1] = 'B';\n    return ops;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/CaseAbbreviationPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CaseAbbreviationPlan.hpp.html\n\
    #line 4 \"daily/string/CaseAbbreviationPlan.hpp\"\n#include <limits>\n#line 6\
    \ \"daily/string/CaseAbbreviationPlan.hpp\"\n#include <stdexcept>\n#line 10 \"\
    daily/string/CaseAbbreviationPlan.hpp\"\n\nnamespace eez::daily {\n\n// Lowercase\
    \ ASCII letters can be deleted or capitalized; uppercase are immutable.\n// One\
    \ character per original byte: '=' kept uppercase, '^' capitalized, '-' deleted.\n\
    inline std::optional<std::string> case_abbreviation_plan(\n        std::string_view\
    \ p, std::string_view q, std::size_t cell_limit = 20'000'000) {\n    auto upper=[](char\
    \ c){return 'A'<=c && c<='Z';};\n    auto lower=[](char c){return 'a'<=c && c<='z';};\n\
    \    for (auto c:p) if (!upper(c) && !lower(c)) return std::nullopt;\n    for\
    \ (auto c:q) if (!upper(c)) return std::nullopt;\n    if (q.size()>p.size()) return\
    \ std::nullopt;\n    if (p.size()==std::numeric_limits<std::size_t>::max()) throw\
    \ std::length_error(\"input length\");\n    const auto cols=q.size()+1;\n    if\
    \ ((p.size()+1)>cell_limit/cols) throw std::length_error(\"abbreviation cell limit\"\
    );\n    std::vector<char> from((p.size()+1)*cols);\n    from[0]='.';\n    for(std::size_t\
    \ i=0;i<p.size();++i) {\n        char c=p[i]; bool lo=lower(c);\n        for(std::size_t\
    \ j=0;j<cols;++j) if(from[i*cols+j]) {\n            if(lo) from[(i+1)*cols+j]='-';\n\
    \            if(j<q.size() && (lo? static_cast<char>(c-'a'+'A'):c)==q[j])\n  \
    \              from[(i+1)*cols+j+1]=lo?'^':'=';\n        }\n    }\n    if(!from.back())\
    \ return std::nullopt;\n    std::string ops(p.size(),'=');\n    auto j=q.size();\n\
    \    for(auto i=p.size();i;--i){\n        ops[i-1]=from[i*cols+j];\n        j-=ops[i-1]!='-';\n\
    \    }\n    return ops;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/TandemPrefixDeletionPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/TandemPrefixDeletionPlan.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #line 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 10 \"daily/string/TandemPrefixDeletionPlan.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TandemPrefixPlan { std::vector<std::size_t>\
    \ shortest, longest; };\n// Erase the first copy of any nonempty XX prefix. Cannot\
    \ erase the last byte.\ninline std::optional<TandemPrefixPlan> tandem_prefix_deletion_plan(\n\
    \        std::string_view p, std::string_view q, std::size_t max_length=8192)\
    \ {\n    if (!p.ends_with(q) || (q.empty() && !p.empty())) return std::nullopt;\n\
    \    if (p==q) return TandemPrefixPlan{};\n    if (p.size()>max_length) throw\
    \ std::length_error(\"tandem prefix length limit\");\n    const auto end=p.size()-q.size(),\
    \ inf=p.size();\n    std::vector<std::size_t> lo(end+1,inf), hi(end+1), a(end+1),\
    \ b(end+1);\n    lo[end]=0;\n    for(auto i=end;i--;) {\n        const auto s=p.substr(i);\n\
    \        const auto z=z_algorithm(s);\n        for(std::size_t d=1;d<=std::min(end-i,s.size()/2);++d)\
    \ {\n            if(z[d]<d || lo[i+d]==inf) continue;\n            if(1+lo[i+d]<lo[i])\
    \ { lo[i]=1+lo[i+d]; a[i]=d; }\n            if(1+hi[i+d]>hi[i]) { hi[i]=1+hi[i+d];\
    \ b[i]=d; }\n        }\n    }\n    if(lo[0]==inf) return std::nullopt;\n    TandemPrefixPlan\
    \ out;\n    for(std::size_t i=0;i<end;i+=a[i]) out.shortest.push_back(a[i]);\n\
    \    for(std::size_t i=0;i<end;i+=b[i]) out.longest.push_back(b[i]);\n    return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/ChunkQueueRefill.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ChunkQueueRefill.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 7 \"daily/string/ChunkQueueRefill.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Remove k front bytes and append any k bytes, preserving the length.\n// If positive\
    \ is true, require at least one round, including when P==Q.\ninline std::optional<std::size_t>\
    \ chunk_queue_refill(std::string_view p, std::string_view q,\n               \
    \                                      std::size_t k, bool positive=false) {\n\
    \    const auto n=p.size();\n    if (q.size()!=n || !k || k>n) return std::nullopt;\n\
    \    if (!positive && p==q) return 0;\n    const auto pi=prefix_function(q);\n\
    \    std::size_t l=0;\n    for(auto c:p) {\n        while (l && q[l]!=c) l=pi[l-1];\n\
    \        if(q[l]==c) ++l;\n        // A full match is possible only at the end\
    \ since P and Q have equal length.\n    }\n    if(l==n) l=pi[l-1];\n    for(;l;l=pi[l-1])\
    \ if((n-l)%k==0) return (n-l)/k;\n    return n/k + (n%k!=0);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/MinimumBlockErases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumBlockErases.hpp.html\n\
    #line 10 \"daily/string/MinimumBlockErases.hpp\"\n\nnamespace eez::daily {\n\n\
    // One operation erases any nonempty interval of the current word.\ninline std::optional<std::size_t>\
    \ minimum_block_erases(\n        std::string_view p, std::string_view q, std::size_t\
    \ cell_limit=50'000'000) {\n    if(q.size()>p.size()) return std::nullopt;\n \
    \   if(p==q) return 0;\n    if(q.empty()) return !p.empty();\n    if(p.size()>cell_limit/q.size())\
    \ throw std::length_error(\"block erase cell limit\");\n    const auto m=q.size(),\
    \ inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t> kept(m+1,inf),cut(m+1,inf);\n\
    \    kept[0]=0;\n    for(auto c:p) {\n        for(std::size_t j=m;;--j) {\n  \
    \          auto opened=kept[j]==inf ? inf : kept[j]+1;\n            cut[j]=std::min(cut[j],opened);\n\
    \            kept[j]=(j && q[j-1]==c) ? std::min(kept[j-1],cut[j-1]) : inf;\n\
    \            if(!j) break;\n        }\n    }\n    const auto cost=std::min(kept[m],cut[m]);\n\
    \    if(cost==inf) return std::nullopt;\n    return cost;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/string/SubsequenceGapRepair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceGapRepair.hpp.html\n\
    #line 5 \"daily/string/SubsequenceGapRepair.hpp\"\n#include <utility>\n#line 7\
    \ \"daily/string/SubsequenceGapRepair.hpp\"\n\nnamespace eez::daily {\n\n// Shortest\
    \ [l,r) in Q to discard so the rest is a subsequence of P; ties minimize l.\n\
    inline std::pair<std::size_t,std::size_t> subsequence_gap_repair(\n        std::string_view\
    \ p,std::string_view q) {\n    const auto m=q.size();\n    std::vector<std::size_t>\
    \ suffix(m+1);\n    suffix[m]=p.size();\n    auto j=m;\n    for(auto i=p.size();\
    \ j && i;) { --i; if(q[j-1]==p[i]) suffix[--j]=i; }\n    std::pair<std::size_t,std::size_t>\
    \ best{0,j};\n    std::size_t i=0;\n    for(std::size_t l=1;l<=m;++l) {\n    \
    \    while(i<p.size() && p[i]!=q[l-1]) ++i;\n        if(i==p.size()) break;\n\
    \        ++i;\n        if(j<l) j=l;\n        while(j<m && suffix[j]<i) ++j;\n\
    \        if(j-l<best.second-best.first) best={l,j};\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/string/OrderedDeletionSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/OrderedDeletionSubsequence.hpp.html\n\
    #line 5 \"daily/string/OrderedDeletionSubsequence.hpp\"\n#include <span>\n#line\
    \ 8 \"daily/string/OrderedDeletionSubsequence.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct OrderedDeletionResult {std::size_t cuts; std::vector<std::size_t> kept;};\n\
    // Erase positions in the specified order (original, 0-based, distinct); a prefix\
    \ is optional.\n// Return the largest number of erasures preserving Q as a subsequence,\
    \ plus surviving indices.\ninline std::optional<OrderedDeletionResult> ordered_deletion_subsequence(\n\
    \        std::string_view p,std::string_view q,std::span<const std::size_t> order)\
    \ {\n    std::vector<std::size_t> when(p.size(),order.size());\n    for(std::size_t\
    \ t=0;t<order.size();++t) {\n        const auto i=order[t];\n        if(i>=p.size()\
    \ || when[i]!=order.size()) return std::nullopt;\n        when[i]=t;\n    }\n\
    \    auto scan=[&](std::size_t t,std::vector<std::size_t>* keep) {\n        std::size_t\
    \ j=0;\n        for(std::size_t i=0;i<p.size() && j<q.size();++i)\n          \
    \  if(when[i]>=t && p[i]==q[j]) {\n                if(keep) keep->push_back(i);\n\
    \                ++j;\n            }\n        return j==q.size();\n    };\n  \
    \  if(!scan(0,nullptr)) return std::nullopt;\n    std::size_t lo=0,hi=order.size();\n\
    \    while(lo<hi) {\n        auto d=hi-lo,mid=lo+d/2+d%2;\n        if(scan(mid,nullptr))\
    \ lo=mid; else hi=mid-1;\n    }\n    OrderedDeletionResult out{lo,{}};\n    scan(lo,&out.kept);\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/EqualChunkNormalForm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/EqualChunkNormalForm.hpp.html\n\
    #line 9 \"daily/string/EqualChunkNormalForm.hpp\"\n\nnamespace eez::daily {\n\n\
    // Delete exactly k adjacent equal bytes until no such group remains.\ninline\
    \ std::string equal_chunk_normal_form(std::string_view p, std::size_t k) {\n \
    \   if(!k) throw std::invalid_argument(\"equal chunk length must be positive\"\
    );\n    std::vector<std::pair<char,std::size_t>> st;\n    for(auto c:p) {\n  \
    \      if(st.empty() || st.back().first!=c) st.emplace_back(c,0);\n        if(++st.back().second==k)\
    \ st.pop_back();\n    }\n    std::string out;\n    for(auto [c,count]:st) out.append(count,c);\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/LeftmostWordCancellation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/LeftmostWordCancellation.hpp.html\n\
    #line 9 \"daily/string/LeftmostWordCancellation.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct LeftmostWordResult { std::string remaining; std::size_t deletions=0;\
    \ };\n// Always erase the LEFTMOST occurrence of a single nonempty literal word.\n\
    inline LeftmostWordResult leftmost_word_cancellation(std::string_view p,std::string_view\
    \ word) {\n    if(word.empty()) throw std::invalid_argument(\"empty removal word\"\
    );\n    const auto pi=prefix_function(word);\n    std::vector<std::size_t> lens;\n\
    \    LeftmostWordResult ans;\n    for(auto c:p) {\n        auto j=lens.empty()?\
    \ 0 : lens.back();\n        while(j && word[j]!=c) j=pi[j-1];\n        if(word[j]==c)\
    \ ++j;\n        lens.push_back(j);\n        ans.remaining.push_back(c);\n    \
    \    if(j==word.size()) {\n            lens.resize(lens.size()-word.size());\n\
    \            ans.remaining.resize(ans.remaining.size()-word.size());\n       \
    \     ++ans.deletions;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 12 \"tests/fixed_string_operations_01.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#line 17 \"tests/fixed_string_operations_01.cpp\"\
    \n#include <queue>\n#include <set>\n\nusing namespace eez::daily;\nusing S=std::string;\n\
    using Z=std::size_t;\nusing VS=std::vector<S>;\nstd::vector<S> words(int hi, S\
    \ alpha=\"ab\"){\n    VS out{\"\"};\n    for(int n=0;n<hi;n++) { VS add; for(const\
    \ auto& s:out) if(s.size()==static_cast<Z>(n)) for(char c:alpha) add.push_back(s+c);\
    \ out.insert(out.end(),add.begin(),add.end());}\n    return out;\n}\nbool sub(const\
    \ S& q,const S& p){Z i=0;for(auto c:p) if(i<q.size() && q[i]==c)++i;return i==q.size();}\n\
    std::map<S,Z> intervals(const S& p){\n    std::map<S,Z> d{{p,0}}; std::queue<S>\
    \ todo;todo.push(p);\n    while(!todo.empty()) {auto s=todo.front();todo.pop();\
    \ for(Z i=0;i<s.size();i++)for(Z j=i+1;j<=s.size();j++){\n        auto t=s.substr(0,i)+s.substr(j);if(!d.count(t))\
    \ {d[t]=d.at(s)+1;todo.push(t);}\n    }}return d;\n}\nint main(){\n  Z comparisons=0;const\
    \ auto small=words(6);\n  for(auto& p:small){\n    auto cuts=intervals(p);\n \
    \   std::map<S,Z> keys;\n    for(unsigned mask=0;mask<(1u<<p.size());mask++){\n\
    \       S t;Z b=0;for(Z i=0;i<p.size();i++){if(mask&(1u<<i)){++b;if(!t.empty())t.pop_back();}else\
    \ t+=p[i];}\n       if(!keys.count(t)||b<keys[t])keys[t]=b;\n    }\n    for(auto&\
    \ q:small){\n       auto v=minimum_block_erases(p,q);assert(bool(v)==cuts.count(q));if(v)assert(*v==cuts[q]);++comparisons;\n\
    \       auto k=optional_backspace_keys(p,q);assert(bool(k)==keys.count(q));if(k){\n\
    \          S t;Z b=0;assert(k->size()==p.size());for(Z i=0;i<k->size();i++){if((*k)[i]=='T')t+=p[i];else{assert((*k)[i]=='B');if(!t.empty())t.pop_back();++b;}}\n\
    \          assert(t==q&&keys[q]==b);\n       }++comparisons;\n       auto gap=subsequence_gap_repair(p,q);std::pair<Z,Z>\
    \ best{0,q.size()};\n       for(Z i=0;i<=q.size();i++)for(Z j=i;j<=q.size();j++)\n\
    \          if(j-i<best.second-best.first && sub(q.substr(0,i)+q.substr(j),p))best={i,j};\n\
    \       assert(best==gap);++comparisons;\n       auto w=tandem_prefix_deletion_plan(p,q);std::set<Z>\
    \ ds;\n       auto dfs=[&](auto&& self,S s,Z n)->void{\n           if(s==q) ds.insert(n);\n\
    \           for(Z k=1;2*k<=s.size();k++)if(s.substr(0,k)==s.substr(k,k))self(self,s.substr(k),n+1);\n\
    \       };dfs(dfs,p,0);\n       assert(bool(w)==!ds.empty());if(w){assert(w->shortest.size()==*ds.begin()&&w->longest.size()==*ds.rbegin());\n\
    \          for(const auto& moves:{w->shortest,w->longest}){S s=p;for(auto d:moves){assert(d&&2*d<=s.size()&&s.substr(0,d)==s.substr(d,d));s.erase(0,d);}assert(s==q);}\n\
    \       }++comparisons;\n    }\n    for(Z k=0;k<=4;k++){\n       std::set<S> seen{p};std::queue<S>\
    \ todo;todo.push(p);\n       while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()>=6)continue;\n\
    \         for(Z i=0;i<s.size();++i){Z a=i,b=i+1;while(a&&s[a-1]==s[i])--a;while(b<s.size()&&s[b]==s[i])++b;\n\
    \          if(b-a<k)continue;\n          S t=s;t.insert(i,1,s[i]);if(seen.insert(t).second)todo.push(t);\n\
    \         }}\n       for(auto& q:small){auto w=run_stretch_plan(p,q,k);assert(bool(w)==seen.count(q));if(w){S\
    \ t=p;for(auto it=w->rbegin();it!=w->rend();++it)t.insert(it->original_index,it->copies,p[it->original_index]);assert(t==q);}++comparisons;}\n\
    \    }\n    for(Z k=1;k<=4;k++){\n       std::set<S> seen{p},ends;std::queue<S>\
    \ todo;todo.push(p);\n       while(!todo.empty()){\n         auto s=todo.front();todo.pop();bool\
    \ done=true;\n         for(Z i=0;i+k<=s.size();++i)if(s.substr(i,k)==S(k,s[i])){\n\
    \            auto t=s;t.erase(i,k);done=false;if(seen.insert(t).second)todo.push(t);}\n\
    \         if(done)ends.insert(s);\n       }assert(ends.size()==1&&equal_chunk_normal_form(p,k)==*ends.begin());++comparisons;\n\
    \    }\n    for(auto& pat:words(3))if(!pat.empty()){\n      S t=p;Z k=0;for(;;){auto\
    \ i=t.find(pat);if(i==S::npos)break;t.erase(i,pat.size());++k;}\n      auto w=leftmost_word_cancellation(p,pat);assert(w.remaining==t&&w.deletions==k);++comparisons;\n\
    \    }\n    if(p.size()<=5 && !p.empty())for(Z k=1;k<=p.size();++k){\n      VS\
    \ append;for(S a:words(static_cast<int>(k)))if(a.size()==k)append.push_back(a);\n\
    \      std::map<S,Z> d;std::queue<S> todo;for(const auto& a:append){auto t=p.substr(k)+a;if(d.emplace(t,1).second)todo.push(t);}\n\
    \      while(!todo.empty()){auto s=todo.front();todo.pop();for(auto& a:append){auto\
    \ t=s.substr(k)+a;if(d.emplace(t,d.at(s)+1).second)todo.push(t);}}\n      for(const\
    \ auto& [q,dist]:d){assert(chunk_queue_refill(p,q,k,true)==dist);assert(chunk_queue_refill(p,q,k)==(p==q?0:dist));comparisons+=2;}\n\
    \    }\n    if(p.size()<=4) {\n      std::vector<Z> order(p.size());std::iota(order.begin(),order.end(),Z{0});\n\
    \      do{for(Z r=0;r<=order.size();++r)for(const auto& q:words(3)){\n       \
    \ auto w=ordered_deletion_subsequence(p,q,std::span<const Z>(order).first(r));\n\
    \        assert(bool(w)==sub(q,p));if(w){Z last=0;\n          for(Z h=0;h<=r;h++){S\
    \ t;for(Z i=0;i<p.size();i++) if(std::find(order.begin(),order.begin()+h,i)==order.begin()+h)t+=p[i];if(sub(q,t))last=h;}\n\
    \          assert(w->cuts==last);S t;for(auto i:w->kept){assert(std::find(order.begin(),order.begin()+last,i)==order.begin()+last);t+=p.at(i);}assert(std::is_sorted(w->kept.begin(),w->kept.end())&&std::adjacent_find(w->kept.begin(),w->kept.end())==w->kept.end()&&t==q);\n\
    \        }++comparisons;\n      }}while(std::next_permutation(order.begin(),order.end()));\n\
    \    }\n  }\n  for(auto& p:words(5,\"abAB\")){\n    std::set<S> finals{\"\"};\n\
    \    for(auto c:p){std::set<S> next;for(auto&s:finals){if(c=='a'||c=='b'){next.insert(s);next.insert(s+char(c-'a'+'A'));}else\
    \ next.insert(s+c);}finals=std::move(next);}\n    for(auto& q:words(4,\"AB\")){auto\
    \ w=case_abbreviation_plan(p,q);assert(bool(w)==finals.count(q));if(w){S t;for(Z\
    \ i=0;i<p.size();++i){auto a=(*w)[i];if(a=='^'){assert(p[i]=='a'||p[i]=='b');t+=char(p[i]-'a'+'A');}else\
    \ if(a=='='){assert(p[i]=='A'||p[i]=='B');t+=p[i];}else assert(a=='-'&&(p[i]=='a'||p[i]=='b'));}assert(t==q);}++comparisons;}\n\
    \  }\n  assert(!case_abbreviation_plan(\"123\",\"\") && !case_abbreviation_plan(\"\
    a\",\"a\"));\n  assert(!ordered_deletion_subsequence(\"a\",\"\",std::array<Z,2>{0,0}));\n\
    \  assert(!ordered_deletion_subsequence(\"a\",\"\",std::array<Z,1>{1}));\n  assert(!chunk_queue_refill(\"\
    \",\"\",0) && !chunk_queue_refill(\"a\",\"a\",2));\n  bool e=false;try{(void)minimum_block_erases(\"\
    aa\",\"a\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)case_abbreviation_plan(\"\
    a\",\"A\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)tandem_prefix_deletion_plan(\"\
    aa\",\"a\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)leftmost_word_cancellation(\"\
    abc\",\"\");}catch(const std::invalid_argument&){e=true;}assert(e);\n  e=false;try{(void)equal_chunk_normal_form(\"\
    abc\",0);}catch(const std::invalid_argument&){e=true;}assert(e);\n  S large(200000,'a');assert(equal_chunk_normal_form(large,1000).empty());\n\
    \  assert(leftmost_word_cancellation(large+\"b\",S(999,'a')+\"b\").remaining.size()==199001);\n\
    \  assert(chunk_queue_refill(large,large,493,true)==1);\n  assert(subsequence_gap_repair(large,large+\"\
    b\").first==large.size());\n  std::cout<<comparisons<<\" independent input comparisons\
    \ passed\\n\";\n}\n"
  code: "#include \"../daily/string/RunStretchPlan.hpp\"\n#include \"../daily/string/OptionalBackspaceKeys.hpp\"\
    \n#include \"../daily/string/CaseAbbreviationPlan.hpp\"\n#include \"../daily/string/TandemPrefixDeletionPlan.hpp\"\
    \n#include \"../daily/string/ChunkQueueRefill.hpp\"\n#include \"../daily/string/MinimumBlockErases.hpp\"\
    \n#include \"../daily/string/SubsequenceGapRepair.hpp\"\n#include \"../daily/string/OrderedDeletionSubsequence.hpp\"\
    \n#include \"../daily/string/EqualChunkNormalForm.hpp\"\n#include \"../daily/string/LeftmostWordCancellation.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <iostream>\n\
    #include <map>\n#include <numeric>\n#include <queue>\n#include <set>\n\nusing\
    \ namespace eez::daily;\nusing S=std::string;\nusing Z=std::size_t;\nusing VS=std::vector<S>;\n\
    std::vector<S> words(int hi, S alpha=\"ab\"){\n    VS out{\"\"};\n    for(int\
    \ n=0;n<hi;n++) { VS add; for(const auto& s:out) if(s.size()==static_cast<Z>(n))\
    \ for(char c:alpha) add.push_back(s+c); out.insert(out.end(),add.begin(),add.end());}\n\
    \    return out;\n}\nbool sub(const S& q,const S& p){Z i=0;for(auto c:p) if(i<q.size()\
    \ && q[i]==c)++i;return i==q.size();}\nstd::map<S,Z> intervals(const S& p){\n\
    \    std::map<S,Z> d{{p,0}}; std::queue<S> todo;todo.push(p);\n    while(!todo.empty())\
    \ {auto s=todo.front();todo.pop(); for(Z i=0;i<s.size();i++)for(Z j=i+1;j<=s.size();j++){\n\
    \        auto t=s.substr(0,i)+s.substr(j);if(!d.count(t)) {d[t]=d.at(s)+1;todo.push(t);}\n\
    \    }}return d;\n}\nint main(){\n  Z comparisons=0;const auto small=words(6);\n\
    \  for(auto& p:small){\n    auto cuts=intervals(p);\n    std::map<S,Z> keys;\n\
    \    for(unsigned mask=0;mask<(1u<<p.size());mask++){\n       S t;Z b=0;for(Z\
    \ i=0;i<p.size();i++){if(mask&(1u<<i)){++b;if(!t.empty())t.pop_back();}else t+=p[i];}\n\
    \       if(!keys.count(t)||b<keys[t])keys[t]=b;\n    }\n    for(auto& q:small){\n\
    \       auto v=minimum_block_erases(p,q);assert(bool(v)==cuts.count(q));if(v)assert(*v==cuts[q]);++comparisons;\n\
    \       auto k=optional_backspace_keys(p,q);assert(bool(k)==keys.count(q));if(k){\n\
    \          S t;Z b=0;assert(k->size()==p.size());for(Z i=0;i<k->size();i++){if((*k)[i]=='T')t+=p[i];else{assert((*k)[i]=='B');if(!t.empty())t.pop_back();++b;}}\n\
    \          assert(t==q&&keys[q]==b);\n       }++comparisons;\n       auto gap=subsequence_gap_repair(p,q);std::pair<Z,Z>\
    \ best{0,q.size()};\n       for(Z i=0;i<=q.size();i++)for(Z j=i;j<=q.size();j++)\n\
    \          if(j-i<best.second-best.first && sub(q.substr(0,i)+q.substr(j),p))best={i,j};\n\
    \       assert(best==gap);++comparisons;\n       auto w=tandem_prefix_deletion_plan(p,q);std::set<Z>\
    \ ds;\n       auto dfs=[&](auto&& self,S s,Z n)->void{\n           if(s==q) ds.insert(n);\n\
    \           for(Z k=1;2*k<=s.size();k++)if(s.substr(0,k)==s.substr(k,k))self(self,s.substr(k),n+1);\n\
    \       };dfs(dfs,p,0);\n       assert(bool(w)==!ds.empty());if(w){assert(w->shortest.size()==*ds.begin()&&w->longest.size()==*ds.rbegin());\n\
    \          for(const auto& moves:{w->shortest,w->longest}){S s=p;for(auto d:moves){assert(d&&2*d<=s.size()&&s.substr(0,d)==s.substr(d,d));s.erase(0,d);}assert(s==q);}\n\
    \       }++comparisons;\n    }\n    for(Z k=0;k<=4;k++){\n       std::set<S> seen{p};std::queue<S>\
    \ todo;todo.push(p);\n       while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()>=6)continue;\n\
    \         for(Z i=0;i<s.size();++i){Z a=i,b=i+1;while(a&&s[a-1]==s[i])--a;while(b<s.size()&&s[b]==s[i])++b;\n\
    \          if(b-a<k)continue;\n          S t=s;t.insert(i,1,s[i]);if(seen.insert(t).second)todo.push(t);\n\
    \         }}\n       for(auto& q:small){auto w=run_stretch_plan(p,q,k);assert(bool(w)==seen.count(q));if(w){S\
    \ t=p;for(auto it=w->rbegin();it!=w->rend();++it)t.insert(it->original_index,it->copies,p[it->original_index]);assert(t==q);}++comparisons;}\n\
    \    }\n    for(Z k=1;k<=4;k++){\n       std::set<S> seen{p},ends;std::queue<S>\
    \ todo;todo.push(p);\n       while(!todo.empty()){\n         auto s=todo.front();todo.pop();bool\
    \ done=true;\n         for(Z i=0;i+k<=s.size();++i)if(s.substr(i,k)==S(k,s[i])){\n\
    \            auto t=s;t.erase(i,k);done=false;if(seen.insert(t).second)todo.push(t);}\n\
    \         if(done)ends.insert(s);\n       }assert(ends.size()==1&&equal_chunk_normal_form(p,k)==*ends.begin());++comparisons;\n\
    \    }\n    for(auto& pat:words(3))if(!pat.empty()){\n      S t=p;Z k=0;for(;;){auto\
    \ i=t.find(pat);if(i==S::npos)break;t.erase(i,pat.size());++k;}\n      auto w=leftmost_word_cancellation(p,pat);assert(w.remaining==t&&w.deletions==k);++comparisons;\n\
    \    }\n    if(p.size()<=5 && !p.empty())for(Z k=1;k<=p.size();++k){\n      VS\
    \ append;for(S a:words(static_cast<int>(k)))if(a.size()==k)append.push_back(a);\n\
    \      std::map<S,Z> d;std::queue<S> todo;for(const auto& a:append){auto t=p.substr(k)+a;if(d.emplace(t,1).second)todo.push(t);}\n\
    \      while(!todo.empty()){auto s=todo.front();todo.pop();for(auto& a:append){auto\
    \ t=s.substr(k)+a;if(d.emplace(t,d.at(s)+1).second)todo.push(t);}}\n      for(const\
    \ auto& [q,dist]:d){assert(chunk_queue_refill(p,q,k,true)==dist);assert(chunk_queue_refill(p,q,k)==(p==q?0:dist));comparisons+=2;}\n\
    \    }\n    if(p.size()<=4) {\n      std::vector<Z> order(p.size());std::iota(order.begin(),order.end(),Z{0});\n\
    \      do{for(Z r=0;r<=order.size();++r)for(const auto& q:words(3)){\n       \
    \ auto w=ordered_deletion_subsequence(p,q,std::span<const Z>(order).first(r));\n\
    \        assert(bool(w)==sub(q,p));if(w){Z last=0;\n          for(Z h=0;h<=r;h++){S\
    \ t;for(Z i=0;i<p.size();i++) if(std::find(order.begin(),order.begin()+h,i)==order.begin()+h)t+=p[i];if(sub(q,t))last=h;}\n\
    \          assert(w->cuts==last);S t;for(auto i:w->kept){assert(std::find(order.begin(),order.begin()+last,i)==order.begin()+last);t+=p.at(i);}assert(std::is_sorted(w->kept.begin(),w->kept.end())&&std::adjacent_find(w->kept.begin(),w->kept.end())==w->kept.end()&&t==q);\n\
    \        }++comparisons;\n      }}while(std::next_permutation(order.begin(),order.end()));\n\
    \    }\n  }\n  for(auto& p:words(5,\"abAB\")){\n    std::set<S> finals{\"\"};\n\
    \    for(auto c:p){std::set<S> next;for(auto&s:finals){if(c=='a'||c=='b'){next.insert(s);next.insert(s+char(c-'a'+'A'));}else\
    \ next.insert(s+c);}finals=std::move(next);}\n    for(auto& q:words(4,\"AB\")){auto\
    \ w=case_abbreviation_plan(p,q);assert(bool(w)==finals.count(q));if(w){S t;for(Z\
    \ i=0;i<p.size();++i){auto a=(*w)[i];if(a=='^'){assert(p[i]=='a'||p[i]=='b');t+=char(p[i]-'a'+'A');}else\
    \ if(a=='='){assert(p[i]=='A'||p[i]=='B');t+=p[i];}else assert(a=='-'&&(p[i]=='a'||p[i]=='b'));}assert(t==q);}++comparisons;}\n\
    \  }\n  assert(!case_abbreviation_plan(\"123\",\"\") && !case_abbreviation_plan(\"\
    a\",\"a\"));\n  assert(!ordered_deletion_subsequence(\"a\",\"\",std::array<Z,2>{0,0}));\n\
    \  assert(!ordered_deletion_subsequence(\"a\",\"\",std::array<Z,1>{1}));\n  assert(!chunk_queue_refill(\"\
    \",\"\",0) && !chunk_queue_refill(\"a\",\"a\",2));\n  bool e=false;try{(void)minimum_block_erases(\"\
    aa\",\"a\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)case_abbreviation_plan(\"\
    a\",\"A\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)tandem_prefix_deletion_plan(\"\
    aa\",\"a\",1);}catch(const std::length_error&){e=true;}assert(e);\n  e=false;try{(void)leftmost_word_cancellation(\"\
    abc\",\"\");}catch(const std::invalid_argument&){e=true;}assert(e);\n  e=false;try{(void)equal_chunk_normal_form(\"\
    abc\",0);}catch(const std::invalid_argument&){e=true;}assert(e);\n  S large(200000,'a');assert(equal_chunk_normal_form(large,1000).empty());\n\
    \  assert(leftmost_word_cancellation(large+\"b\",S(999,'a')+\"b\").remaining.size()==199001);\n\
    \  assert(chunk_queue_refill(large,large,493,true)==1);\n  assert(subsequence_gap_repair(large,large+\"\
    b\").first==large.size());\n  std::cout<<comparisons<<\" independent input comparisons\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/string/RunStretchPlan.hpp
  - daily/string/OptionalBackspaceKeys.hpp
  - daily/string/CaseAbbreviationPlan.hpp
  - daily/string/TandemPrefixDeletionPlan.hpp
  - daily/string/ZAlgorithm.hpp
  - daily/string/ChunkQueueRefill.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/MinimumBlockErases.hpp
  - daily/string/SubsequenceGapRepair.hpp
  - daily/string/OrderedDeletionSubsequence.hpp
  - daily/string/EqualChunkNormalForm.hpp
  - daily/string/LeftmostWordCancellation.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_01.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_01.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_01.cpp
- /library/tests/fixed_string_operations_01.cpp.html
title: tests/fixed_string_operations_01.cpp
---
