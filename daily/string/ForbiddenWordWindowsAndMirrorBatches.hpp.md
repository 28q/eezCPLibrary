---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_38.cpp
    title: tests/sequence_text2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_38_samples.cpp
    title: tests/sequence_text2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
  bundledCode: "#line 2 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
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
    #line 5 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <algorithm>\n\
    #line 7 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <cstdint>\n\
    #line 9 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <optional>\n\
    #include <span>\n#line 12 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\
    \n#include <string>\n#line 16 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\
    \nnamespace eez::daily {\n// A fixed contest format, not an HTML renderer or sanitizer.\n\
    inline std::string decode_six_named_byte_references(std::string_view text){\n\
    \    constexpr std::array<std::string_view,6> source{\"&quot;\",\"&apos;\",\"\
    &amp;\",\"&gt;\",\"&lt;\",\"&frasl;\"};\n    constexpr char dest[6]={char(34),char(39),'&','>','<','/'};\n\
    \    std::string result;result.reserve(text.size());\n    for(std::size_t i=0;i<text.size();){\n\
    \        bool match=false;\n        if(text[i]=='&'){\n            for(std::size_t\
    \ j=0;j<source.size();++j){\n                if(text.substr(i,source[j].size())==source[j]){result+=dest[j];i+=source[j].size();match=true;break;}\n\
    \            }\n        }\n        if(!match)result+=text[i++];\n    }\n    return\
    \ result;\n}\n\ninline std::string advance_leftmost_lucky_digit_rewrite(std::string\
    \ s,std::uint64_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    for(std::size_t i=0;k&&i+1<s.size();++i){if(s[i]!='4'||s[i+1]!='7')continue;bool\
    \ even=i%2==0;\n        bool loop=even?(i+2<s.size()&&s[i+2]=='7'):(i&&s[i-1]=='4');if(!loop||k%2)s[even?i+1:i]=even?'4':'7';if(loop)break;--k;\n\
    \    }return s;\n}\ninline std::pair<std::size_t,std::size_t> longest_vowel_limited_factor_count(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw\
    \ std::length_error(\"score\");\n    std::vector<std::int64_t> sum{0};std::vector<std::size_t>\
    \ lows{0};for(char c:s){if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')))throw std::invalid_argument(\"\
    ASCII letters\");\n        bool vowel=std::string_view(\"aeiouAEIOU\").find(c)!=s.npos;sum.push_back(sum.back()+(vowel?-1:2));if(sum.back()<sum[lows.back()])lows.push_back(sum.size()-1);}\n\
    \    std::size_t best=0;for(auto r=sum.size();r-->0;){while(!lows.empty()&&sum[lows.back()]<=sum[r]){auto\
    \ i=lows.back();if(i<=r)best=std::max(best,r-i);lows.pop_back();}}\n    std::size_t\
    \ count=0;if(best)for(auto r=best;r<sum.size();++r)count+=sum[r]>=sum[r-best];return\
    \ {best,count};\n}\ninline std::string recolor_original_forbidden_letter_coverage(std::string\
    \ s,const std::vector<std::string>& patterns,char preferred){\n    auto lower=[](char\
    \ c)->char{if(c>='a'&&c<='z')return c;if(c>='A'&&c<='Z')return char(c-'A'+'a');throw\
    \ std::invalid_argument(\"ASCII word\");};\n    preferred=lower(preferred);auto\
    \ words=patterns;for(auto& w:words){if(w.empty())throw std::invalid_argument(\"\
    nonempty patterns\");for(char& c:w)c=lower(c);}\n    AhoCorasick ac(words);std::vector<std::size_t>\
    \ lens(ac.states());for(std::size_t j=0;j<words.size();++j){auto v=ac.terminal_state(j);lens[v]=words[j].size();}\n\
    \    for(int v:ac.bfs_order())lens[v]=std::max(lens[v],lens[ac.failure(v)]);\n\
    \    std::vector<std::size_t> reach(s.size());int v=0;for(std::size_t i=0;i<s.size();++i){v=ac.advance(v,lower(s[i]));auto\
    \ len=lens[v];if(len){auto l=i+1-len;reach[l]=std::max(reach[l],i+1);}}\n    std::size_t\
    \ end=0;for(std::size_t i=0;i<s.size();++i){end=std::max(end,reach[i]);if(i>=end)continue;auto\
    \ x=lower(s[i])==preferred?(preferred=='a'?'b':'a'):preferred;s[i]=s[i]>='a'?x:char(x-'a'+'A');}return\
    \ s;\n}\nstruct TwoFactorSpelling{std::size_t l1,r1,l2,r2;};\ninline std::optional<TwoFactorSpelling>\
    \ spell_word_by_two_ordered_disjoint_factors(std::string_view text,std::string_view\
    \ word){\n    auto m=word.size(),n=text.size();if(m<2||m>n)return {};\n    auto\
    \ earliest=[](std::string_view t,std::string_view p){auto fail=prefix_function(p);std::vector<std::size_t>\
    \ first(p.size()+1,t.size()+1);std::size_t k=0;\n        for(std::size_t i=0;i<t.size();++i){while(k&&t[i]!=p[k])k=fail[k-1];if(t[i]==p[k])++k;if(k)first[k]=std::min(first[k],i+1);if(k==p.size())k=fail[k-1];}return\
    \ first;};\n    auto left=earliest(text,word);std::string a(text.rbegin(),text.rend()),b(word.rbegin(),word.rend());auto\
    \ rev=earliest(a,b);\n    for(std::size_t k=1;k<m;++k)if(left[k]<=n&&rev[m-k]<=n-left[k]){auto\
    \ l=n-rev[m-k];return TwoFactorSpelling{left[k]-k,left[k],l,l+m-k};}\n    return\
    \ {};\n}\ninline std::pair<std::size_t,std::size_t> longest_factor_avoiding_all_dictionary_literals(std::string_view\
    \ s,const std::vector<std::string>& patterns){\n    struct Byte{unsigned operator()(char\
    \ c)const{return static_cast<unsigned char>(c);}};\n    for(auto& w:patterns)if(w.empty())throw\
    \ std::invalid_argument(\"nonempty forbidden literals\");\n    AhoCorasick<256,Byte>\
    \ ac(patterns);std::vector<std::size_t> lens(ac.states(),s.npos);for(std::size_t\
    \ j=0;j<patterns.size();++j)lens[ac.terminal_state(j)]=patterns[j].size();\n \
    \   for(int v:ac.bfs_order())lens[v]=std::min(lens[v],lens[ac.failure(v)]);\n\
    \    std::size_t l=0;std::pair<std::size_t,std::size_t> best{};int v=0;for(std::size_t\
    \ i=0;i<s.size();++i){v=ac.advance(v,s[i]);if(lens[v]<=i+1)l=std::max(l,i+2-lens[v]);\n\
    \        if(i+1-l>best.second-best.first)best={l,i+1};}return best;\n}\ninline\
    \ std::optional<std::pair<std::size_t,std::size_t>> all_single_erase_positions_for_target(std::string_view\
    \ word,std::string_view target){\n    if(word.empty()||word.size()-1!=target.size())return\
    \ {};\n    std::size_t pref=0,suf=0;while(pref<target.size()&&word[pref]==target[pref])++pref;while(suf<target.size()&&word[word.size()-1-suf]==target[target.size()-1-suf])++suf;\n\
    \    auto lo=target.size()-suf;if(lo>pref)return {};return std::pair{lo,pref+1};\n\
    }\ninline std::optional<std::vector<std::string>> maximin_equal_length_palindrome_collection(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive word count\"\
    );\n    if(k>s.size())return {};\n    std::array<std::size_t,256> f{};for(unsigned\
    \ char c:s)++f[c];std::size_t pairs=0;for(auto v:f)pairs+=v/2;auto h=pairs/k;bool\
    \ center=(s.size()-2*h*k>=k);\n    std::vector<std::string> out(k);unsigned c=0;for(auto&\
    \ w:out)for(std::size_t j=0;j<h;++j){while(f[c]<2)++c;w+=char(c);f[c]-=2;}\n \
    \   c=0;for(auto& w:out){auto left=w;if(center){while(!f[c])++c;w+=char(c);--f[c];}w.append(left.rbegin(),left.rend());}return\
    \ out;\n}\ninline std::optional<std::string> greatest_even_decimal_by_one_swap(std::string\
    \ s){\n    if(s.empty()||s.front()=='0'||s.find_first_not_of(\"0123456789\")!=s.npos||(s.back()-'0')%2==0)throw\
    \ std::invalid_argument(\"canonical positive odd decimal\");\n    std::size_t\
    \ p=s.size();for(std::size_t i=0;i+1<s.size();++i)if((s[i]-'0')%2==0){p=i;if(s[i]<s.back())break;}\n\
    \    if(p==s.size())return {};\n    std::swap(s[p],s.back());return s;\n}\ninline\
    \ std::vector<std::uint64_t> factor_diversity_histogram(std::string_view s){\n\
    \    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    64-bit histogram\");\n    std::array<std::size_t,256> last{};std::vector<unsigned\
    \ char> recency;std::vector<std::uint64_t> out(1);\n    for(std::size_t r=0;r<s.size();++r){auto\
    \ c=static_cast<unsigned char>(s[r]);auto it=std::find(recency.begin(),recency.end(),c);if(it!=recency.end())recency.erase(it);else\
    \ out.push_back(0);recency.insert(recency.begin(),c);last[c]=r+1;\n        for(std::size_t\
    \ j=0;j<recency.size();++j)out[j+1]+=last[recency[j]]-(j+1<recency.size()?last[recency[j+1]]:0);}\n\
    \    return out;\n}\ninline std::string apply_concentric_interval_reversals(std::string\
    \ s,std::span<const std::size_t> lefts){\n    auto h=s.size()/2;std::vector<bool>\
    \ flip(h+1);for(auto l:lefts){if(l>h)throw std::out_of_range(\"left endpoint beyond\
    \ center\");flip[l]=!flip[l];}\n    bool parity=false;for(std::size_t i=0;i<h;++i){parity^=flip[i];if(parity)std::swap(s[i],s[s.size()-i-1]);}return\
    \ s;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\n// A fixed contest\
    \ format, not an HTML renderer or sanitizer.\ninline std::string decode_six_named_byte_references(std::string_view\
    \ text){\n    constexpr std::array<std::string_view,6> source{\"&quot;\",\"&apos;\"\
    ,\"&amp;\",\"&gt;\",\"&lt;\",\"&frasl;\"};\n    constexpr char dest[6]={char(34),char(39),'&','>','<','/'};\n\
    \    std::string result;result.reserve(text.size());\n    for(std::size_t i=0;i<text.size();){\n\
    \        bool match=false;\n        if(text[i]=='&'){\n            for(std::size_t\
    \ j=0;j<source.size();++j){\n                if(text.substr(i,source[j].size())==source[j]){result+=dest[j];i+=source[j].size();match=true;break;}\n\
    \            }\n        }\n        if(!match)result+=text[i++];\n    }\n    return\
    \ result;\n}\n\ninline std::string advance_leftmost_lucky_digit_rewrite(std::string\
    \ s,std::uint64_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    for(std::size_t i=0;k&&i+1<s.size();++i){if(s[i]!='4'||s[i+1]!='7')continue;bool\
    \ even=i%2==0;\n        bool loop=even?(i+2<s.size()&&s[i+2]=='7'):(i&&s[i-1]=='4');if(!loop||k%2)s[even?i+1:i]=even?'4':'7';if(loop)break;--k;\n\
    \    }return s;\n}\ninline std::pair<std::size_t,std::size_t> longest_vowel_limited_factor_count(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw\
    \ std::length_error(\"score\");\n    std::vector<std::int64_t> sum{0};std::vector<std::size_t>\
    \ lows{0};for(char c:s){if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')))throw std::invalid_argument(\"\
    ASCII letters\");\n        bool vowel=std::string_view(\"aeiouAEIOU\").find(c)!=s.npos;sum.push_back(sum.back()+(vowel?-1:2));if(sum.back()<sum[lows.back()])lows.push_back(sum.size()-1);}\n\
    \    std::size_t best=0;for(auto r=sum.size();r-->0;){while(!lows.empty()&&sum[lows.back()]<=sum[r]){auto\
    \ i=lows.back();if(i<=r)best=std::max(best,r-i);lows.pop_back();}}\n    std::size_t\
    \ count=0;if(best)for(auto r=best;r<sum.size();++r)count+=sum[r]>=sum[r-best];return\
    \ {best,count};\n}\ninline std::string recolor_original_forbidden_letter_coverage(std::string\
    \ s,const std::vector<std::string>& patterns,char preferred){\n    auto lower=[](char\
    \ c)->char{if(c>='a'&&c<='z')return c;if(c>='A'&&c<='Z')return char(c-'A'+'a');throw\
    \ std::invalid_argument(\"ASCII word\");};\n    preferred=lower(preferred);auto\
    \ words=patterns;for(auto& w:words){if(w.empty())throw std::invalid_argument(\"\
    nonempty patterns\");for(char& c:w)c=lower(c);}\n    AhoCorasick ac(words);std::vector<std::size_t>\
    \ lens(ac.states());for(std::size_t j=0;j<words.size();++j){auto v=ac.terminal_state(j);lens[v]=words[j].size();}\n\
    \    for(int v:ac.bfs_order())lens[v]=std::max(lens[v],lens[ac.failure(v)]);\n\
    \    std::vector<std::size_t> reach(s.size());int v=0;for(std::size_t i=0;i<s.size();++i){v=ac.advance(v,lower(s[i]));auto\
    \ len=lens[v];if(len){auto l=i+1-len;reach[l]=std::max(reach[l],i+1);}}\n    std::size_t\
    \ end=0;for(std::size_t i=0;i<s.size();++i){end=std::max(end,reach[i]);if(i>=end)continue;auto\
    \ x=lower(s[i])==preferred?(preferred=='a'?'b':'a'):preferred;s[i]=s[i]>='a'?x:char(x-'a'+'A');}return\
    \ s;\n}\nstruct TwoFactorSpelling{std::size_t l1,r1,l2,r2;};\ninline std::optional<TwoFactorSpelling>\
    \ spell_word_by_two_ordered_disjoint_factors(std::string_view text,std::string_view\
    \ word){\n    auto m=word.size(),n=text.size();if(m<2||m>n)return {};\n    auto\
    \ earliest=[](std::string_view t,std::string_view p){auto fail=prefix_function(p);std::vector<std::size_t>\
    \ first(p.size()+1,t.size()+1);std::size_t k=0;\n        for(std::size_t i=0;i<t.size();++i){while(k&&t[i]!=p[k])k=fail[k-1];if(t[i]==p[k])++k;if(k)first[k]=std::min(first[k],i+1);if(k==p.size())k=fail[k-1];}return\
    \ first;};\n    auto left=earliest(text,word);std::string a(text.rbegin(),text.rend()),b(word.rbegin(),word.rend());auto\
    \ rev=earliest(a,b);\n    for(std::size_t k=1;k<m;++k)if(left[k]<=n&&rev[m-k]<=n-left[k]){auto\
    \ l=n-rev[m-k];return TwoFactorSpelling{left[k]-k,left[k],l,l+m-k};}\n    return\
    \ {};\n}\ninline std::pair<std::size_t,std::size_t> longest_factor_avoiding_all_dictionary_literals(std::string_view\
    \ s,const std::vector<std::string>& patterns){\n    struct Byte{unsigned operator()(char\
    \ c)const{return static_cast<unsigned char>(c);}};\n    for(auto& w:patterns)if(w.empty())throw\
    \ std::invalid_argument(\"nonempty forbidden literals\");\n    AhoCorasick<256,Byte>\
    \ ac(patterns);std::vector<std::size_t> lens(ac.states(),s.npos);for(std::size_t\
    \ j=0;j<patterns.size();++j)lens[ac.terminal_state(j)]=patterns[j].size();\n \
    \   for(int v:ac.bfs_order())lens[v]=std::min(lens[v],lens[ac.failure(v)]);\n\
    \    std::size_t l=0;std::pair<std::size_t,std::size_t> best{};int v=0;for(std::size_t\
    \ i=0;i<s.size();++i){v=ac.advance(v,s[i]);if(lens[v]<=i+1)l=std::max(l,i+2-lens[v]);\n\
    \        if(i+1-l>best.second-best.first)best={l,i+1};}return best;\n}\ninline\
    \ std::optional<std::pair<std::size_t,std::size_t>> all_single_erase_positions_for_target(std::string_view\
    \ word,std::string_view target){\n    if(word.empty()||word.size()-1!=target.size())return\
    \ {};\n    std::size_t pref=0,suf=0;while(pref<target.size()&&word[pref]==target[pref])++pref;while(suf<target.size()&&word[word.size()-1-suf]==target[target.size()-1-suf])++suf;\n\
    \    auto lo=target.size()-suf;if(lo>pref)return {};return std::pair{lo,pref+1};\n\
    }\ninline std::optional<std::vector<std::string>> maximin_equal_length_palindrome_collection(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive word count\"\
    );\n    if(k>s.size())return {};\n    std::array<std::size_t,256> f{};for(unsigned\
    \ char c:s)++f[c];std::size_t pairs=0;for(auto v:f)pairs+=v/2;auto h=pairs/k;bool\
    \ center=(s.size()-2*h*k>=k);\n    std::vector<std::string> out(k);unsigned c=0;for(auto&\
    \ w:out)for(std::size_t j=0;j<h;++j){while(f[c]<2)++c;w+=char(c);f[c]-=2;}\n \
    \   c=0;for(auto& w:out){auto left=w;if(center){while(!f[c])++c;w+=char(c);--f[c];}w.append(left.rbegin(),left.rend());}return\
    \ out;\n}\ninline std::optional<std::string> greatest_even_decimal_by_one_swap(std::string\
    \ s){\n    if(s.empty()||s.front()=='0'||s.find_first_not_of(\"0123456789\")!=s.npos||(s.back()-'0')%2==0)throw\
    \ std::invalid_argument(\"canonical positive odd decimal\");\n    std::size_t\
    \ p=s.size();for(std::size_t i=0;i+1<s.size();++i)if((s[i]-'0')%2==0){p=i;if(s[i]<s.back())break;}\n\
    \    if(p==s.size())return {};\n    std::swap(s[p],s.back());return s;\n}\ninline\
    \ std::vector<std::uint64_t> factor_diversity_histogram(std::string_view s){\n\
    \    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    64-bit histogram\");\n    std::array<std::size_t,256> last{};std::vector<unsigned\
    \ char> recency;std::vector<std::uint64_t> out(1);\n    for(std::size_t r=0;r<s.size();++r){auto\
    \ c=static_cast<unsigned char>(s[r]);auto it=std::find(recency.begin(),recency.end(),c);if(it!=recency.end())recency.erase(it);else\
    \ out.push_back(0);recency.insert(recency.begin(),c);last[c]=r+1;\n        for(std::size_t\
    \ j=0;j<recency.size();++j)out[j+1]+=last[recency[j]]-(j+1<recency.size()?last[recency[j+1]]:0);}\n\
    \    return out;\n}\ninline std::string apply_concentric_interval_reversals(std::string\
    \ s,std::span<const std::size_t> lefts){\n    auto h=s.size()/2;std::vector<bool>\
    \ flip(h+1);for(auto l:lefts){if(l>h)throw std::out_of_range(\"left endpoint beyond\
    \ center\");flip[l]=!flip[l];}\n    bool parity=false;for(std::size_t i=0;i<h;++i){parity^=flip[i];if(parity)std::swap(s[i],s[s.size()-i-1]);}return\
    \ s;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
  requiredBy:
  - tests/sequence_text2_38.cpp
  - tests/sequence_text2_38_samples.cpp
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
layout: document
title: "\u8F9E\u66F8\u306B\u3088\u308B\u7BC4\u56F2\u7DE8\u96C6\u30FB\u93E1\u533A\u9593\
  \u306E\u4E00\u62EC\u53CD\u8EE2\u30FB\u8A9E\u306E\u4E8C\u5206\u62BD\u51FA"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-advance-parity-directed-leftmost-digit-pair"></a>

## 最左47→44または77の開始添字偶奇依存の K 回反復結果

十進語の左端の47を、開始位置（1始まり）が奇なら44、偶なら77にする。存在しない場合は何もしない。K回後の語を求める。

- **API:** `advance_leftmost_lucky_digit_rewrite(s,k)`。回数はuint64。47以外の数字はそのまま残る。
- **根拠:** 変更点の隣に逆操作となる47が生じるのは、該当する向きの477または447だけ。このとき二周期なので残回数の偶奇で決め、それ以外は既読域に47が再発しないので左から一度進めばよい。
- **計算量:** $O(N)$ 時間、返却語以外 $O(1)$ 空間。

<a id="text-longest-factor-with-vowel-to-consonant-bound"></a>

## 母音数が子音数の二倍以下の最長区間と個数を求める

英字列の非空部分文字列のうち、母音数が子音数の二倍以下のものについて、最大長とその長さの開始位置数を求める。

- **API:** `longest_vowel_limited_factor_count(s)`。大小を区別せずaeiouを母音とする。
- **根拠:** 子音を2、母音を−1とすると条件は区間和非負。接頭和の新最小位置だけを候補に積み、右から対応可能な最大右端で候補を消せば最大幅が決まる。その幅の全窓を再度検査して数える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-reletter-original-coverage-maximizing-preferred-symbol"></a>

## 辞書パターンの被覆位置だけを変更して指定文字頻度を最大化

英字語の大小を無視して辞書語の全出現を見つける。被覆された各字は大小を保ち別の字へ一回変更し、そのほかは変えない。指定文字の個数が最大、次に辞書順最小となる結果を求める。

- **API:** `recolor_original_forbidden_letter_coverage(s,patterns,preferred)`。空パターン不可。変更後の再マッチは行わない。
- **根拠:** Aho–Corasick失敗辺で各終点の最長一致を得る。同じ終点の短い一致は全てこれに含まれるので、区間の和集合を一回で得られる。各被覆位置で指定文字に変更し、元から指定文字ならそれ以外の最小字を選ぶ。
- **計算量:** 辞書総長Lとして $O(N+26L)$ 時間・空間。

<a id="text-read-target-from-exactly-two-disjoint-source-factors"></a>

## 非交差な2非空区間の連結で目標文字列に一致する構成

元語から二つの非空な非重複区間を順に選んで連結する。目標語と一致する場合、その元位置を求める。

- **API:** `spell_word_by_two_ordered_disjoint_factors(text,word)`。二つの区間は隣接可。元語の前後も無視できる。
- **根拠:** 前向きKMPで目標の各接頭辞の最早終了、両語を逆にして各接尾辞の最遅開始を得る。ある長さの接頭辞の最初の出現時はKMP一致長がその長さに最初に達する（それより長い一致なら以前に当該長を通る）。全ての分割点で左右境界を比べる。
- **計算量:** $O(N+M)$ 時間・空間（Mは目標長）。

<a id="text-longest-factor-free-of-a-forbidden-dictionary"></a>

互換用の見出しです。この手法は[統合先のガイド](BoundariesAndLetterWindows.hpp.html#text-longest-window-avoiding-any-dictionary-entry)と同じカタログ項目です。旧APIとこのリンク先は引き続き使えます。

## 辞書の語を一つも含まない最長の連続区間を求める

バイト列と非空語からなる禁止辞書に対して、どの禁止語も部分文字列として含まない最長の区間を求める。

- **API:** `longest_factor_avoiding_all_dictionary_literals(s,patterns)`。大小を区別する。辞書自体は空でもよい。
- **根拠:** 各右端でAho–Corasick失敗辺上の最短禁止語を得る。同終端では最短出現の開始が最も右にあり、左端はその直後に進めれば全出現を避けられる。以前の左端も保つ。
- **計算量:** 辞書総長L、バイト数256で $O(N+256L)$ 時間、$O(256L)$ 空間。

<a id="text-identify-all-single-erasure-indices-for-word-match"></a>

## 一文字消すと目標と一致する全位置を区間で返す

二語に対し、最初の語の一文字を削除して後者と一致する元位置を全て求める。

- **API:** `all_single_erase_positions_for_target(word,target)`。等しい削除結果でも元の位置を区別する。
- **根拠:** 削除位置の前は共通接頭辞、後ろは共通接尾辞に収まる必要があり、逆にこの二条件で十分。このため可能位置は一つの区間になり、長い同字ランでも列挙せず返せる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-maximin-palindromes-from-a-shared-letter-stock"></a>

## 文字多重集合から K 個の回文を作る最短長の最大化

文字の多重集合から、使わない文字があってもよいとして K 個の非空回文を構成する。各回文の長さの最小値を最大化する。

- **API:** `maximin_equal_length_palindrome_collection(s,k)`。Kは正。文字は任意のバイト。
- **根拠:** 同字対の総数Pから、全語の片側長は最大で $h=\lfloor P/K\rfloor$。全語にh組配ってなおK文字残れば全てに中心を置ける。長い語を切れば同じ最短長に揃えられるのでこれが上界でもある。
- **計算量:** $O(N+256)$ 時間、返却語以外 $O(256+N/K)$ 空間。

<a id="text-largest-even-decimal-after-one-digit-exchange"></a>

## 奇数の十進表記で異なる2桁位置を交換後に得られる最大偶数

先頭ゼロのない正の奇数の桁列について、相異なる二位置を一回だけ交換して得られる最大の偶数を求める。

- **API:** `greatest_even_decimal_by_one_swap(s)`。条件を満たさない入力は拒否。大整数への変換不要。
- **根拠:** 末尾は必ず偶数桁と交換する。末尾より小さい偶数があれば最初のものを増加させるのが辞書最大。なければ必ず減少する位置をなるべく右に送る。
- **計算量:** $O(N)$ 時間、結果語以外 $O(1)$ 空間。

<a id="text-substring-diversity-frequency-histogram"></a>

## 出現する文字種類数別に全区間の個数をまとめる

各 $k$ に対し、ちょうど $k$ 種の文字を含む非空部分文字列の個数を位置別に求める。

- **API:** `factor_diversity_histogram(s)`。バイト列、長さは32bit非負幅まで。
- **根拠:** 各右端で文字ごとの最後の位置を新しい順に保つ。ちょうどk種を見る左端の数は、k番目と次の最終位置の差。次字はその字を先頭へ移すだけなので、右端ごとに全種類数を更新できる。
- **計算量:** 種類数Aとして $O(AN)$ 時間、$O(A+256)$ 空間。

<a id="text-apply-many-centered-word-reversals-by-left-boundaries"></a>

## 同一中心を持つ多数の区間反転をまとめて適用する

元語と左端の列を与え、各左端から対称な右端までの区間を順に逆転する。全操作後の語を求める。

- **API:** `apply_concentric_interval_reversals(s,lefts)`。左端は0始まり。中央の空または一字の区間も可。
- **根拠:** 中心が固定で各反転は対応する鏡位置だけを交換する。外側から進み、ある対を覆う左端数の偶奇だけ管理すれば、各文字を高々一度の交換で配置できる。
- **計算量:** 操作数Qとして $O(N+Q)$ 時間、$O(N)$ 空間。

<a id="text-decode-six-named-byte-references-once"></a>

## 固定6種の名前付き参照だけを一度展開する

入力のバイト列からセミコロンで終わる指定6種の参照を認識し、対応する一字に置き換えた結果を求める。不明な表記はそのまま残す。

- **API:** `decode_six_named_byte_references(text)`。一度だけ展開したバイト列。認識する名前はamp, quot, apos, lt, gt, fraslだけ。数値参照や一般のHTML解析は対象外。fraslは競技問題の指定どおりASCIIの / にする。
- **根拠:** 入力だけを左から読み、認識できた参照の長さだけ消費する。各参照は他の参照の接頭辞でなく、生成した一字を再走査しないので入れ子風の表記を二重展開しない。
- **計算量:** $O(N)$ 時間・出力空間、出力以外の作業領域 $O(1)$。
- **出典:** [LC1410](https://leetcode.com/problems/html-entity-parser/)。

## 使用例

~~~cpp
#include "daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(decode_six_named_byte_references("&amp;lt;")==std::string("&lt;"));
    assert(advance_leftmost_lucky_digit_rewrite("477",100)=="477");
    assert(all_single_erase_positions_for_target("abba","aba")==std::make_optional(std::pair<std::size_t,std::size_t>{1,3}));
    assert(greatest_even_decimal_by_one_swap("527")=="572");
    auto w=maximin_equal_length_palindrome_collection("aaaaaa",3);
    assert(w->front()=="aa");
}
~~~
