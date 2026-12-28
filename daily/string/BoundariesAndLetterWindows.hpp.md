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
    path: tests/sequence_text2_19.cpp
    title: tests/sequence_text2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_19_samples.cpp
    title: tests/sequence_text2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BoundariesAndLetterWindows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BoundariesAndLetterWindows.hpp
  bundledCode: "#line 2 \"daily/string/BoundariesAndLetterWindows.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BoundariesAndLetterWindows.hpp.html\n\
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
    #line 5 \"daily/string/BoundariesAndLetterWindows.hpp\"\n#include <algorithm>\n\
    #line 7 \"daily/string/BoundariesAndLetterWindows.hpp\"\n#include <bit>\n#line\
    \ 9 \"daily/string/BoundariesAndLetterWindows.hpp\"\n#include <cstdint>\n#line\
    \ 11 \"daily/string/BoundariesAndLetterWindows.hpp\"\n#include <map>\n#include\
    \ <optional>\n#line 14 \"daily/string/BoundariesAndLetterWindows.hpp\"\n#include\
    \ <string>\n#line 18 \"daily/string/BoundariesAndLetterWindows.hpp\"\nnamespace\
    \ eez::daily {\n\n// Return input positions, not byte values. A same-byte cross\
    \ swap is legal.\ninline std::optional<std::pair<std::size_t,std::size_t>> one_cross_swap_balancing_alphabets(\n\
    \        std::string_view a,std::string_view b) {\n    std::array<std::size_t,256>\
    \ ac{},bc{},ai{},bi{};\n    int ad=0,bd=0;\n    for(std::size_t i=0;i<a.size();++i){unsigned\
    \ char x=a[i];if(!ac[x]++){ai[x]=i;++ad;}}\n    for(std::size_t i=0;i<b.size();++i){unsigned\
    \ char x=b[i];if(!bc[x]++){bi[x]=i;++bd;}}\n    for(unsigned x=0;x<256;++x) if(ac[x])\
    \ {\n        for(unsigned y=0;y<256;++y) if(bc[y]) {\n            bool ok=x==y\
    \ ? ad==bd : ad-int(ac[x]==1)+int(!ac[y])==bd-int(bc[y]==1)+int(!bc[x]);\n   \
    \         if(ok)return std::pair{ai[x],bi[y]};\n        }\n    }\n    return std::nullopt;\n\
    }\ninline std::pair<std::size_t,std::size_t> shortest_after_matching_end_run_erasures(std::string_view\
    \ s){\n    std::size_t l=0,r=s.size();while(r-l>=2&&s[l]==s[r-1]){\n        char\
    \ c=s[l];while(l<r&&s[l]==c)++l;\n        while(l<r&&s[r-1]==c)--r;\n    }return\
    \ {l,r};\n}\ninline std::optional<std::pair<std::size_t,std::size_t>> largest_fragment_among_k_pieces(std::string_view\
    \ s,std::size_t k){\n    auto n=s.size();if(!k||k>n)return {};\n    if(k==1)return\
    \ std::pair<std::size_t,std::size_t>{0,n};\n    std::size_t i=0,j=1,d=0;while(j+d<n){auto\
    \ a=static_cast<unsigned char>(s[i+d]),b=static_cast<unsigned char>(s[j+d]);\n\
    \        if(a==b){++d;continue;}if(a<b){i=std::max(i+d+1,j);j=i+1;}else j+=d+1;d=0;}\n\
    \    return std::pair{i,i+std::min(n-i,n-k+1)};\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_three_literal_gap_match(std::string_view s,std::string_view left,\n\
    \                                                                            \
    \            std::string_view middle,std::string_view right){\n    auto a=kmp_occurrences(s,left),b=kmp_occurrences(s,middle),c=kmp_occurrences(s,right);std::size_t\
    \ x=0,y=0;\n    std::optional<std::pair<std::size_t,std::size_t>> ans;for(auto\
    \ j:b){\n        while(x<a.size()&&a[x]+left.size()<=j)++x;\n        while(y<c.size()&&c[y]<j+middle.size())++y;\n\
    \        if(x&&y<c.size()){auto l=a[x-1],r=c[y]+right.size();if(!ans||r-l<ans->second-ans->first||(r-l==ans->second-ans->first&&l<ans->first))ans=std::pair{l,r};}\n\
    \    }return ans;\n}\ninline std::uint64_t count_decimal_substrings_divisible_by_last_digit(std::string_view\
    \ s){\n    using U=std::uint64_t;U ans=0;std::array<std::array<U,9>,10> dp{};\n\
    \    for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument(\"decimal digits\
    \ required\");unsigned d=c-'0';\n        for(unsigned m=1;m<=9;++m){std::array<U,9>\
    \ row{};row[d%m]=1;\n            for(unsigned r=0;r<m;++r)row[(10*r+d)%m]+=dp[m][r];\n\
    \            dp[m]=row;}\n        if(d){if(dp[d][0]>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"substring count\");ans+=dp[d][0];}}\n    return ans;\n\
    }\ninline std::uint64_t count_legal_initial_swap_name_pairs(const std::vector<std::string>&\
    \ names){\n    using U=std::uint64_t;std::map<std::string,std::uint32_t> mask;std::array<U,26>\
    \ totals{};std::array<std::array<U,26>,26> both{};\n    for(auto& s:names){if(s.empty()||s[0]<'a'||s[0]>'z')throw\
    \ std::invalid_argument(\"nonempty name with lowercase initial required\");\n\
    \        unsigned c=s[0]-'a';auto& v=mask[s.substr(1)];if(v&(1u<<c))throw std::invalid_argument(\"\
    duplicate input name\");v|=1u<<c;++totals[c];}\n    for(auto& [suffix,v]:mask){(void)suffix;for(auto\
    \ x=v;x;x&=x-1){auto i=std::countr_zero(x);for(auto y=x&(x-1);y;y&=y-1)++both[i][std::countr_zero(y)];}}\n\
    \    U ans=0;for(int i=0;i<26;++i)for(int j=i+1;j<26;++j){auto a=totals[i]-both[i][j],b=totals[j]-both[i][j];\n\
    \        if(a&&b>((std::numeric_limits<U>::max()-ans)/2)/a)throw std::overflow_error(\"\
    naming pairs\");\n        ans+=2*a*b;}\n    return ans;\n}\nstruct DisjointPalindromeEmbeddings\
    \ {std::size_t product;std::vector<std::size_t> left,right;};\ninline DisjointPalindromeEmbeddings\
    \ maximum_disjoint_subsequence_palindrome_product(std::string_view s,unsigned\
    \ max_n=21){\n    auto n=s.size();if(n>max_n||n>24)throw std::length_error(\"\
    subset DP length cap\");\n    using M=std::uint32_t;M lim=M(1)<<n;std::vector<bool>\
    \ pal(lim);pal[0]=true;std::vector<M> best(lim);\n    for(M m=1;m<lim;++m){auto\
    \ l=std::countr_zero(m);int r=int(std::bit_width(m))-1;pal[m]=(l==r)||(s[l]==s[r]&&pal[m^(M(1)<<l)^(M(1)<<r)]);\n\
    \        if(pal[m])best[m]=m;else for(M v=m;v;v&=v-1){auto p=best[m^(v&(~v+1))];if(std::popcount(p)>std::popcount(best[m]))best[m]=p;}}\n\
    \    M x=0,y=0;std::size_t top=0;for(M m=1;m<lim;++m)if(pal[m]){M q=best[(lim-1)^m];auto\
    \ score=std::size_t(std::popcount(m))*std::popcount(q);if(score>top){top=score;x=m;y=q;}}\n\
    \    DisjointPalindromeEmbeddings out{top,{},{}};for(std::size_t i=0;i<n;++i){if(x>>i&1)out.left.push_back(i);if(y>>i&1)out.right.push_back(i);}return\
    \ out;\n}\ninline std::pair<std::size_t,std::size_t> longest_window_without_dictionary_factor(std::string_view\
    \ s,const std::vector<std::string>& forbidden){\n    AhoCorasick ac(forbidden);std::vector<std::size_t>\
    \ shortest(ac.states(),s.npos);for(std::size_t i=0;i<forbidden.size();++i)shortest[ac.terminal_state(i)]=std::min(shortest[ac.terminal_state(i)],forbidden[i].size());\n\
    \    for(int v:ac.bfs_order())if(v)shortest[v]=std::min(shortest[v],shortest[ac.failure(v)]);\n\
    \    std::pair<std::size_t,std::size_t> best{0,0};std::size_t l=0;int v=0;for(std::size_t\
    \ j=0;j<s.size();++j){\n        v=ac.advance(v,s[j]);auto h=shortest[v];if(!h)continue;\n\
    \        if(h!=s.npos)l=std::max(l,j+2-h);\n        if(j+1-l>best.second-best.first)best={l,j+1};}return\
    \ best;\n}\nclass LongestSuffixDictionaryChoice {\n    struct Node{std::array<std::size_t,26>\
    \ child{};std::size_t len=std::string::npos,id=std::string::npos;};std::vector<Node>\
    \ nodes_{1};\npublic:\n    explicit LongestSuffixDictionaryChoice(const std::vector<std::string>&\
    \ words){\n        for(std::size_t i=0;i<words.size();++i){auto& s=words[i];std::size_t\
    \ v=0;auto offer=[&](){if(s.size()<nodes_[v].len){nodes_[v].len=s.size();nodes_[v].id=i;}};offer();\n\
    \            for(auto it=s.rbegin();it!=s.rend();++it){if(*it<'a'||*it>'z')throw\
    \ std::invalid_argument(\"lowercase dictionary\");int d=*it-'a';auto w=nodes_[v].child[d];\n\
    \                if(!w){w=nodes_.size();nodes_.emplace_back();nodes_[v].child[d]=w;}v=w;offer();}}}\n\
    \    std::optional<std::size_t> choose(std::string_view s)const{if(s.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"lowercase\
    \ query\");\n        std::size_t v=0;for(auto it=s.rbegin();it!=s.rend();++it){auto\
    \ j=nodes_[v].child[*it-'a'];if(!j)break;v=j;}\n        if(nodes_[v].id==s.npos)return\
    \ {};\n        return nodes_[v].id;}\n};\ninline std::uint64_t count_uniform_repetitions_with_local_jumps(std::string_view\
    \ s,std::size_t k,unsigned max_jump=2){\n    if(!k||s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase word and positive repeat count\
    \ required\");\n    using U=std::uint64_t;U ans=0;for(std::size_t groups=1;groups<=26&&groups<=s.size()/k;++groups){\n\
    \        auto len=groups*k;std::array<std::size_t,26> count{};std::size_t exact=0,l=0;\n\
    \        auto touch=[&](unsigned c,bool add){auto& z=count[c];exact-=z==k;if(add)++z;else\
    \ --z;exact+=z==k;};\n        for(std::size_t i=0;i<s.size();++i){if(i&&std::size_t(std::max(s[i],s[i-1])-std::min(s[i],s[i-1]))>max_jump){\n\
    \                while(l<i)touch(s[l++]-'a',false);}\n            touch(s[i]-'a',true);if(i-l+1>len)touch(s[l++]-'a',false);\n\
    \            if(i-l+1==len&&exact==groups){if(ans==std::numeric_limits<U>::max())throw\
    \ std::overflow_error(\"window count\");++ans;}}\n    }return ans;\n}\ninline\
    \ std::size_t shortest_equal_anagram_block_width(std::string_view s){\n    auto\
    \ n=s.size();if(!n)return 0;for(std::size_t w=1;w<n;++w)if(n%w==0){\n        std::array<std::size_t,256>\
    \ first{};for(std::size_t i=0;i<w;++i)++first[static_cast<unsigned char>(s[i])];bool\
    \ ok=true;\n        for(auto j=w;j<n&&ok;j+=w){std::array<std::size_t,256> count{};for(auto\
    \ i=j;i<j+w;++i)++count[static_cast<unsigned char>(s[i])];ok=count==first;}if(ok)return\
    \ w;}\n    return n;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BoundariesAndLetterWindows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BoundariesAndLetterWindows.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\nnamespace\
    \ eez::daily {\n\n// Return input positions, not byte values. A same-byte cross\
    \ swap is legal.\ninline std::optional<std::pair<std::size_t,std::size_t>> one_cross_swap_balancing_alphabets(\n\
    \        std::string_view a,std::string_view b) {\n    std::array<std::size_t,256>\
    \ ac{},bc{},ai{},bi{};\n    int ad=0,bd=0;\n    for(std::size_t i=0;i<a.size();++i){unsigned\
    \ char x=a[i];if(!ac[x]++){ai[x]=i;++ad;}}\n    for(std::size_t i=0;i<b.size();++i){unsigned\
    \ char x=b[i];if(!bc[x]++){bi[x]=i;++bd;}}\n    for(unsigned x=0;x<256;++x) if(ac[x])\
    \ {\n        for(unsigned y=0;y<256;++y) if(bc[y]) {\n            bool ok=x==y\
    \ ? ad==bd : ad-int(ac[x]==1)+int(!ac[y])==bd-int(bc[y]==1)+int(!bc[x]);\n   \
    \         if(ok)return std::pair{ai[x],bi[y]};\n        }\n    }\n    return std::nullopt;\n\
    }\ninline std::pair<std::size_t,std::size_t> shortest_after_matching_end_run_erasures(std::string_view\
    \ s){\n    std::size_t l=0,r=s.size();while(r-l>=2&&s[l]==s[r-1]){\n        char\
    \ c=s[l];while(l<r&&s[l]==c)++l;\n        while(l<r&&s[r-1]==c)--r;\n    }return\
    \ {l,r};\n}\ninline std::optional<std::pair<std::size_t,std::size_t>> largest_fragment_among_k_pieces(std::string_view\
    \ s,std::size_t k){\n    auto n=s.size();if(!k||k>n)return {};\n    if(k==1)return\
    \ std::pair<std::size_t,std::size_t>{0,n};\n    std::size_t i=0,j=1,d=0;while(j+d<n){auto\
    \ a=static_cast<unsigned char>(s[i+d]),b=static_cast<unsigned char>(s[j+d]);\n\
    \        if(a==b){++d;continue;}if(a<b){i=std::max(i+d+1,j);j=i+1;}else j+=d+1;d=0;}\n\
    \    return std::pair{i,i+std::min(n-i,n-k+1)};\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_three_literal_gap_match(std::string_view s,std::string_view left,\n\
    \                                                                            \
    \            std::string_view middle,std::string_view right){\n    auto a=kmp_occurrences(s,left),b=kmp_occurrences(s,middle),c=kmp_occurrences(s,right);std::size_t\
    \ x=0,y=0;\n    std::optional<std::pair<std::size_t,std::size_t>> ans;for(auto\
    \ j:b){\n        while(x<a.size()&&a[x]+left.size()<=j)++x;\n        while(y<c.size()&&c[y]<j+middle.size())++y;\n\
    \        if(x&&y<c.size()){auto l=a[x-1],r=c[y]+right.size();if(!ans||r-l<ans->second-ans->first||(r-l==ans->second-ans->first&&l<ans->first))ans=std::pair{l,r};}\n\
    \    }return ans;\n}\ninline std::uint64_t count_decimal_substrings_divisible_by_last_digit(std::string_view\
    \ s){\n    using U=std::uint64_t;U ans=0;std::array<std::array<U,9>,10> dp{};\n\
    \    for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument(\"decimal digits\
    \ required\");unsigned d=c-'0';\n        for(unsigned m=1;m<=9;++m){std::array<U,9>\
    \ row{};row[d%m]=1;\n            for(unsigned r=0;r<m;++r)row[(10*r+d)%m]+=dp[m][r];\n\
    \            dp[m]=row;}\n        if(d){if(dp[d][0]>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"substring count\");ans+=dp[d][0];}}\n    return ans;\n\
    }\ninline std::uint64_t count_legal_initial_swap_name_pairs(const std::vector<std::string>&\
    \ names){\n    using U=std::uint64_t;std::map<std::string,std::uint32_t> mask;std::array<U,26>\
    \ totals{};std::array<std::array<U,26>,26> both{};\n    for(auto& s:names){if(s.empty()||s[0]<'a'||s[0]>'z')throw\
    \ std::invalid_argument(\"nonempty name with lowercase initial required\");\n\
    \        unsigned c=s[0]-'a';auto& v=mask[s.substr(1)];if(v&(1u<<c))throw std::invalid_argument(\"\
    duplicate input name\");v|=1u<<c;++totals[c];}\n    for(auto& [suffix,v]:mask){(void)suffix;for(auto\
    \ x=v;x;x&=x-1){auto i=std::countr_zero(x);for(auto y=x&(x-1);y;y&=y-1)++both[i][std::countr_zero(y)];}}\n\
    \    U ans=0;for(int i=0;i<26;++i)for(int j=i+1;j<26;++j){auto a=totals[i]-both[i][j],b=totals[j]-both[i][j];\n\
    \        if(a&&b>((std::numeric_limits<U>::max()-ans)/2)/a)throw std::overflow_error(\"\
    naming pairs\");\n        ans+=2*a*b;}\n    return ans;\n}\nstruct DisjointPalindromeEmbeddings\
    \ {std::size_t product;std::vector<std::size_t> left,right;};\ninline DisjointPalindromeEmbeddings\
    \ maximum_disjoint_subsequence_palindrome_product(std::string_view s,unsigned\
    \ max_n=21){\n    auto n=s.size();if(n>max_n||n>24)throw std::length_error(\"\
    subset DP length cap\");\n    using M=std::uint32_t;M lim=M(1)<<n;std::vector<bool>\
    \ pal(lim);pal[0]=true;std::vector<M> best(lim);\n    for(M m=1;m<lim;++m){auto\
    \ l=std::countr_zero(m);int r=int(std::bit_width(m))-1;pal[m]=(l==r)||(s[l]==s[r]&&pal[m^(M(1)<<l)^(M(1)<<r)]);\n\
    \        if(pal[m])best[m]=m;else for(M v=m;v;v&=v-1){auto p=best[m^(v&(~v+1))];if(std::popcount(p)>std::popcount(best[m]))best[m]=p;}}\n\
    \    M x=0,y=0;std::size_t top=0;for(M m=1;m<lim;++m)if(pal[m]){M q=best[(lim-1)^m];auto\
    \ score=std::size_t(std::popcount(m))*std::popcount(q);if(score>top){top=score;x=m;y=q;}}\n\
    \    DisjointPalindromeEmbeddings out{top,{},{}};for(std::size_t i=0;i<n;++i){if(x>>i&1)out.left.push_back(i);if(y>>i&1)out.right.push_back(i);}return\
    \ out;\n}\ninline std::pair<std::size_t,std::size_t> longest_window_without_dictionary_factor(std::string_view\
    \ s,const std::vector<std::string>& forbidden){\n    AhoCorasick ac(forbidden);std::vector<std::size_t>\
    \ shortest(ac.states(),s.npos);for(std::size_t i=0;i<forbidden.size();++i)shortest[ac.terminal_state(i)]=std::min(shortest[ac.terminal_state(i)],forbidden[i].size());\n\
    \    for(int v:ac.bfs_order())if(v)shortest[v]=std::min(shortest[v],shortest[ac.failure(v)]);\n\
    \    std::pair<std::size_t,std::size_t> best{0,0};std::size_t l=0;int v=0;for(std::size_t\
    \ j=0;j<s.size();++j){\n        v=ac.advance(v,s[j]);auto h=shortest[v];if(!h)continue;\n\
    \        if(h!=s.npos)l=std::max(l,j+2-h);\n        if(j+1-l>best.second-best.first)best={l,j+1};}return\
    \ best;\n}\nclass LongestSuffixDictionaryChoice {\n    struct Node{std::array<std::size_t,26>\
    \ child{};std::size_t len=std::string::npos,id=std::string::npos;};std::vector<Node>\
    \ nodes_{1};\npublic:\n    explicit LongestSuffixDictionaryChoice(const std::vector<std::string>&\
    \ words){\n        for(std::size_t i=0;i<words.size();++i){auto& s=words[i];std::size_t\
    \ v=0;auto offer=[&](){if(s.size()<nodes_[v].len){nodes_[v].len=s.size();nodes_[v].id=i;}};offer();\n\
    \            for(auto it=s.rbegin();it!=s.rend();++it){if(*it<'a'||*it>'z')throw\
    \ std::invalid_argument(\"lowercase dictionary\");int d=*it-'a';auto w=nodes_[v].child[d];\n\
    \                if(!w){w=nodes_.size();nodes_.emplace_back();nodes_[v].child[d]=w;}v=w;offer();}}}\n\
    \    std::optional<std::size_t> choose(std::string_view s)const{if(s.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"lowercase\
    \ query\");\n        std::size_t v=0;for(auto it=s.rbegin();it!=s.rend();++it){auto\
    \ j=nodes_[v].child[*it-'a'];if(!j)break;v=j;}\n        if(nodes_[v].id==s.npos)return\
    \ {};\n        return nodes_[v].id;}\n};\ninline std::uint64_t count_uniform_repetitions_with_local_jumps(std::string_view\
    \ s,std::size_t k,unsigned max_jump=2){\n    if(!k||s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase word and positive repeat count\
    \ required\");\n    using U=std::uint64_t;U ans=0;for(std::size_t groups=1;groups<=26&&groups<=s.size()/k;++groups){\n\
    \        auto len=groups*k;std::array<std::size_t,26> count{};std::size_t exact=0,l=0;\n\
    \        auto touch=[&](unsigned c,bool add){auto& z=count[c];exact-=z==k;if(add)++z;else\
    \ --z;exact+=z==k;};\n        for(std::size_t i=0;i<s.size();++i){if(i&&std::size_t(std::max(s[i],s[i-1])-std::min(s[i],s[i-1]))>max_jump){\n\
    \                while(l<i)touch(s[l++]-'a',false);}\n            touch(s[i]-'a',true);if(i-l+1>len)touch(s[l++]-'a',false);\n\
    \            if(i-l+1==len&&exact==groups){if(ans==std::numeric_limits<U>::max())throw\
    \ std::overflow_error(\"window count\");++ans;}}\n    }return ans;\n}\ninline\
    \ std::size_t shortest_equal_anagram_block_width(std::string_view s){\n    auto\
    \ n=s.size();if(!n)return 0;for(std::size_t w=1;w<n;++w)if(n%w==0){\n        std::array<std::size_t,256>\
    \ first{};for(std::size_t i=0;i<w;++i)++first[static_cast<unsigned char>(s[i])];bool\
    \ ok=true;\n        for(auto j=w;j<n&&ok;j+=w){std::array<std::size_t,256> count{};for(auto\
    \ i=j;i<j+w;++i)++count[static_cast<unsigned char>(s[i])];ok=count==first;}if(ok)return\
    \ w;}\n    return n;\n}\n}\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/BoundariesAndLetterWindows.hpp
  requiredBy:
  - tests/sequence_text2_19_samples.cpp
  - tests/sequence_text2_19.cpp
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BoundariesAndLetterWindows.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u4E21\u7AEF\u7DE8\u96C6\u30FB\u8F9E\u66F8\u5236\u7D04\
  \u3068\u90E8\u5206\u5217\u914D\u7F6E"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-erase-uniform-pairs-of-end-blocks"></a>

