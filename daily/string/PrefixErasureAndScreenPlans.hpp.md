---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_21.cpp
    title: tests/sequence_text2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_21_samples.cpp
    title: tests/sequence_text2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixErasureAndScreenPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixErasureAndScreenPlans.hpp
  bundledCode: "#line 2 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixErasureAndScreenPlans.hpp.html\n\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\
    \n#include <array>\n#line 7 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#line 15 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> count_first_or_second_erasure_words_by_length(std::string_view\
    \ s){\n    auto n=s.size();std::vector<std::size_t> ans(n+1);ans[0]=1;std::array<bool,256>\
    \ seen{};std::size_t count=0;\n    for(std::size_t i=0;i<n;++i){auto c=static_cast<unsigned\
    \ char>(s[i]);if(!seen[c]){seen[c]=true;++count;}ans[n-i]=count;}return ans;\n\
    }\nstruct DisagreeingPrefixBag {std::size_t deletions;std::string word;};\ninline\
    \ DisagreeingPrefixBag minimum_deletions_to_disagree_with_prefix(std::string_view\
    \ s){\n    std::array<std::size_t,256> supply{},demand{};for(unsigned char c:s)++supply[c];auto\
    \ n=s.size();std::size_t k=0;\n    for(;k<n;++k){auto c=static_cast<unsigned char>(s[k]);if(demand[c]==n-supply[c])break;++demand[c];}\n\
    \    std::string t;t.reserve(k);auto rem=n;\n    for(std::size_t i=0;i<k;++i){auto\
    \ bad=static_cast<unsigned char>(s[i]);std::size_t forced=256,any=256;\n     \
    \   for(std::size_t c=0;c<256;++c)if(c!=bad&&supply[c]){if(any==256)any=c;if(demand[c]==rem-supply[c])forced=c;}\n\
    \        auto c=forced==256?any:forced;if(c==256)throw std::logic_error(\"assignment\
    \ feasibility\");\n        t+=static_cast<char>(c);--demand[bad];--supply[c];--rem;}\n\
    \    return {n-k,std::move(t)};\n}\nstruct LargestSubsequenceRotationSort {std::size_t\
    \ moves;std::vector<std::size_t> first_indices;};\ninline std::optional<LargestSubsequenceRotationSort>\
    \ sort_by_largest_subsequence_rotations(std::string s){\n    auto n=s.size();std::vector<std::size_t>\
    \ p;int high=-1;for(std::size_t i=n;i-- >0;){int c=static_cast<unsigned char>(s[i]);if(c>=high){p.push_back(i);high=c;}}\n\
    \    std::reverse(p.begin(),p.end());std::size_t m=0;for(auto j:p)m+=static_cast<unsigned\
    \ char>(s[j])==high;\n    for(std::size_t j=0;j<p.size()/2;++j)std::swap(s[p[j]],s[p[p.size()-1-j]]);\n\
    \    if(!std::is_sorted(s.begin(),s.end(),[](char a,char b){return static_cast<unsigned\
    \ char>(a)<static_cast<unsigned char>(b);}))return {};\n    return LargestSubsequenceRotationSort{p.size()-m,std::move(p)};\n\
    }\ninline std::uint64_t total_lengths_after_boundary_pair_collapses(const std::vector<std::string>&\
    \ words){\n    using U=std::uint64_t;struct Node{std::array<std::size_t,26> child{};U\
    \ count=0;};\n    std::vector<Node> trie(1);U total=0;for(auto& w:words){std::size_t\
    \ v=0;if(w.size()>std::numeric_limits<U>::max()-total)throw std::overflow_error(\"\
    word length sum\");total+=w.size();\n        for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase words required\");int d=c-'a';auto q=trie[v].child[d];\n\
    \            if(!q){q=trie.size();trie.emplace_back();trie[v].child[d]=q;}v=q;++trie[v].count;}}\n\
    \    U ans=0;for(auto& w:words){U removed=0;std::size_t v=0;for(auto it=w.rbegin();it!=w.rend();++it){v=trie[v].child[*it-'a'];if(!v)break;removed+=trie[v].count;}\n\
    \        // For fixed a, sum_b LCP(reverse(a),b) <= sum_b |b|.\n        U right=total-removed;\n\
    \        // |a|*M-removed can exceed uint64 before subtraction even if the total\
    \ would fit;\n        // compute as a sum over depth of M - matching_count instead.\n\
    \        U left=0;v=0;bool active=true;for(auto it=w.rbegin();it!=w.rend();++it){\n\
    \            if(active){v=trie[v].child[*it-'a'];active=v!=0;}U amount=words.size()-(active?trie[v].count:0);\n\
    \            if(amount>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    collapse length\");\n            left+=amount;}\n        if(left>std::numeric_limits<U>::max()-ans||right>std::numeric_limits<U>::max()-ans-left)throw\
    \ std::overflow_error(\"collapse length\");\n        ans+=left+right;}\n    return\
    \ ans;\n}\ninline std::string edit_by_case_sensitive_backspaces(std::string_view\
    \ keys){\n    std::array<std::size_t,2> skip{};std::string rev;for(auto it=keys.rbegin();it!=keys.rend();++it){char\
    \ c=*it;\n        if(c=='b'||c=='B'){++skip[c=='B'];continue;}bool upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"ASCII letter keys required\");\n        if(skip[upper])--skip[upper];else\
    \ rev+=c;}\n    return {rev.rbegin(),rev.rend()};\n}\nclass NonpalindromicLengthSumIndex\
    \ {\n    Manacher pal_;std::vector<std::size_t> dist1_,dist2_;\npublic:\n    explicit\
    \ NonpalindromicLengthSumIndex(std::string_view s):pal_(s),dist1_(s.size()+1),dist2_(s.size()+1){\n\
    \        for(std::size_t i=0;i<s.size();++i){dist1_[i+1]=dist1_[i]+(i&&s[i]!=s[i-1]);dist2_[i+1]=dist2_[i]+(i>=2&&s[i]!=s[i-2]);}}\n\
    \    std::uint64_t sum(std::size_t l,std::size_t r)const{if(l>r||r>=dist1_.size())throw\
    \ std::out_of_range(\"word interval\");\n        auto n=r-l;if(n<2||dist1_[r]==dist1_[l+1])return\
    \ 0;\n        using U=std::uint64_t;U half=n/2;auto times=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw\
    \ std::overflow_error(\"length sum\");return a*b;};\n        if(n<=2||dist2_[r]==dist2_[l+2])return\
    \ times(half,half+1);\n        U even=n%2?(n-1)/2:n/2,odd=n%2?n:n-1;U base=times(even,odd)-1;\n\
    \        if(!pal_.is_palindrome(l,r)){if(n>std::numeric_limits<U>::max()-base)throw\
    \ std::overflow_error(\"length sum\");base+=n;}\n        return base;\n    }\n\
    };\nstruct SortedBinaryCutPlan {std::vector<std::pair<std::size_t,std::size_t>>\
    \ pieces;std::vector<std::size_t> order;};\ninline SortedBinaryCutPlan minimum_pieces_for_sorted_binary_rearrangement(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word required\");\n    SortedBinaryCutPlan plan;std::array<std::vector<std::size_t>,3>\
    \ groups;bool used=false;\n    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;std::size_t\
    \ kind=s[l]=='0'?0:2;\n        if(!used&&!kind&&r<s.size()){used=true;kind=1;while(r<s.size()&&s[r]=='1')++r;}\n\
    \        groups[kind].push_back(plan.pieces.size());plan.pieces.emplace_back(l,r);l=r;}\n\
    \    for(auto& group:groups)plan.order.insert(plan.order.end(),group.begin(),group.end());\n\
    \    return plan;\n}\nstruct FactorAndSubsequenceSuperword {std::string word;std::size_t\
    \ factor_start;};\ninline FactorAndSubsequenceSuperword shortest_containing_factor_and_subsequence(std::string_view\
    \ factor,std::string_view embedded){\n    std::size_t best=0,l=0;for(std::size_t\
    \ i=0;i<embedded.size()&&embedded.size()-i>best;++i){auto j=i;for(char c:factor){if(c==embedded[j]){++j;if(j==embedded.size())break;}}\n\
    \        if(j-i>best){l=i;best=j-i;}}\n    auto pre=std::string(embedded.substr(0,l));pre+=factor;pre+=embedded.substr(l+best);return\
    \ {std::move(pre),l};\n}\nstruct TwoDisplayTyping {std::size_t seconds,shared_prefix;};\n\
    inline TwoDisplayTyping minimum_two_display_typing(std::string_view a,std::string_view\
    \ b){\n    std::size_t l=0;while(l<a.size()&&l<b.size()&&a[l]==b[l])++l;auto copy=l>1?l:0;\n\
    \    auto right=b.size()-copy;if(copy)++right;\n    if(a.size()>std::numeric_limits<std::size_t>::max()-right)throw\
    \ std::overflow_error(\"typing count\");\n    return {a.size()+right,copy};\n\
    }\nstruct DecrementLeftSwapPlan {std::string word;std::vector<std::pair<std::size_t,std::size_t>>\
    \ moves;};\ninline DecrementLeftSwapPlan greatest_decimal_by_paid_left_steps(std::string\
    \ s){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    decimal digits required\");\n    DecrementLeftSwapPlan out{};for(std::size_t i=0;i<s.size();++i){auto\
    \ best=i;int value=s[i]-'0';\n        for(std::size_t d=1;d<=9&&d<s.size()-i;++d){int\
    \ cand=(s[i+d]-'0')-int(d);if(cand>value){best=i+d;value=cand;}}\n        if(best!=i){std::rotate(s.begin()+i,s.begin()+best,s.begin()+best+1);s[i]=char('0'+value);out.moves.emplace_back(best,i);}}\n\
    \    out.word=std::move(s);return out;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixErasureAndScreenPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixErasureAndScreenPlans.hpp.html\n\
    #include \"Manacher.hpp\"\n#include <algorithm>\n#include <array>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\ninline std::vector<std::size_t> count_first_or_second_erasure_words_by_length(std::string_view\
    \ s){\n    auto n=s.size();std::vector<std::size_t> ans(n+1);ans[0]=1;std::array<bool,256>\
    \ seen{};std::size_t count=0;\n    for(std::size_t i=0;i<n;++i){auto c=static_cast<unsigned\
    \ char>(s[i]);if(!seen[c]){seen[c]=true;++count;}ans[n-i]=count;}return ans;\n\
    }\nstruct DisagreeingPrefixBag {std::size_t deletions;std::string word;};\ninline\
    \ DisagreeingPrefixBag minimum_deletions_to_disagree_with_prefix(std::string_view\
    \ s){\n    std::array<std::size_t,256> supply{},demand{};for(unsigned char c:s)++supply[c];auto\
    \ n=s.size();std::size_t k=0;\n    for(;k<n;++k){auto c=static_cast<unsigned char>(s[k]);if(demand[c]==n-supply[c])break;++demand[c];}\n\
    \    std::string t;t.reserve(k);auto rem=n;\n    for(std::size_t i=0;i<k;++i){auto\
    \ bad=static_cast<unsigned char>(s[i]);std::size_t forced=256,any=256;\n     \
    \   for(std::size_t c=0;c<256;++c)if(c!=bad&&supply[c]){if(any==256)any=c;if(demand[c]==rem-supply[c])forced=c;}\n\
    \        auto c=forced==256?any:forced;if(c==256)throw std::logic_error(\"assignment\
    \ feasibility\");\n        t+=static_cast<char>(c);--demand[bad];--supply[c];--rem;}\n\
    \    return {n-k,std::move(t)};\n}\nstruct LargestSubsequenceRotationSort {std::size_t\
    \ moves;std::vector<std::size_t> first_indices;};\ninline std::optional<LargestSubsequenceRotationSort>\
    \ sort_by_largest_subsequence_rotations(std::string s){\n    auto n=s.size();std::vector<std::size_t>\
    \ p;int high=-1;for(std::size_t i=n;i-- >0;){int c=static_cast<unsigned char>(s[i]);if(c>=high){p.push_back(i);high=c;}}\n\
    \    std::reverse(p.begin(),p.end());std::size_t m=0;for(auto j:p)m+=static_cast<unsigned\
    \ char>(s[j])==high;\n    for(std::size_t j=0;j<p.size()/2;++j)std::swap(s[p[j]],s[p[p.size()-1-j]]);\n\
    \    if(!std::is_sorted(s.begin(),s.end(),[](char a,char b){return static_cast<unsigned\
    \ char>(a)<static_cast<unsigned char>(b);}))return {};\n    return LargestSubsequenceRotationSort{p.size()-m,std::move(p)};\n\
    }\ninline std::uint64_t total_lengths_after_boundary_pair_collapses(const std::vector<std::string>&\
    \ words){\n    using U=std::uint64_t;struct Node{std::array<std::size_t,26> child{};U\
    \ count=0;};\n    std::vector<Node> trie(1);U total=0;for(auto& w:words){std::size_t\
    \ v=0;if(w.size()>std::numeric_limits<U>::max()-total)throw std::overflow_error(\"\
    word length sum\");total+=w.size();\n        for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase words required\");int d=c-'a';auto q=trie[v].child[d];\n\
    \            if(!q){q=trie.size();trie.emplace_back();trie[v].child[d]=q;}v=q;++trie[v].count;}}\n\
    \    U ans=0;for(auto& w:words){U removed=0;std::size_t v=0;for(auto it=w.rbegin();it!=w.rend();++it){v=trie[v].child[*it-'a'];if(!v)break;removed+=trie[v].count;}\n\
    \        // For fixed a, sum_b LCP(reverse(a),b) <= sum_b |b|.\n        U right=total-removed;\n\
    \        // |a|*M-removed can exceed uint64 before subtraction even if the total\
    \ would fit;\n        // compute as a sum over depth of M - matching_count instead.\n\
    \        U left=0;v=0;bool active=true;for(auto it=w.rbegin();it!=w.rend();++it){\n\
    \            if(active){v=trie[v].child[*it-'a'];active=v!=0;}U amount=words.size()-(active?trie[v].count:0);\n\
    \            if(amount>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    collapse length\");\n            left+=amount;}\n        if(left>std::numeric_limits<U>::max()-ans||right>std::numeric_limits<U>::max()-ans-left)throw\
    \ std::overflow_error(\"collapse length\");\n        ans+=left+right;}\n    return\
    \ ans;\n}\ninline std::string edit_by_case_sensitive_backspaces(std::string_view\
    \ keys){\n    std::array<std::size_t,2> skip{};std::string rev;for(auto it=keys.rbegin();it!=keys.rend();++it){char\
    \ c=*it;\n        if(c=='b'||c=='B'){++skip[c=='B'];continue;}bool upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"ASCII letter keys required\");\n        if(skip[upper])--skip[upper];else\
    \ rev+=c;}\n    return {rev.rbegin(),rev.rend()};\n}\nclass NonpalindromicLengthSumIndex\
    \ {\n    Manacher pal_;std::vector<std::size_t> dist1_,dist2_;\npublic:\n    explicit\
    \ NonpalindromicLengthSumIndex(std::string_view s):pal_(s),dist1_(s.size()+1),dist2_(s.size()+1){\n\
    \        for(std::size_t i=0;i<s.size();++i){dist1_[i+1]=dist1_[i]+(i&&s[i]!=s[i-1]);dist2_[i+1]=dist2_[i]+(i>=2&&s[i]!=s[i-2]);}}\n\
    \    std::uint64_t sum(std::size_t l,std::size_t r)const{if(l>r||r>=dist1_.size())throw\
    \ std::out_of_range(\"word interval\");\n        auto n=r-l;if(n<2||dist1_[r]==dist1_[l+1])return\
    \ 0;\n        using U=std::uint64_t;U half=n/2;auto times=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw\
    \ std::overflow_error(\"length sum\");return a*b;};\n        if(n<=2||dist2_[r]==dist2_[l+2])return\
    \ times(half,half+1);\n        U even=n%2?(n-1)/2:n/2,odd=n%2?n:n-1;U base=times(even,odd)-1;\n\
    \        if(!pal_.is_palindrome(l,r)){if(n>std::numeric_limits<U>::max()-base)throw\
    \ std::overflow_error(\"length sum\");base+=n;}\n        return base;\n    }\n\
    };\nstruct SortedBinaryCutPlan {std::vector<std::pair<std::size_t,std::size_t>>\
    \ pieces;std::vector<std::size_t> order;};\ninline SortedBinaryCutPlan minimum_pieces_for_sorted_binary_rearrangement(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word required\");\n    SortedBinaryCutPlan plan;std::array<std::vector<std::size_t>,3>\
    \ groups;bool used=false;\n    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;std::size_t\
    \ kind=s[l]=='0'?0:2;\n        if(!used&&!kind&&r<s.size()){used=true;kind=1;while(r<s.size()&&s[r]=='1')++r;}\n\
    \        groups[kind].push_back(plan.pieces.size());plan.pieces.emplace_back(l,r);l=r;}\n\
    \    for(auto& group:groups)plan.order.insert(plan.order.end(),group.begin(),group.end());\n\
    \    return plan;\n}\nstruct FactorAndSubsequenceSuperword {std::string word;std::size_t\
    \ factor_start;};\ninline FactorAndSubsequenceSuperword shortest_containing_factor_and_subsequence(std::string_view\
    \ factor,std::string_view embedded){\n    std::size_t best=0,l=0;for(std::size_t\
    \ i=0;i<embedded.size()&&embedded.size()-i>best;++i){auto j=i;for(char c:factor){if(c==embedded[j]){++j;if(j==embedded.size())break;}}\n\
    \        if(j-i>best){l=i;best=j-i;}}\n    auto pre=std::string(embedded.substr(0,l));pre+=factor;pre+=embedded.substr(l+best);return\
    \ {std::move(pre),l};\n}\nstruct TwoDisplayTyping {std::size_t seconds,shared_prefix;};\n\
    inline TwoDisplayTyping minimum_two_display_typing(std::string_view a,std::string_view\
    \ b){\n    std::size_t l=0;while(l<a.size()&&l<b.size()&&a[l]==b[l])++l;auto copy=l>1?l:0;\n\
    \    auto right=b.size()-copy;if(copy)++right;\n    if(a.size()>std::numeric_limits<std::size_t>::max()-right)throw\
    \ std::overflow_error(\"typing count\");\n    return {a.size()+right,copy};\n\
    }\nstruct DecrementLeftSwapPlan {std::string word;std::vector<std::pair<std::size_t,std::size_t>>\
    \ moves;};\ninline DecrementLeftSwapPlan greatest_decimal_by_paid_left_steps(std::string\
    \ s){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    decimal digits required\");\n    DecrementLeftSwapPlan out{};for(std::size_t i=0;i<s.size();++i){auto\
    \ best=i;int value=s[i]-'0';\n        for(std::size_t d=1;d<=9&&d<s.size()-i;++d){int\
    \ cand=(s[i+d]-'0')-int(d);if(cand>value){best=i+d;value=cand;}}\n        if(best!=i){std::rotate(s.begin()+i,s.begin()+best,s.begin()+best+1);s[i]=char('0'+value);out.moves.emplace_back(best,i);}}\n\
    \    out.word=std::move(s);return out;\n}\n}\n"
  dependsOn:
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/PrefixErasureAndScreenPlans.hpp
  requiredBy:
  - tests/sequence_text2_21_samples.cpp
  - tests/sequence_text2_21.cpp
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixErasureAndScreenPlans.hpp
layout: document
title: "\u5148\u982D\u524A\u9664\u30FB\u5168\u6587\u30B3\u30D4\u30FC\u30FB\u672B\u5C3E\
  \u8FFD\u52A0\u306B\u3088\u308B\u6587\u5B57\u5217\u5909\u63DB"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-first-or-second-erasure-length-profile"></a>

