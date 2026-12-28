---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/BoundariesAndLetterWindows.hpp
    title: "\u6587\u5B57\u5217\u306E\u4E21\u7AEF\u7DE8\u96C6\u30FB\u8F9E\u66F8\u5236\
      \u7D04\u3068\u90E8\u5206\u5217\u914D\u7F6E"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ w;}\n    return n;\n}\n}\n#line 2 \"tests/sequence_text2_19.cpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S&s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void ranges(){\n    words(\"\
    abc\",7,[](auto s){\n        std::set<S> seen{s};W q{s};std::size_t min=s.size();for(std::size_t\
    \ z=0;z<q.size();++z){auto w=q[z];\n            for(std::size_t l=1;l<w.size()&&w[l-1]==w.front();++l)for(auto\
    \ r=w.size();r>l;){--r;if(w[r]!=w.front())break;\n                auto t=w.substr(l,r-l);min=std::min(min,t.size());if(seen.insert(t).second)q.push_back(t);}}\n\
    \        auto [l,r]=shortest_after_matching_end_run_erasures(s);assert(r-l==min&&seen.contains(s.substr(l,r-l)));++tests;\n\
    \        for(std::size_t k=1;k<=s.size();++k){S best;unsigned count=1u<<(s.size()-1);for(unsigned\
    \ m=0;m<count;++m)if(std::size_t(std::popcount(m))+1==k){\n            std::size_t\
    \ p=0;for(std::size_t i=0;i<s.size();++i)if((m>>i&1)||i+1==s.size()){best=std::max(best,s.substr(p,i+1-p));p=i+1;}}\n\
    \            auto v=largest_fragment_among_k_pieces(s,k);assert(v&&s.substr(v->first,v->second-v->first)==best);++tests;}\n\
    \        auto sorted=[](S t){std::sort(t.begin(),t.end());return t;};std::size_t\
    \ best=s.size();\n        for(std::size_t w=1;w<s.size();++w)if(s.size()%w==0){auto\
    \ b=sorted(s.substr(0,w));bool ok=true;for(std::size_t i=w;i<s.size();i+=w)if(sorted(s.substr(i,w))!=b)ok=false;if(ok){best=w;break;}}\n\
    \        assert(shortest_equal_anagram_block_width(s)==best);++tests;\n    });\n\
    \    W blocks{\"\",\"a\",\"b\",\"ab\",\"aa\",\"bab\"};words(\"ab\",6,[&](auto\
    \ s){for(auto& a:blocks)for(auto& b:blocks)for(auto& c:blocks){\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;for(std::size_t len=0;len<=s.size()&&!best;++len)for(std::size_t l=0;l+len<=s.size()&&!best;++l){\n\
    \            auto w=s.substr(l,len);if(w.size()<a.size()+b.size()+c.size()||!w.starts_with(a)||!w.ends_with(c))continue;\n\
    \            auto mid=w.substr(a.size(),w.size()-a.size()-c.size());if(mid.find(b)!=S::npos)best=std::pair{l,l+len};}\n\
    \        assert(shortest_three_literal_gap_match(s,a,b,c)==best);++tests;}});\n\
    \    words(\"01639\",6,[](auto s){U count=0;for(std::size_t i=0;i<s.size();++i){U\
    \ x=0;for(std::size_t j=i;j<s.size();++j){unsigned d=s[j]-'0';x=10*x+d;count+=d&&x%d==0;}}\n\
    \        assert(count_decimal_substrings_divisible_by_last_digit(s)==count);++tests;});\n\
    }\nstatic void dictionaries(){\n    W pool;words(\"abc\",3,[&](auto s){pool.push_back(s);});std::mt19937\
    \ rng(283);\n    for(int z=0;z<1000;++z){W words;for(unsigned n=rng()%15;n--;)words.push_back(pool[rng()%pool.size()]);LongestSuffixDictionaryChoice\
    \ idx(words);\n        for(auto& w:pool){std::optional<std::size_t> best;std::size_t\
    \ len=0;for(std::size_t i=0;i<words.size();++i){auto& u=words[i];std::size_t k=0;while(k<w.size()&&k<u.size()&&w[w.size()-1-k]==u[u.size()-1-k])++k;\n\
    \            if(!best||k>len||(k==len&&u.size()<words[*best].size())){best=i;len=k;}}assert(idx.choose(w)==best);++tests;}\n\
    \        S text;for(unsigned n=rng()%20;n--;)text+=char('a'+rng()%4);\n      \
    \  std::pair<std::size_t,std::size_t> opt{0,0};for(std::size_t l=0;l<text.size();++l)for(std::size_t\
    \ r=l+1;r<=text.size();++r){auto t=text.substr(l,r-l);bool ok=true;\n        \
    \    for(auto& p:words)if(t.find(p)!=t.npos)ok=false;\n            if(ok&&r-l>opt.second-opt.first)opt={l,r};}\n\
    \        assert(longest_window_without_dictionary_factor(text,words)==opt);++tests;\n\
    \        std::set<S> unique(words.begin(),words.end());unique.erase(\"\");words.assign(unique.begin(),unique.end());std::size_t\
    \ count=0;\n        for(auto& x:words)for(auto& y:words){auto a=x,b=y;std::swap(a[0],b[0]);count+=!unique.contains(a)&&!unique.contains(b);}\n\
    \        assert(count_legal_initial_swap_name_pairs(words)==count);++tests;}\n\
    }\nstatic void pack(){\n    words(\"abc\",6,[](auto s){std::size_t best=0;unsigned\
    \ lim=1u<<s.size();std::vector<bool> good(lim);for(unsigned m=0;m<lim;++m){S w;for(std::size_t\
    \ i=0;i<s.size();++i)if(m>>i&1)w+=s[i];good[m]=pal(w);}\n        for(unsigned\
    \ a=1;a<lim;++a)if(good[a])for(unsigned b=1;b<lim;++b)if(!(a&b)&&good[b])best=std::max(best,std::size_t(std::popcount(a)*std::popcount(b)));\n\
    \        auto p=maximum_disjoint_subsequence_palindrome_product(s);assert(p.product==best&&p.left.size()*p.right.size()==best);\n\
    \        S a,b;std::set<std::size_t> used;for(auto j:p.left){assert(used.insert(j).second);a+=s.at(j);}for(auto\
    \ j:p.right){assert(used.insert(j).second);b+=s.at(j);}assert(pal(a)&&pal(b));++tests;});\n\
    \    words(\"abdf\",6,[](auto s){for(unsigned k=1;k<=4;++k){U count=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){std::array<unsigned,26>\
    \ f{};bool ok=true;\n        for(auto h=i;h<j;++h){++f[s[h]-'a'];if(h>i&&std::abs(s[h]-s[h-1])>2)ok=false;}for(auto\
    \ x:f)if(x&&x!=k)ok=false;count+=ok;}\n        assert(count_uniform_repetitions_with_local_jumps(s,k)==count);++tests;}});\n\
    }\n\nstatic void cross_swap_oracle(){\n    W input;words(\"abc\",4,[&](const S&\
    \ s){input.push_back(s);});\n    input.push_back(S(1,static_cast<char>(255)));input.push_back(S(\"\
    a\\0b\",3));\n    for(const auto& a:input){for(const auto& b:input){\n       \
    \ auto eq=[](const S& x,const S& y){return std::set<char>(x.begin(),x.end()).size()==std::set<char>(y.begin(),y.end()).size();};\n\
    \        auto x=a,y=b;bool ok=false;\n        for(std::size_t i=0;i<a.size();++i){for(std::size_t\
    \ j=0;j<b.size();++j){\n            std::swap(x[i],y[j]);ok|=eq(x,y);std::swap(x[i],y[j]);\n\
    \        }}\n        auto witness=one_cross_swap_balancing_alphabets(a,b);\n \
    \       assert(bool(witness)==ok);if(witness){auto [i,j]=*witness;std::swap(x.at(i),y.at(j));assert(eq(x,y));}\n\
    \        ++tests;\n    }}\n}\nint main(){cross_swap_oracle();ranges();dictionaries();pack();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  code: "#include \"../daily/string/BoundariesAndLetterWindows.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t\
    \ tests;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static void ranges(){\n    words(\"abc\",7,[](auto s){\n        std::set<S> seen{s};W\
    \ q{s};std::size_t min=s.size();for(std::size_t z=0;z<q.size();++z){auto w=q[z];\n\
    \            for(std::size_t l=1;l<w.size()&&w[l-1]==w.front();++l)for(auto r=w.size();r>l;){--r;if(w[r]!=w.front())break;\n\
    \                auto t=w.substr(l,r-l);min=std::min(min,t.size());if(seen.insert(t).second)q.push_back(t);}}\n\
    \        auto [l,r]=shortest_after_matching_end_run_erasures(s);assert(r-l==min&&seen.contains(s.substr(l,r-l)));++tests;\n\
    \        for(std::size_t k=1;k<=s.size();++k){S best;unsigned count=1u<<(s.size()-1);for(unsigned\
    \ m=0;m<count;++m)if(std::size_t(std::popcount(m))+1==k){\n            std::size_t\
    \ p=0;for(std::size_t i=0;i<s.size();++i)if((m>>i&1)||i+1==s.size()){best=std::max(best,s.substr(p,i+1-p));p=i+1;}}\n\
    \            auto v=largest_fragment_among_k_pieces(s,k);assert(v&&s.substr(v->first,v->second-v->first)==best);++tests;}\n\
    \        auto sorted=[](S t){std::sort(t.begin(),t.end());return t;};std::size_t\
    \ best=s.size();\n        for(std::size_t w=1;w<s.size();++w)if(s.size()%w==0){auto\
    \ b=sorted(s.substr(0,w));bool ok=true;for(std::size_t i=w;i<s.size();i+=w)if(sorted(s.substr(i,w))!=b)ok=false;if(ok){best=w;break;}}\n\
    \        assert(shortest_equal_anagram_block_width(s)==best);++tests;\n    });\n\
    \    W blocks{\"\",\"a\",\"b\",\"ab\",\"aa\",\"bab\"};words(\"ab\",6,[&](auto\
    \ s){for(auto& a:blocks)for(auto& b:blocks)for(auto& c:blocks){\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;for(std::size_t len=0;len<=s.size()&&!best;++len)for(std::size_t l=0;l+len<=s.size()&&!best;++l){\n\
    \            auto w=s.substr(l,len);if(w.size()<a.size()+b.size()+c.size()||!w.starts_with(a)||!w.ends_with(c))continue;\n\
    \            auto mid=w.substr(a.size(),w.size()-a.size()-c.size());if(mid.find(b)!=S::npos)best=std::pair{l,l+len};}\n\
    \        assert(shortest_three_literal_gap_match(s,a,b,c)==best);++tests;}});\n\
    \    words(\"01639\",6,[](auto s){U count=0;for(std::size_t i=0;i<s.size();++i){U\
    \ x=0;for(std::size_t j=i;j<s.size();++j){unsigned d=s[j]-'0';x=10*x+d;count+=d&&x%d==0;}}\n\
    \        assert(count_decimal_substrings_divisible_by_last_digit(s)==count);++tests;});\n\
    }\nstatic void dictionaries(){\n    W pool;words(\"abc\",3,[&](auto s){pool.push_back(s);});std::mt19937\
    \ rng(283);\n    for(int z=0;z<1000;++z){W words;for(unsigned n=rng()%15;n--;)words.push_back(pool[rng()%pool.size()]);LongestSuffixDictionaryChoice\
    \ idx(words);\n        for(auto& w:pool){std::optional<std::size_t> best;std::size_t\
    \ len=0;for(std::size_t i=0;i<words.size();++i){auto& u=words[i];std::size_t k=0;while(k<w.size()&&k<u.size()&&w[w.size()-1-k]==u[u.size()-1-k])++k;\n\
    \            if(!best||k>len||(k==len&&u.size()<words[*best].size())){best=i;len=k;}}assert(idx.choose(w)==best);++tests;}\n\
    \        S text;for(unsigned n=rng()%20;n--;)text+=char('a'+rng()%4);\n      \
    \  std::pair<std::size_t,std::size_t> opt{0,0};for(std::size_t l=0;l<text.size();++l)for(std::size_t\
    \ r=l+1;r<=text.size();++r){auto t=text.substr(l,r-l);bool ok=true;\n        \
    \    for(auto& p:words)if(t.find(p)!=t.npos)ok=false;\n            if(ok&&r-l>opt.second-opt.first)opt={l,r};}\n\
    \        assert(longest_window_without_dictionary_factor(text,words)==opt);++tests;\n\
    \        std::set<S> unique(words.begin(),words.end());unique.erase(\"\");words.assign(unique.begin(),unique.end());std::size_t\
    \ count=0;\n        for(auto& x:words)for(auto& y:words){auto a=x,b=y;std::swap(a[0],b[0]);count+=!unique.contains(a)&&!unique.contains(b);}\n\
    \        assert(count_legal_initial_swap_name_pairs(words)==count);++tests;}\n\
    }\nstatic void pack(){\n    words(\"abc\",6,[](auto s){std::size_t best=0;unsigned\
    \ lim=1u<<s.size();std::vector<bool> good(lim);for(unsigned m=0;m<lim;++m){S w;for(std::size_t\
    \ i=0;i<s.size();++i)if(m>>i&1)w+=s[i];good[m]=pal(w);}\n        for(unsigned\
    \ a=1;a<lim;++a)if(good[a])for(unsigned b=1;b<lim;++b)if(!(a&b)&&good[b])best=std::max(best,std::size_t(std::popcount(a)*std::popcount(b)));\n\
    \        auto p=maximum_disjoint_subsequence_palindrome_product(s);assert(p.product==best&&p.left.size()*p.right.size()==best);\n\
    \        S a,b;std::set<std::size_t> used;for(auto j:p.left){assert(used.insert(j).second);a+=s.at(j);}for(auto\
    \ j:p.right){assert(used.insert(j).second);b+=s.at(j);}assert(pal(a)&&pal(b));++tests;});\n\
    \    words(\"abdf\",6,[](auto s){for(unsigned k=1;k<=4;++k){U count=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){std::array<unsigned,26>\
    \ f{};bool ok=true;\n        for(auto h=i;h<j;++h){++f[s[h]-'a'];if(h>i&&std::abs(s[h]-s[h-1])>2)ok=false;}for(auto\
    \ x:f)if(x&&x!=k)ok=false;count+=ok;}\n        assert(count_uniform_repetitions_with_local_jumps(s,k)==count);++tests;}});\n\
    }\n\nstatic void cross_swap_oracle(){\n    W input;words(\"abc\",4,[&](const S&\
    \ s){input.push_back(s);});\n    input.push_back(S(1,static_cast<char>(255)));input.push_back(S(\"\
    a\\0b\",3));\n    for(const auto& a:input){for(const auto& b:input){\n       \
    \ auto eq=[](const S& x,const S& y){return std::set<char>(x.begin(),x.end()).size()==std::set<char>(y.begin(),y.end()).size();};\n\
    \        auto x=a,y=b;bool ok=false;\n        for(std::size_t i=0;i<a.size();++i){for(std::size_t\
    \ j=0;j<b.size();++j){\n            std::swap(x[i],y[j]);ok|=eq(x,y);std::swap(x[i],y[j]);\n\
    \        }}\n        auto witness=one_cross_swap_balancing_alphabets(a,b);\n \
    \       assert(bool(witness)==ok);if(witness){auto [i,j]=*witness;std::swap(x.at(i),y.at(j));assert(eq(x,y));}\n\
    \        ++tests;\n    }}\n}\nint main(){cross_swap_oracle();ranges();dictionaries();pack();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  dependsOn:
  - daily/string/BoundariesAndLetterWindows.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_19.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_19.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_19.cpp
- /library/tests/sequence_text2_19.cpp.html
title: tests/sequence_text2_19.cpp
---
