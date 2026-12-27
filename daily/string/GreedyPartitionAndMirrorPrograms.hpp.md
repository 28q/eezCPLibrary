---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_27.cpp
    title: tests/sequence_text2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_27_samples.cpp
    title: tests/sequence_text2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/GreedyPartitionAndMirrorPrograms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/GreedyPartitionAndMirrorPrograms.hpp
  bundledCode: "#line 2 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/GreedyPartitionAndMirrorPrograms.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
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
    #line 6 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n#include <array>\n\
    #include <bit>\n#line 9 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#line 17 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\
    \nnamespace eez::daily {\nstruct GreedyPartitionSingleSubstitution {std::size_t\
    \ pieces;std::optional<std::pair<std::size_t,char>> edit;};\ninline GreedyPartitionSingleSubstitution\
    \ maximize_greedy_alphabet_pieces_after_one_edit(std::string_view s,int k){\n\
    \    if(k<1||k>26)throw std::invalid_argument(\"alphabet limit\");\n    using\
    \ Mask=std::uint32_t;auto bit=[](int c){return Mask{1}<<c;};auto n=s.size();\n\
    \    std::vector<Mask> used(n+1);std::vector<std::size_t> closed(n+1),suffix(n+1);for(std::size_t\
    \ i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ word\");\n        auto m=used[i]|bit(c-'a');bool extra=std::popcount(m)>k;closed[i+1]=closed[i]+extra;used[i+1]=extra?bit(c-'a'):m;}\n\
    \    GreedyPartitionSingleSubstitution out{closed[n]+(n!=0),{}};std::array<std::pair<std::size_t,int>,26>\
    \ next;for(int c=0;c<26;++c)next[c]={n,c};\n    for(auto i=n;i-- >0;){auto boundary=[&](Mask\
    \ mask){int left=k-std::popcount(mask);for(auto [at,c]:next){if(at==n)break;\n\
    \                if(!(mask&bit(c))&&left--==0)return at;}return n;};\n       \
    \ for(int c=0;c<26;++c){auto m=used[i]|bit(c);bool close=std::popcount(m)>k;if(close)m=bit(c);auto\
    \ b=boundary(m);\n            auto value=closed[i]+close+1+suffix[b];if(value>out.pieces)out={value,std::pair{i,char('a'+c)}};}\n\
    \        suffix[i]=1+suffix[boundary(bit(s[i]-'a'))];auto it=std::find_if(next.begin(),next.end(),[&](auto\
    \ v){return v.second==s[i]-'a';});\n        std::rotate(next.begin(),it,it+1);next[0].first=i;}return\
    \ out;\n}\nclass BinaryMinorityWindowCountIndex {\n    std::vector<std::size_t>\
    \ end_;std::vector<std::uint64_t> sums_;\n    static std::uint64_t triangle(std::size_t\
    \ len){using U=std::uint64_t;U a=len,b=len;if(a%2){b=b/2+1;}else{a/=2;++b;}\n\
    \        if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"\
    window count\");\n        return a*b;}\npublic:\n    BinaryMinorityWindowCountIndex(std::string_view\
    \ s,std::size_t k):end_(s.size()),sums_(s.size()+1){std::array<std::size_t,2>\
    \ cnt{};std::size_t l=0;\n        for(std::size_t r=0;r<s.size();++r){if(s[r]!='0'&&s[r]!='1')throw\
    \ std::invalid_argument(\"binary word\");++cnt[s[r]-'0'];while(std::min(cnt[0],cnt[1])>k){end_[l]=r;--cnt[s[l++]-'0'];}\n\
    \            // The sum is used modulo 2^64 only to obtain differences. The public\
    \ domain below ensures exact queries.\n            sums_[r+1]=sums_[r]+r-l+1;}\n\
    \        while(l<s.size())end_[l++]=s.size();\n        (void)triangle(s.size());}\n\
    \    std::uint64_t count(std::size_t l,std::size_t r)const{if(l>r||r>end_.size())throw\
    \ std::out_of_range(\"window\");if(l==r)return 0;\n        auto j=std::min(r,end_[l]);return\
    \ triangle(j-l)+(sums_[r]-sums_[j]);}\n};\nstruct CyclicAlphabetBudgetPlan {std::string\
    \ word;std::size_t used;};\ninline CyclicAlphabetBudgetPlan least_word_with_local_cyclic_budget(std::string\
    \ s,std::size_t budget){auto initial=budget;\n    for(char& c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");int x=c-'a';std::size_t to_a=std::min(x,26-x);\n\
    \        if(to_a<=budget){c='a';budget-=to_a;}else{c=char(c-budget);budget=0;}}\n\
    \    return {std::move(s),initial-budget};\n}\ninline std::uint64_t minimum_directional_letter_walk_cost(std::string_view\
    \ s,std::string_view t,const std::array<std::uint64_t,26>& forward,const std::array<std::uint64_t,26>&\
    \ back){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(s.size()!=t.size())throw\
    \ std::invalid_argument(\"equal length\");struct V{U cost=0;bool overflow=false;};std::array<std::array<V,26>,26>\
    \ best{};\n    for(int a=0;a<26;++a){for(int dir:{1,-1}){V v;int cur=a;for(int\
    \ j=1;j<26;++j){auto w=dir==1?forward[cur]:back[cur];if(w>lim-v.cost)v.overflow=true;else\
    \ v.cost+=w;cur=(cur+dir+26)%26;\n                if(dir==1||(!v.overflow&&(best[a][cur].overflow||v.cost<best[a][cur].cost)))best[a][cur]=v;}}}\n\
    \    U ans=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z'||t[i]<'a'||t[i]>'z')throw\
    \ std::invalid_argument(\"lowercase words\");auto v=best[s[i]-'a'][t[i]-'a'];\n\
    \        if(v.overflow||v.cost>lim-ans)throw std::overflow_error(\"total letter\
    \ costs\");\n        ans+=v.cost;}return ans;\n}\ninline std::uint32_t count_two_uniform_append_words(std::size_t\
    \ low,std::size_t high,std::size_t zeros,std::size_t ones,std::uint32_t mod=1000000007){\n\
    \    if(!mod||!zeros||!ones||low>high)throw std::invalid_argument(\"bounds, block\
    \ widths or modulus\");\n    if(high==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"length\");\n    std::vector<std::uint32_t> dp(high+1);dp[0]=1%mod;std::uint64_t\
    \ ans=low?0:dp[0];for(std::size_t n=1;n<=high;++n){\n        std::uint64_t value=n>=zeros?dp[n-zeros]:0;if(n>=ones)value+=dp[n-ones];dp[n]=std::uint32_t(value%mod);if(n>=low)ans=(ans+dp[n])%mod;}return\
    \ std::uint32_t(ans);\n}\ninline std::string reduce_decimal_digit_sum_blocks(std::string\
    \ s,std::size_t k){\n    if(k<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"width >=2 and decimal digits\");\n    while(s.size()>k){std::string\
    \ t;for(std::size_t i=0;i<s.size();){auto n=std::min(k,s.size()-i);std::uint64_t\
    \ sum=0;for(std::size_t j=0;j<n;++j){auto d=unsigned(s[i++]-'0');if(d>std::numeric_limits<std::uint64_t>::max()-sum)throw\
    \ std::overflow_error(\"block sum\");sum+=d;}t+=std::to_string(sum);}s=std::move(t);}return\
    \ s;\n}\ninline std::string least_word_after_neighbor_letter_pair_removals(std::string_view\
    \ s){\n    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters\");\n    auto near=[](char a,char b){int d=std::max(a,b)-std::min(a,b);return\
    \ d==1||d==25;};\n    auto n=s.size();std::vector<std::vector<bool>> empty(n+1,std::vector<bool>(n+1));std::vector<std::string>\
    \ best(n+1);empty[n][n]=true;\n    for(auto i=n;i-- >0;){empty[i][i]=true;best[i]=s[i]+best[i+1];for(std::size_t\
    \ j=i+1;j<n;j+=2)if(empty[i+1][j]&&near(s[i],s[j])){\n            best[i]=std::min(best[i],best[j+1]);for(std::size_t\
    \ r=j+1;r<=n;r+=2)if(empty[j+1][r])empty[i][r]=true;}}\n    return best[0];\n\
    }\ninline std::size_t longest_palindrome_by_two_contiguous_factors(std::string_view\
    \ s,std::string_view t){\n    auto starts=[](const std::string_view w){auto n=w.size();Manacher\
    \ m(w);std::vector<std::size_t> longest(n+1);for(std::size_t i=0;i<n;++i){auto\
    \ x=m.odd()[i],y=m.even()[i];\n            auto& a=longest[i+1-x];a=std::max(a,2*x-1);auto&\
    \ b=longest[i-y];b=std::max(b,2*y);}\n        for(std::size_t i=1;i<n;++i)if(longest[i-1]>=2)longest[i]=std::max(longest[i],longest[i-1]-2);\n\
    \        return longest;};\n    auto rev=std::string(t.rbegin(),t.rend());auto\
    \ a=starts(s),b=starts(rev);auto m=rev.size();auto best=std::max(*std::max_element(a.begin(),a.end()),*std::max_element(b.begin(),b.end()));\n\
    \    std::vector<std::size_t> row(m+1),next(m+1);for(auto i=s.size();i-- >0;){for(std::size_t\
    \ j=0;j<m;++j){row[j]=0;if(s[i]==rev[j]){\n                row[j]=2+std::max({a[i+1],b[j+1],next[j+1]});best=std::max(best,row[j]);}}row.swap(next);}return\
    \ best;\n}\ninline std::optional<std::string> least_word_for_exact_literal_window_mask(std::string_view\
    \ mask,std::string_view pattern){\n    if(mask.find_first_not_of(\"TF\")!=mask.npos||pattern.empty()||pattern.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=pattern.npos)throw std::invalid_argument(\"mask\
    \ or pattern\");\n    auto m=pattern.size();if(m-1>std::numeric_limits<std::size_t>::max()-mask.size())throw\
    \ std::length_error(\"word length\");auto n=mask.size()+m-1;\n    auto pi=prefix_function(pattern);std::vector<std::array<std::size_t,26>>\
    \ go(m);for(std::size_t j=0;j<m;++j)for(int c=0;c<26;++c)go[j][c]=pattern[j]=='a'+c?j+1:(j?go[pi[j-1]][c]:0);\n\
    \    std::vector<std::vector<bool>> can(n+1,std::vector<bool>(m));std::fill(can[n].begin(),can[n].end(),true);\n\
    \    auto next=[&](std::size_t i,std::size_t q,int c){auto v=go[q][c];bool match=v==m,ok=i+1<m||match==(mask[i+1-m]=='T');return\
    \ std::pair{ok,match?pi[m-1]:v};};\n    for(auto i=n;i-- >0;)for(std::size_t q=0;q<m;++q)for(int\
    \ c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){can[i][q]=true;break;}}\n\
    \    if(!can[0][0])return {};\n    std::string w;std::size_t q=0;for(std::size_t\
    \ i=0;i<n;++i)for(int c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){w+=char('a'+c);q=v;break;}}return\
    \ w;\n}\nstruct EqualPositiveFrequencyRepair {std::size_t cost;std::array<std::size_t,26>\
    \ target;};\ninline EqualPositiveFrequencyRepair equalize_frequencies_by_deleting_adding_or_promoting(std::string_view\
    \ s){\n    std::array<std::size_t,26> f{};for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");++f[c-'a'];}EqualPositiveFrequencyRepair\
    \ ans{s.size(),{}};\n    auto high=*std::max_element(f.begin(),f.end());for(std::size_t\
    \ h=1;h<=high;++h){std::array<std::size_t,2> dp{f[0],std::max(h,f[0])-std::min(h,f[0])};\n\
    \        std::array<std::array<bool,2>,26> prev{};for(int i=1;i<26;++i){auto old=dp;for(int\
    \ v=0;v<=1;++v){auto want=v?h:0,added=want>f[i]?want-f[i]:0,base=std::max(want,f[i])-std::min(want,f[i]);dp[v]=std::numeric_limits<std::size_t>::max();\n\
    \                for(int u=0;u<=1;++u){auto last=u?h:0,spare=f[i-1]>last?f[i-1]-last:0;\n\
    \                    auto extra=base-std::min(added,spare);if(extra>std::numeric_limits<std::size_t>::max()-old[u])continue;auto\
    \ next=old[u]+extra;if(next<dp[v]){dp[v]=next;prev[i][v]=u;}}}}\n        int last=dp[1]<dp[0];if(dp[last]<ans.cost){ans.cost=dp[last];for(int\
    \ i=26;i-- >0;){ans.target[i]=last?h:0;last=prev[i][last];}}}return ans;\n}\n\
    }\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GreedyPartitionAndMirrorPrograms.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/GreedyPartitionAndMirrorPrograms.hpp.html\n\
    #include \"Manacher.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\nnamespace eez::daily {\n\
    struct GreedyPartitionSingleSubstitution {std::size_t pieces;std::optional<std::pair<std::size_t,char>>\
    \ edit;};\ninline GreedyPartitionSingleSubstitution maximize_greedy_alphabet_pieces_after_one_edit(std::string_view\
    \ s,int k){\n    if(k<1||k>26)throw std::invalid_argument(\"alphabet limit\");\n\
    \    using Mask=std::uint32_t;auto bit=[](int c){return Mask{1}<<c;};auto n=s.size();\n\
    \    std::vector<Mask> used(n+1);std::vector<std::size_t> closed(n+1),suffix(n+1);for(std::size_t\
    \ i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ word\");\n        auto m=used[i]|bit(c-'a');bool extra=std::popcount(m)>k;closed[i+1]=closed[i]+extra;used[i+1]=extra?bit(c-'a'):m;}\n\
    \    GreedyPartitionSingleSubstitution out{closed[n]+(n!=0),{}};std::array<std::pair<std::size_t,int>,26>\
    \ next;for(int c=0;c<26;++c)next[c]={n,c};\n    for(auto i=n;i-- >0;){auto boundary=[&](Mask\
    \ mask){int left=k-std::popcount(mask);for(auto [at,c]:next){if(at==n)break;\n\
    \                if(!(mask&bit(c))&&left--==0)return at;}return n;};\n       \
    \ for(int c=0;c<26;++c){auto m=used[i]|bit(c);bool close=std::popcount(m)>k;if(close)m=bit(c);auto\
    \ b=boundary(m);\n            auto value=closed[i]+close+1+suffix[b];if(value>out.pieces)out={value,std::pair{i,char('a'+c)}};}\n\
    \        suffix[i]=1+suffix[boundary(bit(s[i]-'a'))];auto it=std::find_if(next.begin(),next.end(),[&](auto\
    \ v){return v.second==s[i]-'a';});\n        std::rotate(next.begin(),it,it+1);next[0].first=i;}return\
    \ out;\n}\nclass BinaryMinorityWindowCountIndex {\n    std::vector<std::size_t>\
    \ end_;std::vector<std::uint64_t> sums_;\n    static std::uint64_t triangle(std::size_t\
    \ len){using U=std::uint64_t;U a=len,b=len;if(a%2){b=b/2+1;}else{a/=2;++b;}\n\
    \        if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"\
    window count\");\n        return a*b;}\npublic:\n    BinaryMinorityWindowCountIndex(std::string_view\
    \ s,std::size_t k):end_(s.size()),sums_(s.size()+1){std::array<std::size_t,2>\
    \ cnt{};std::size_t l=0;\n        for(std::size_t r=0;r<s.size();++r){if(s[r]!='0'&&s[r]!='1')throw\
    \ std::invalid_argument(\"binary word\");++cnt[s[r]-'0'];while(std::min(cnt[0],cnt[1])>k){end_[l]=r;--cnt[s[l++]-'0'];}\n\
    \            // The sum is used modulo 2^64 only to obtain differences. The public\
    \ domain below ensures exact queries.\n            sums_[r+1]=sums_[r]+r-l+1;}\n\
    \        while(l<s.size())end_[l++]=s.size();\n        (void)triangle(s.size());}\n\
    \    std::uint64_t count(std::size_t l,std::size_t r)const{if(l>r||r>end_.size())throw\
    \ std::out_of_range(\"window\");if(l==r)return 0;\n        auto j=std::min(r,end_[l]);return\
    \ triangle(j-l)+(sums_[r]-sums_[j]);}\n};\nstruct CyclicAlphabetBudgetPlan {std::string\
    \ word;std::size_t used;};\ninline CyclicAlphabetBudgetPlan least_word_with_local_cyclic_budget(std::string\
    \ s,std::size_t budget){auto initial=budget;\n    for(char& c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");int x=c-'a';std::size_t to_a=std::min(x,26-x);\n\
    \        if(to_a<=budget){c='a';budget-=to_a;}else{c=char(c-budget);budget=0;}}\n\
    \    return {std::move(s),initial-budget};\n}\ninline std::uint64_t minimum_directional_letter_walk_cost(std::string_view\
    \ s,std::string_view t,const std::array<std::uint64_t,26>& forward,const std::array<std::uint64_t,26>&\
    \ back){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(s.size()!=t.size())throw\
    \ std::invalid_argument(\"equal length\");struct V{U cost=0;bool overflow=false;};std::array<std::array<V,26>,26>\
    \ best{};\n    for(int a=0;a<26;++a){for(int dir:{1,-1}){V v;int cur=a;for(int\
    \ j=1;j<26;++j){auto w=dir==1?forward[cur]:back[cur];if(w>lim-v.cost)v.overflow=true;else\
    \ v.cost+=w;cur=(cur+dir+26)%26;\n                if(dir==1||(!v.overflow&&(best[a][cur].overflow||v.cost<best[a][cur].cost)))best[a][cur]=v;}}}\n\
    \    U ans=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z'||t[i]<'a'||t[i]>'z')throw\
    \ std::invalid_argument(\"lowercase words\");auto v=best[s[i]-'a'][t[i]-'a'];\n\
    \        if(v.overflow||v.cost>lim-ans)throw std::overflow_error(\"total letter\
    \ costs\");\n        ans+=v.cost;}return ans;\n}\ninline std::uint32_t count_two_uniform_append_words(std::size_t\
    \ low,std::size_t high,std::size_t zeros,std::size_t ones,std::uint32_t mod=1000000007){\n\
    \    if(!mod||!zeros||!ones||low>high)throw std::invalid_argument(\"bounds, block\
    \ widths or modulus\");\n    if(high==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"length\");\n    std::vector<std::uint32_t> dp(high+1);dp[0]=1%mod;std::uint64_t\
    \ ans=low?0:dp[0];for(std::size_t n=1;n<=high;++n){\n        std::uint64_t value=n>=zeros?dp[n-zeros]:0;if(n>=ones)value+=dp[n-ones];dp[n]=std::uint32_t(value%mod);if(n>=low)ans=(ans+dp[n])%mod;}return\
    \ std::uint32_t(ans);\n}\ninline std::string reduce_decimal_digit_sum_blocks(std::string\
    \ s,std::size_t k){\n    if(k<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"width >=2 and decimal digits\");\n    while(s.size()>k){std::string\
    \ t;for(std::size_t i=0;i<s.size();){auto n=std::min(k,s.size()-i);std::uint64_t\
    \ sum=0;for(std::size_t j=0;j<n;++j){auto d=unsigned(s[i++]-'0');if(d>std::numeric_limits<std::uint64_t>::max()-sum)throw\
    \ std::overflow_error(\"block sum\");sum+=d;}t+=std::to_string(sum);}s=std::move(t);}return\
    \ s;\n}\ninline std::string least_word_after_neighbor_letter_pair_removals(std::string_view\
    \ s){\n    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters\");\n    auto near=[](char a,char b){int d=std::max(a,b)-std::min(a,b);return\
    \ d==1||d==25;};\n    auto n=s.size();std::vector<std::vector<bool>> empty(n+1,std::vector<bool>(n+1));std::vector<std::string>\
    \ best(n+1);empty[n][n]=true;\n    for(auto i=n;i-- >0;){empty[i][i]=true;best[i]=s[i]+best[i+1];for(std::size_t\
    \ j=i+1;j<n;j+=2)if(empty[i+1][j]&&near(s[i],s[j])){\n            best[i]=std::min(best[i],best[j+1]);for(std::size_t\
    \ r=j+1;r<=n;r+=2)if(empty[j+1][r])empty[i][r]=true;}}\n    return best[0];\n\
    }\ninline std::size_t longest_palindrome_by_two_contiguous_factors(std::string_view\
    \ s,std::string_view t){\n    auto starts=[](const std::string_view w){auto n=w.size();Manacher\
    \ m(w);std::vector<std::size_t> longest(n+1);for(std::size_t i=0;i<n;++i){auto\
    \ x=m.odd()[i],y=m.even()[i];\n            auto& a=longest[i+1-x];a=std::max(a,2*x-1);auto&\
    \ b=longest[i-y];b=std::max(b,2*y);}\n        for(std::size_t i=1;i<n;++i)if(longest[i-1]>=2)longest[i]=std::max(longest[i],longest[i-1]-2);\n\
    \        return longest;};\n    auto rev=std::string(t.rbegin(),t.rend());auto\
    \ a=starts(s),b=starts(rev);auto m=rev.size();auto best=std::max(*std::max_element(a.begin(),a.end()),*std::max_element(b.begin(),b.end()));\n\
    \    std::vector<std::size_t> row(m+1),next(m+1);for(auto i=s.size();i-- >0;){for(std::size_t\
    \ j=0;j<m;++j){row[j]=0;if(s[i]==rev[j]){\n                row[j]=2+std::max({a[i+1],b[j+1],next[j+1]});best=std::max(best,row[j]);}}row.swap(next);}return\
    \ best;\n}\ninline std::optional<std::string> least_word_for_exact_literal_window_mask(std::string_view\
    \ mask,std::string_view pattern){\n    if(mask.find_first_not_of(\"TF\")!=mask.npos||pattern.empty()||pattern.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=pattern.npos)throw std::invalid_argument(\"mask\
    \ or pattern\");\n    auto m=pattern.size();if(m-1>std::numeric_limits<std::size_t>::max()-mask.size())throw\
    \ std::length_error(\"word length\");auto n=mask.size()+m-1;\n    auto pi=prefix_function(pattern);std::vector<std::array<std::size_t,26>>\
    \ go(m);for(std::size_t j=0;j<m;++j)for(int c=0;c<26;++c)go[j][c]=pattern[j]=='a'+c?j+1:(j?go[pi[j-1]][c]:0);\n\
    \    std::vector<std::vector<bool>> can(n+1,std::vector<bool>(m));std::fill(can[n].begin(),can[n].end(),true);\n\
    \    auto next=[&](std::size_t i,std::size_t q,int c){auto v=go[q][c];bool match=v==m,ok=i+1<m||match==(mask[i+1-m]=='T');return\
    \ std::pair{ok,match?pi[m-1]:v};};\n    for(auto i=n;i-- >0;)for(std::size_t q=0;q<m;++q)for(int\
    \ c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){can[i][q]=true;break;}}\n\
    \    if(!can[0][0])return {};\n    std::string w;std::size_t q=0;for(std::size_t\
    \ i=0;i<n;++i)for(int c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){w+=char('a'+c);q=v;break;}}return\
    \ w;\n}\nstruct EqualPositiveFrequencyRepair {std::size_t cost;std::array<std::size_t,26>\
    \ target;};\ninline EqualPositiveFrequencyRepair equalize_frequencies_by_deleting_adding_or_promoting(std::string_view\
    \ s){\n    std::array<std::size_t,26> f{};for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");++f[c-'a'];}EqualPositiveFrequencyRepair\
    \ ans{s.size(),{}};\n    auto high=*std::max_element(f.begin(),f.end());for(std::size_t\
    \ h=1;h<=high;++h){std::array<std::size_t,2> dp{f[0],std::max(h,f[0])-std::min(h,f[0])};\n\
    \        std::array<std::array<bool,2>,26> prev{};for(int i=1;i<26;++i){auto old=dp;for(int\
    \ v=0;v<=1;++v){auto want=v?h:0,added=want>f[i]?want-f[i]:0,base=std::max(want,f[i])-std::min(want,f[i]);dp[v]=std::numeric_limits<std::size_t>::max();\n\
    \                for(int u=0;u<=1;++u){auto last=u?h:0,spare=f[i-1]>last?f[i-1]-last:0;\n\
    \                    auto extra=base-std::min(added,spare);if(extra>std::numeric_limits<std::size_t>::max()-old[u])continue;auto\
    \ next=old[u]+extra;if(next<dp[v]){dp[v]=next;prev[i][v]=u;}}}}\n        int last=dp[1]<dp[0];if(dp[last]<ans.cost){ans.cost=dp[last];for(int\
    \ i=26;i-- >0;){ans.target[i]=last?h:0;last=prev[i][last];}}}return ans;\n}\n\
    }\n"
  dependsOn:
  - daily/string/Manacher.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/GreedyPartitionAndMirrorPrograms.hpp
  requiredBy:
  - tests/sequence_text2_27.cpp
  - tests/sequence_text2_27_samples.cpp
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/GreedyPartitionAndMirrorPrograms.hpp
layout: document
title: "1\u5B57\u7DE8\u96C6\u5F8C\u306E\u8CAA\u6B32\u5206\u5272\u30FB\u96A3\u63A5\u6D88\
  \u53BB\u30FB\u4E8C\u8A9E\u56DE\u6587"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-greedy-pieces-by-one-symbol-change"></a>