## 先頭か2文字目の消去で残る異なる語を長さ別に数える

語の先頭または2文字目を繰り返し消せるとき、各長さで到達できる異なる語の個数を求める。

- **API:** `count_first_or_second_erasure_words_by_length(s)`。非空結果だけを数える場合は添字1以降を加える。
- **根拠:** 長さ $d>0$ の結果では、先頭1字以外は元語の末尾 $d-1$ 字に等しい。先頭の候補はそれより前にある任意の1字であり、それより前を先頭から、後ろの余分な字を2文字目から消して実現できる。
- **計算量:** $O(N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-deletion-free-swaps-avoid-source-prefix"></a>

## 任意交換と削除で元の等長接頭辞との全位置不一致にする最小削除数

語に対し、文字を自由に交換し、一部を削除して、同じ長さの元語接頭辞と全位置で文字が異なる語を作る最少削除数を求める。

- **API:** `minimum_deletions_to_disagree_with_prefix(s)`。任意のバイト。文字の個数は増やせない。
- **根拠:** 同じ字を禁じる場所の数が、その字以外の供給数を超えなければ割当可能。異なる禁止字を含む場所集合では全ての字が候補の和集合に入るので、これでHall条件を尽くす。最長の実現可能な接頭辞を決め、余裕0の制約を優先して使い割当を復元する。
- **計算量:** $O(256N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-sort-largest-subsequence-right-rotation"></a>

## 辞書順最大部分列の単位右回転による最小整列回数

語に対し、その時点の辞書順最大部分列を1つ右循環する操作だけで昇順にできるか、できるなら最少回数を求める。

- **API:** `sort_by_largest_subsequence_rotations(s)`。辞書順は符号なしバイト。操作番号 $j$ の選択位置は初回添字列の $j$ 以降。
- **根拠:** 右からそれまでの最大以上の位置を拾うと最大部分列になる。これを右回転すると最小字がその先頭で確定し、残る有効区間は元の添字列の接尾辞になる。同じ最大字だけが残れば進まない。したがって最終形は初回部分列の反転であり、それを整列確認すればよい。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-sum-boundary-pair-collapsed-lengths"></a>

## 語の順序対すべてで境界の一致文字を消した後の長さを合計する

複数語に対し、順序対ごとに左語末尾と右語先頭が一致する間は双方を消し、残った総長を全組で合計する。

- **API:** `total_lengths_after_boundary_pair_collapses(words)`。英小文字。結果がuint64の範囲を超えると例外。
- **根拠:** 各対で消える組数は逆転した左語と右語の最長共通接頭辞長。右語を全て入れたトライで左語を逆から読み、各深さの通過語数を加えると全相手に対する一致長の和になる。
- **計算量:** 総文字数 $T$、語数 $M$、トライ節点数 $V$ として $O(M+T+26V)$ 時間、$O(26V)$ 空間。

<a id="text-backspace-by-case-class"></a>

## b と B による直近の小文字・大文字の削除付き文字入力

英字のキー列に対し、bは直近の小文字、Bは直近の大文字を消去するとき、最後の表示を求める。

- **API:** `edit_by_case_sensitive_backspaces(keys)`。該当する文字がなければそのキーは無視する。
- **根拠:** 逆向きに読み、大小それぞれ未処理の消去回数を持つ。通常字は自分の種類の消去を1個消費できれば飛ばし、そうでなければ保存する。最後に反転する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-sum-attainable-nonpalindromic-factor-lengths"></a>

## 区間中に非回文が存在する長さを重複なく合計する

語と複数の区間に対し、区間内に長さ $k$ の非回文部分文字列が存在する各 $k$ を1回ずつ足した値を求める。

- **API:** `NonpalindromicLengthSumIndex(s); sum(l,r)`。空区間の答えは0。uint64を超えると例外。
- **根拠:** 長さ $2\le k<n$ の全窓が回文なら、隣り合う2窓の対称性を合成すると2つ離れた文字が等しくなる。偶数長の全窓が回文ならさらに定数列。従って定数列・周期2・それ以外の3場合に分け、全長についてだけManacherで別判定する。
- **計算量:** 構築 $O(N)$ 時間・空間、各照会 $O(1)$ 時間。

<a id="text-minimum-binary-pieces-to-sort-by-rearrangement"></a>

## 連続部分文字列の順序変更で二値列を整列する最小分割数

二進語に対し、連続片に切り分け、各片内の順序を保って片を並べ替えた結果が昇順となる最少片数を求める。

- **API:** `minimum_pieces_for_sorted_binary_rearrangement(s)`。空語は0片。
- **根拠:** 10の境界を跨ぐ片は置けず、整列後の01境界は最大1個なので、異なる字を含む片は高々1個。0から1に変わる隣り合う二つのランだけを1箇所結合し、0片・混合片・1片の順に並べると下界に一致する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shortest-superword-with-factor-and-subsequence"></a>

## 一方を部分文字列・他方を部分列として含む最短文字列

二語に対し、一方を連続部分文字列として、他方を部分列として含む最短の語を求める。

- **API:** `shortest_containing_factor_and_subsequence(factor,embedded)`。いずれも空語でよい。
- **根拠:** 部分列のうち連続ブロック内を使う文字は、部分列側の連続区間になる。区間の開始位置ごとにブロックへ貪欲に照合してその長さを最大化し、残りをブロック前後へ置けば最短となる。
- **計算量:** 両語長 $N,M$ に対し $O(NM+N+M)$ 時間、結果を含め $O(N+M)$ 空間。

<a id="text-minimum-two-display-append-copy-plan"></a>

## 二列の末尾文字追加と全体コピーによる指定二列の最小構成回数

二つの空文字列を保持する。一方の末尾への一文字追加、または一方の全文による他方の上書き操作を用いて、指定された二文字列を得る最小操作回数を求める。

- **API:** `minimum_two_display_typing(a,b)`。コピーしない場合の共有長は0。各操作は1秒。
- **根拠:** 最後のコピー直後は両画面が共通接頭辞であり、そこまでに少なくともその長さの追記と1回のコピーが必要。その後は残りを個別に追記する。共通接頭辞を最長まで使う手順とコピーなしを比べれば十分。
- **計算量:** $O(\min(N,M))$ 時間、$O(1)$ 空間。

<a id="text-maximize-decimal-decrement-left-swaps"></a>

## 隣接交換時に左移動する桁を1減らす十進数字列の辞書順最大化

十進桁列に対し、正の桁を1減らして左の桁と交換する操作を繰り返して得られる辞書順最大語を求める。

- **API:** `greatest_decimal_by_paid_left_steps(s)`。先頭0はそのまま扱う。戻り値の(from,to)はfromの桁をtoまで連続で左へ運ぶ。
- **根拠:** 先頭に採る桁は、隔てる桁との交差ごとに最低1減る。無駄な交差は除けるので、残った桁を元の順序に保ち、採る桁だけ左に通すのが不利にならない。値から距離を引いて最大化し、同点なら先の桁を採る。後の同点桁はその距離分だけ元値が大きく、後から先の桁の位置まで運んでも同値以上を保つ。
- **計算量:** $O(10N)$ 時間、証人を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/PrefixErasureAndScreenPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(count_first_or_second_erasure_words_by_length("aba")[1]==2);
    assert(minimum_deletions_to_disagree_with_prefix("001").deletions==2);
    assert(sort_by_largest_subsequence_rotations("acb")->moves==1);
    assert(total_lengths_after_boundary_pair_collapses({"aba","ab","ba"})==20);
    assert(edit_by_case_sensitive_backspaces("aJb")=="J");
    assert(NonpalindromicLengthSumIndex("aba").sum(0,3)==2);
    assert(minimum_pieces_for_sorted_binary_rearrangement("1100").pieces.size()==2);
    assert(shortest_containing_factor_and_subsequence("xy","axyz").word=="axyz");
    assert(minimum_two_display_typing("ABC","ABX").seconds==5);
    assert(greatest_decimal_by_paid_left_steps("19").word=="81");
}
~~~
