---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixErasureAndScreenPlans.hpp
    title: "\u5148\u982D\u524A\u9664\u30FB\u5168\u6587\u30B3\u30D4\u30FC\u30FB\u672B\
      \u5C3E\u8FFD\u52A0\u306B\u3088\u308B\u6587\u5B57\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    out.word=std::move(s);return out;\n}\n}\n#line 2 \"tests/sequence_text2_21_samples.cpp\"\
    \n#include <iostream>\n#include <numeric>\nusing namespace eez::daily;\nint main(int\
    \ argc,char**argv){\n    if(argc!=2)return 2;\n    std::string op=argv[1],s,t;std::size_t\
    \ n,k,q;std::cin>>k;\n    if(op==\"CF1902E\"){std::vector<std::string> w(k);for(auto&\
    \ v:w)std::cin>>v;std::cout<<total_lengths_after_boundary_pair_collapses(w)<<'\\\
    n';return 0;}\n    while(k--){\n        if(op==\"CF1917B\"){std::cin>>n>>s;auto\
    \ a=count_first_or_second_erasure_words_by_length(s);std::cout<<std::accumulate(a.begin()+1,a.end(),std::uint64_t{});}\n\
    \        else if(op==\"CF1913B\"){std::cin>>s;std::cout<<minimum_deletions_to_disagree_with_prefix(s).deletions;}\n\
    \        else if(op==\"CF1905C\"){std::cin>>n>>s;auto p=sort_by_largest_subsequence_rotations(s);std::cout<<(p?std::to_string(p->moves):\"\
    -1\");}\n        else if(op==\"CF1907B\"){std::cin>>s;std::cout<<edit_by_case_sensitive_backspaces(s);}\n\
    \        else if(op==\"CF1943B\"){std::cin>>n>>q>>s;NonpalindromicLengthSumIndex\
    \ idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<idx.sum(l-1,r)<<'\\\
    n';}continue;}\n        else if(op==\"CF1971D\"){std::cin>>s;std::cout<<minimum_pieces_for_sorted_binary_rearrangement(s).pieces.size();}\n\
    \        else if(op==\"CF1989B\"){std::cin>>s>>t;std::cout<<shortest_containing_factor_and_subsequence(s,t).word.size();}\n\
    \        else if(op==\"CF2025A\"){std::cin>>s>>t;std::cout<<minimum_two_display_typing(s,t).seconds;}\n\
    \        else if(op==\"CF2050D\"){std::cin>>s;std::cout<<greatest_decimal_by_paid_left_steps(s).word;}\n\
    \        else return 3;\n        std::cout<<'\\n';\n    }\n}\n"
  code: "#include \"../daily/string/PrefixErasureAndScreenPlans.hpp\"\n#include <iostream>\n\
    #include <numeric>\nusing namespace eez::daily;\nint main(int argc,char**argv){\n\
    \    if(argc!=2)return 2;\n    std::string op=argv[1],s,t;std::size_t n,k,q;std::cin>>k;\n\
    \    if(op==\"CF1902E\"){std::vector<std::string> w(k);for(auto& v:w)std::cin>>v;std::cout<<total_lengths_after_boundary_pair_collapses(w)<<'\\\
    n';return 0;}\n    while(k--){\n        if(op==\"CF1917B\"){std::cin>>n>>s;auto\
    \ a=count_first_or_second_erasure_words_by_length(s);std::cout<<std::accumulate(a.begin()+1,a.end(),std::uint64_t{});}\n\
    \        else if(op==\"CF1913B\"){std::cin>>s;std::cout<<minimum_deletions_to_disagree_with_prefix(s).deletions;}\n\
    \        else if(op==\"CF1905C\"){std::cin>>n>>s;auto p=sort_by_largest_subsequence_rotations(s);std::cout<<(p?std::to_string(p->moves):\"\
    -1\");}\n        else if(op==\"CF1907B\"){std::cin>>s;std::cout<<edit_by_case_sensitive_backspaces(s);}\n\
    \        else if(op==\"CF1943B\"){std::cin>>n>>q>>s;NonpalindromicLengthSumIndex\
    \ idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<idx.sum(l-1,r)<<'\\\
    n';}continue;}\n        else if(op==\"CF1971D\"){std::cin>>s;std::cout<<minimum_pieces_for_sorted_binary_rearrangement(s).pieces.size();}\n\
    \        else if(op==\"CF1989B\"){std::cin>>s>>t;std::cout<<shortest_containing_factor_and_subsequence(s,t).word.size();}\n\
    \        else if(op==\"CF2025A\"){std::cin>>s>>t;std::cout<<minimum_two_display_typing(s,t).seconds;}\n\
    \        else if(op==\"CF2050D\"){std::cin>>s;std::cout<<greatest_decimal_by_paid_left_steps(s).word;}\n\
    \        else return 3;\n        std::cout<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/string/PrefixErasureAndScreenPlans.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/sequence_text2_21_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_21_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_21_samples.cpp
- /library/tests/sequence_text2_21_samples.cpp.html
title: tests/sequence_text2_21_samples.cpp
---