## 1文字置換後の異字数制限つき貪欲分割数を最大化する

各片が高々 $k$ 字種となるよう、左から可能な限り長く切る規則がある。元語の高々1文字を置換して、この規則の作る片数を最大化する。

- **API:** `maximize_greedy_alphabet_pieces_after_one_edit(s,k)`。英小文字、$1\le k\le26$。元位置は削除しない。
- **根拠:** 編集直前までの確定片数と使用字集合を前計算。編集後の次の切れ目は、まだ片にない文字のうち許容数を超える字が初めて現れる位置。各字の次出現を近い順に持ち、そこから後は元の接尾辞分割数を使う。
- **計算量:** $O(26^2N)$ 時間、$O(N+26)$ 空間。

<a id="text-count-binary-minority-budget-windows-in-range"></a>

## 少ない方の個数が予算内にある二進部分区間を区間照会する

二進語と $k$ に対し、各指定区間の内側で0と1の少なくとも一方が $k$ 個以下である非空部分区間の個数を求める。

- **API:** `BinaryMinorityWindowCountIndex(s,k); count(l,r)`。半開区間。全部分区間数がuint64に収まる長さまでを対象にする。
- **根拠:** 右端ごとの最小の有効左端は単調。照会左端がまだ有効な範囲では三角数、その左端が初めて無効となる右端以後は本文全体での右端別有効数の累積差となる。両境界を尺取りで前計算する。
- **計算量:** 構築 $O(N)$ 時間・空間、1照会 $O(1)$ 時間。