互換用の見出しです。現在のカタログでは [統合先の解説](ConstrainedWordErases.hpp.html#uniform-double-ended-peeling) に一本化しています。旧APIとこのリンク先は引き続き使えます。

## 両端から同じ文字の非空ブロックを消して最短にする

語に対し、同じ文字だけでできた左右の非空な端ブロックを互いに重ならないように一つずつ選び同時に消す操作で、残る語長を最小にする。

- **API:** `shortest_after_matching_end_run_erasures(s)`。空語・1字にも対応。削り切れる場合は空区間。
- **根拠:** 両端が同字で途中に異字がある場合、片側のrunを残したままではその次の種類同士を消せない。従って左右のrunを全て消す選択が最適。残りが1色なら長さ2以上で両側に分けて全部消せる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-greatest-fragment-of-any-k-cut"></a>

## 指定個数への全分割で現れうる最大の1片を選ぶ

語と正の個数に対し、非空の連続片へその個数ちょうどに切り分けたとき、いずれかの分割で得られる辞書順最大の片を求める。

- **API:** `largest_fragment_among_k_pieces(s,k)`。符号なしバイト順。候補が同じ綴りなら任意の有効区間。
- **根拠:** $k=1$ の場合は全文。そうでない場合、各開始位置から採れる最長片は、接尾辞を $N-k+1$ 字で切ったもの。この長さでの切詰めは辞書順を逆転させない。二候補の不一致までの一致区間をまとめて飛ばす最大接尾辞法で最良の開始位置を得る。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-minimum-span-three-ordered-literals"></a>

## 3個のリテラルが順に非重複で現れる最短区間を求める

語と順序付きの3リテラルに対し、それぞれの出現がこの順で重ならず、両方の間隙を任意長としてよいときの最短区間を求める。

- **API:** `shortest_three_literal_gap_match(s,left,middle,right)`。各片は空でもよい。全て空なら先頭の空区間。
- **根拠:** 中央片の出現ごとに、左片のうち最後に置けるものと右片のうち最初に置けるものが最短。KMPの三つの昇順出現列を単調ポインタで結び付ける。
- **計算量:** パターン総長 $P$ に対して $O(N+P)$ 時間・空間。

<a id="text-count-divisible-by-terminal-decimal-digit"></a>

## 末尾の非零桁で割り切れる十進区間を数える

十進語に対し、部分文字列の末尾の桁が非零かつその桁で表記値が割り切れる区間の個数を求める。

- **API:** `count_decimal_substrings_divisible_by_last_digit(s)`。先頭0を含む区間も区間位置ごとに数える。答えがuint64を超えれば overflow_error。
- **根拠:** 法1から9ごとに、現在位置で終わる各剰余の区間数を保つ。桁 $d$ を加えると剰余は $(10r+d)\bmod m$ に移り、長さ1の区間も始まる。末尾桁の法で剰余0だけを答えに加える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間（十進で45剰余状態）。

<a id="text-swap-word-initials-to-new-names"></a>

## 二語の頭文字を交換して両方とも未登録になる順序対を数える

相異なる名前の集合に対し、二つの名前の頭文字を交換するとどちらも元集合にない名前になる順序付きの選び方を求める。

- **API:** `count_legal_initial_swap_name_pairs(names)`。各名前は非空で頭文字は英小文字。重複した入力はエラー。
- **根拠:** 接尾辞ごとに、それを持つ頭文字の集合を集める。二つの頭文字を固定したら両者に共通の接尾辞は使えず、片方にだけある接尾辞同士の選択は独立。積を両順序分足す。
- **計算量:** 語数 $M$、異なる接尾辞数 $D$、最長語長 $L$ に対し $O(ML\log(M+2)+26^2D)$ 時間、文字保存を含め $O(ML+26^2)$ 空間。

<a id="text-pack-two-disjoint-palindromic-embeddings"></a>

## 互いに文字位置を使い回さない二つの回文部分列の長さ積を最大化する

語に対し、共通の添字を使わない二つの回文部分列を採るとき、長さの積の最大値を求める。

- **API:** `maximum_disjoint_subsequence_palindrome_product(s,max_n)`。既定長上限21、絶対上限24。入力が短く2列を採れないときは0。
- **根拠:** 各ビット集合が表す語について両端とその内側から回文性を求める。各集合に含まれる最長回文部分集合も小さい方から更新する。1本目の回文集合を固定し補集合の最長回文と組にする。
- **計算量:** $O(N2^N)$ 時間、$O(2^N)$ 空間。

<a id="text-longest-window-avoiding-any-dictionary-entry"></a>

英小文字専用のこのAPIに加え、一般のバイト列向けの[別実装と旧API](ForbiddenWordWindowsAndMirrorBatches.hpp.html#text-longest-factor-free-of-a-forbidden-dictionary)も利用できます。

## 禁止辞書のいずれも部分語に含まない最長の連続区間を返す

英小文字列と英小文字の禁止語一覧に対し、禁止語を含まない最長の連続部分文字列を求める。

- **API:** `longest_window_without_dictionary_factor(s,forbidden)`。空の禁止語があれば正長の有効区間なしとして空区間を返す。
- **根拠:** Aho–Corasick の各状態で、その失敗祖先にある最短禁止語の長さを事前に求める。右端を伸ばすたび最も遅い禁止語の開始位置より左端を先に進める。それ以外の左端制限は既に単調に保たれている。
- **計算量:** 状態数 $V$、辞書総長 $T$、語数 $M$ として $O(N+T+M+26V)$ 時間、$O(M+26V)$ 空間。

<a id="text-suffix-best-dictionary-entry"></a>

## 最長の接尾辞を共有し同点なら最短の辞書語を選ぶ

辞書と問い合わせ語に対し、共通接尾辞長が最大で、次に辞書語長が最小、最後に元添字が最小の候補を求める。

- **API:** `LongestSuffixDictionaryChoice(words); choose(s)`。英小文字。空語も登録・照会できる。
- **根拠:** 逆順トライの各節に、その部分木で最短かつ最初の候補を保存する。問い合わせの末尾から到達した最深節は最大の共通接尾辞長に対応し、保持された候補が残りの優先順も満たす。
- **計算量:** 総語長 $T$、語数 $M$、節数 $V$ に対し構築 $O(T+M+26V)$ 時間・$O(26V)$ 空間。照会は語長に線形。

<a id="text-complete-windows-with-local-letter-limit"></a>

## 各出現文字が同じ指定回数で近接字の飛び幅も小さい区間を数える

英小文字列と正整数に対し、区間内の各文字種がちょうど指定回数現れ、隣接文字の順位差も上限以下である区間数を求める。

- **API:** `count_uniform_repetitions_with_local_jumps(s,k,max_jump)`。順位はaからzの0–25。飛び幅上限の既定値2。
- **根拠:** 文字種数 $d$ を固定すると長さは $dk$。飛び幅が大きすぎる隣接辺を越えずにその長さの窓を走査し、頻度がちょうど $k$ の文字種数が $d$ なら、他の文字を置く余地はなく条件が成立する。
- **計算量:** $O(26N)$ 時間、$O(26)$ 空間。

<a id="text-minimum-width-of-anagram-tiles"></a>

## 等幅に切った全ブロックの文字袋が一致する最小幅を求める

語に対し、同じ長さの連続ブロックに切り分けると全て互いにアナグラムになる最小のブロック幅を求める。

- **API:** `shortest_equal_anagram_block_width(s)`。バイト単位。全体を1枚にする幅は非空なら常に有効。
- **根拠:** 候補は全長の約数だけ。小さい順に先頭ブロックの頻度を他の各ブロックと比較し、一致した最初の幅を返す。
- **計算量:** $D$ を長さの約数数として $O(256ND)$ 時間、$O(256)$ 空間。

<a id="text-equalize-distinct-letter-counts-by-one-cross-swap"></a>

## 二語の間で一字ずつ交換し文字種数を等しくする

二つのバイト列から一字ずつ選び、一度だけ交換する。交換後の二列の異なる文字数が等しくなる位置の組を求める。

- **API:** `one_cross_swap_balancing_alphabets(a,b)`。0始まりの位置対。実現不能または一方が空ならなし。同じ値の文字同士の交換も一手。全てのバイト値に対応する。
- **根拠:** 交換で文字種数が変わるのは、最後の一個を失う種類と、元々なかった種類を得る場合だけ。両語に出現する種類の各組を試し、同字は変化なしとして別に扱う。代表として各字の最初の出現位置を返せばよい。
- **計算量:** 固定バイト alphabet で $O(N+M+256^2)$ 時間・$O(256)$ 空間。
- **出典:** [LC2531](https://leetcode.com/problems/make-number-of-distinct-characters-equal/)。

## 使用例

~~~cpp
#include "daily/string/BoundariesAndLetterWindows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_cross_swap_balancing_alphabets("abcc","aab"));
    auto r=shortest_after_matching_end_run_erasures("cabaabac"); assert(r.first==r.second);
    assert(largest_fragment_among_k_pieces("dbca",2)->second==3);
    assert(shortest_three_literal_gap_match("xxabca","a","b","c")->first==2);
    assert(count_decimal_substrings_divisible_by_last_digit("12936")==11);
    assert(count_legal_initial_swap_name_pairs({"coffee","donuts","time","toffee"})==6);
    assert(maximum_disjoint_subsequence_palindrome_product("bb").product==1);
    auto q=longest_window_without_dictionary_factor("abcdef",{"cd"}); assert(q.second-q.first==3);
    assert(LongestSuffixDictionaryChoice({"abcd","bcd","xbcd"}).choose("cd")==1);
    assert(count_uniform_repetitions_with_local_jumps("igigee",2)==3);
    assert(shortest_equal_anagram_block_width("abba")==2);
}
~~~