<a id="text-least-word-at-cyclic-letter-distance-budget"></a>

## 各位置を独立な循環英字シフトで動かして予算内の最小語にする

英小文字列と予算に対し、任意の位置をアルファベット円環上で1つ前か後ろへ移す操作で得られる辞書順最小語を求める。

- **API:** `least_word_with_local_cyclic_budget(s,budget)`。各位置の移動は他の同じ字に影響しない。
- **根拠:** 先頭からその位置を最小にすることが優先。aまでの最短循環距離を払えるならaにする。届かない場合は折り返しもaに達しないので、残額だけ通常順で下げるのが最小。
- **計算量:** $O(N)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-directional-cyclic-letter-walk-conversion"></a>

## 方向別・出発字別料金で二語を一致させる最少費用を求める

等長の英小文字列と各出発文字から前後へ1字動く料金に対し、一方を他方に一致させる費用を求める。

- **API:** `minimum_directional_letter_walk_cost(s,t,forward,back)`。料金は非負uint64。利用されない方向の経路の溢れは無害に扱い、結果の超過のみ例外。
- **根拠:** 非負のサイクルは除去できるので、円周上の二文字間の最適経路は全て前向きか全て後ろ向き。26組の開始字から両方向の距離表を作って各位置で加える。
- **計算量:** $O(26^2+N)$ 時間、$O(26^2)$ 空間。

<a id="text-two-fixed-uniform-appends-length-range-count"></a>

## 長さが異なる黒白の固定塊を追記して作れる語数を集計する

空語から0をまとめて $z$ 字、または1をまとめて $o$ 字追加できるとき、完成長が指定範囲内となる異なる二進語の個数を求める。

- **API:** `count_two_uniform_append_words(low,high,zeros,ones,mod)`。ブロック長と法は正。長さ0は空語1個。
- **根拠:** 最終文字で最後に足した塊の種類が一意に決まり、その塊を取り除けば短い完成語になる。従って出力語とブロック列は一対一。長さ別DPで二種類の直前長から加える。
- **計算量:** 最大長 $H$ に対し $O(H)$ 時間・空間。

<a id="text-iterate-fixed-width-decimal-block-sums"></a>

## 十進語を固定幅に切って各桁和を連結する縮約を反復する

十進語と幅 $k$ に対し、長さが $k$ を超える間は左から $k$ 字ずつ切って各片の桁和の十進表記を連結し、最後の語を求める。

- **API:** `reduce_decimal_digit_sum_blocks(s,k)`。$k\ge2$。末尾片だけ短くてよい。各片の桁和はuint64で確認。
- **根拠:** 各片の出力桁数は元の桁数以下。長さが変わらない回は2桁以上の完全な片で繰上りが起き、全文の桁和が厳密に減る。長さと桁和の和が下がるので反復は終了する。
- **計算量:** 実際の各回の長さ合計を $T$ として $O(T+N)$ 時間、$O(N)$ 空間。

<a id="text-erase-adjacent-cyclic-neighbors-for-least-word"></a>

## アルファベットで隣の隣接文字対を消して最小の語にする

英小文字列から、文字列上で隣接しかつ英字円環上でも隣接する2字を繰り返し消す。任意の時点で止められるときの辞書順最小語を求める。

- **API:** `least_word_after_neighbor_letter_pair_removals(s)`。aとzも隣。左端優先の消去規則ではない。
- **根拠:** 区間の先頭を消す相手とは、その間の全体が空になって初めて隣接する。消去可能区間表を右から作り、接尾辞ごとに先頭を残す候補と、空にできる内側をまたいで対を消す全候補の辞書順最小を取る。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

<a id="text-longest-palindrome-from-two-contiguous-word-factors"></a>

## 二語から連続片を一つずつ取って連結した最長回文の長さを求める

語 $S,T$ からそれぞれ空でもよい連続片を選び、この順で連結した回文の最大長を求める。

- **API:** `longest_palindrome_by_two_contiguous_factors(s,t)`。部分列でなく各語の連続区間だけを使用。
- **根拠:** Tを逆転して、両片の外端から等しい字を対にして削る。どちらかが先に終わった後の中心はもう片側でその位置から始まる回文であり、各位置の最長をManacherから得る。2語の照合位置対を逆順に処理して、1対追加か中心へ移行かの大きい方を取る。
- **計算量:** $O(NM+N+M)$ 時間、$O(N+M)$ 空間。

<a id="text-least-literal-placement-exact-truth-mask"></a>

## 全開始位置の一致・不一致指定を厳密に満たす最小語を求める

固定パターンと各開始位置の真偽列に対し、真の位置だけでちょうどパターンが現れる辞書順最小の英小文字列を作る。

- **API:** `least_word_for_exact_literal_window_mask(mask,pattern)`。長さ $M>0$ のパターンに対し出力長は $L=|mask|+M-1$。T/Fのみ。
- **根拠:** KMP状態を使うと次字でパターンが終わるかを判定できる。その真偽が指定に合う遷移だけで残りを埋め切れるかを逆向きDPにし、前から達成可能な最小字を順に選ぶ。
- **計算量:** $O(26LM+26M)$ 時間、$O(LM+26M)$ 空間。

<a id="text-equalize-letters-with-adjacent-promotion"></a>

## 追加・削除・1段昇格で全ての正の文字頻度をそろえる

英小文字列に対し、1字追加・1字削除・1字を直後の英字に変更する操作で、現れる全ての文字の頻度を等しくする最少回数を求める。

- **API:** `equalize_frequencies_by_deleting_adding_or_promoting(s)`。zをaに戻す操作は不可。空語も均一とみなす。
- **根拠:** 目標頻度 $h$ と採用する字を決めれば、追加削除だけの費用は頻度差の絶対値和。余剰を直後の不足へ渡す1段昇格だけが、削除＋追加に比べ1回得で、2段以上は得にならない。各隣接対の節約は両字の採否だけで決まるので2状態のDPで最適化する。最大元頻度より大きな目標は下げても不利にならない。
- **計算量:** 最大頻度 $F$ に対し $O(N+26F)$ 時間、$O(26)$ 空間。

## 使用例

~~~cpp
#include "daily/string/GreedyPartitionAndMirrorPrograms.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_greedy_alphabet_pieces_after_one_edit("accca",2).pieces==3);
    assert(BinaryMinorityWindowCountIndex("0011",0).count(0,4)==6);
    assert(least_word_with_local_cyclic_budget("zbbz",3).word=="aaaz");
    std::array<std::uint64_t,26> cost{};cost.fill(1);
    assert(minimum_directional_letter_walk_cost("az","za",cost,cost)==2);
    assert(count_two_uniform_append_words(3,3,1,1)==8);
    assert(reduce_decimal_digit_sum_blocks("11111222223",3)=="135");
    assert(least_word_after_neighbor_letter_pair_removals("abc")=="a");
    assert(longest_palindrome_by_two_contiguous_factors("abcde","ecdba")==5);
    assert(least_word_for_exact_literal_window_mask("F","d")=="a");
    assert(equalize_frequencies_by_deleting_adding_or_promoting("aaabc").cost==2);
}
~~~
