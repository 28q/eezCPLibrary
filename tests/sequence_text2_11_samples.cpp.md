---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AtCoderWordTransformations.hpp
    title: "\u8A9E\u306E\u9023\u7D50\u30FB\u5F69\u8272\u30FB\u5468\u671F\u4FEE\u5FA9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AtCoderWordTransformations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AtCoderWordTransformations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Each block is a task requiring 'need' unmatched opens\
    \ and returning 'give'.\ninline std::optional<std::vector<std::size_t>> order_into_balanced_parentheses(const\
    \ std::vector<std::string>& blocks){\n    struct Block{std::size_t need,give,id;};std::vector<Block>\
    \ order;\n    for(std::size_t i=0;i<blocks.size();++i){std::size_t need=0,give=0;for(char\
    \ c:blocks[i]){\n        if(c=='(')++give;else if(c==')'){if(give)--give;else\
    \ ++need;}else throw std::invalid_argument(\"parenthesis required\");}\n     \
    \   order.push_back({need,give,i});}\n    std::sort(order.begin(),order.end(),[](auto\
    \ x,auto y){bool up=x.give>=x.need,v=y.give>=y.need;if(up!=v)return up>v;\n  \
    \      if(up&&x.need!=y.need)return x.need<y.need;\n        if(!up&&x.give!=y.give)return\
    \ x.give>y.give;\n        return x.id<y.id;});\n    std::size_t open=0;std::vector<std::size_t>\
    \ ids;for(auto b:order){if(open<b.need)return {};\n        open-=b.need;if(open>std::numeric_limits<std::size_t>::max()-b.give)throw\
    \ std::overflow_error(\"parenthesis depth\");\n        open+=b.give;ids.push_back(b.id);}\n\
    \    return open?std::nullopt:std::optional{std::move(ids)};\n}\n\ninline std::optional<std::string>\
    \ next_nonrepeating_word(std::string_view s,std::string_view alphabet=\"abcdefghijklmnopqrstuvwxyz\"\
    ){\n    std::array<int,256> rank;rank.fill(-1);for(std::size_t j=0;j<alphabet.size();++j){auto\
    \ c=static_cast<unsigned char>(alphabet[j]);\n        if(rank[c]!=-1)throw std::invalid_argument(\"\
    duplicate alphabet symbol\");\n        rank[c]=int(j);}\n    std::array<bool,256>\
    \ used{};for(unsigned char c:s){if(rank[c]<0||used[c])throw std::invalid_argument(\"\
    input is not a diverse word\");used[c]=true;}\n    for(unsigned char c:alphabet)if(!used[c])return\
    \ std::string(s)+char(c);\n    std::array<bool,256> suffix{};for(auto j=s.size();j>0;){auto\
    \ c=static_cast<unsigned char>(s[--j]);\n        for(auto p=std::size_t(rank[c])+1;p<alphabet.size();++p)if(suffix[static_cast<unsigned\
    \ char>(alphabet[p])])return std::string(s.substr(0,j))+alphabet[p];\n       \
    \ suffix[c]=true;}\n    return {};\n}\n\ninline std::uint64_t count_reverse_two_color_readings(std::string_view\
    \ s,unsigned max_half=18){\n    if(s.size()%2)return 0;\n    const auto n=s.size()/2;if(n>std::min(max_half,22u))throw\
    \ std::length_error(\"half enumeration cap\");\n    using Key=std::pair<std::string,std::string>;std::map<Key,std::uint64_t>\
    \ left;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key k;\n     \
    \   for(std::size_t j=0;j<n;++j)((m>>j&1)?k.first:k.second)+=s[j];\n        ++left[k];}\n\
    \    std::uint64_t answer=0;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key\
    \ k;\n        for(std::size_t j=0;j<n;++j)((m>>j&1)?k.second:k.first)+=s[s.size()-1-j];\n\
    \        if(auto it=left.find(k);it!=left.end())answer+=it->second;}\n    return\
    \ answer;\n}\n\n// Positive word lengths; no words are materialized even if a\
    \ length is enormous.\ninline std::size_t min_alphabet_for_increasing_lengths(const\
    \ std::vector<std::size_t>& lengths){\n    if(lengths.empty())return 0;\n    if(std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive word lengths required\");\n    auto possible=[&](std::size_t\
    \ base){std::map<std::size_t,std::size_t> nonzero;\n        for(std::size_t i=1;i<lengths.size();++i){auto\
    \ p=lengths[i];if(p>lengths[i-1])continue;\n            if(base==1)return false;\n\
    \            nonzero.erase(nonzero.upper_bound(p),nonzero.end());\n          \
    \  for(;;){if(!p)return false;auto it=nonzero.find(p);\n                if(it==nonzero.end()){nonzero[p]=1;break;}\n\
    \                if(it->second<base-1){++it->second;break;}nonzero.erase(it);--p;}}\n\
    \        return true;};\n    std::size_t lo=1,hi=lengths.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(possible(m))hi=m;else lo=m+1;}return lo;\n}\n\ninline std::vector<std::size_t>\
    \ maximum_adjacent_distinct_factor_ends(std::string_view s){\n    // In an optimal\
    \ partition no block can have length >=5: among >=4 cuts,\n    // at most one\
    \ equals the left neighbour, one the right, and one cuts into equal halves.\n\
    \    using Row=std::array<std::size_t,5>;std::vector<Row> dp(s.size()+1);\n  \
    \  std::vector<std::array<unsigned char,5>> from(dp.size());\n    for(std::size_t\
    \ r=1;r<=s.size();++r)for(std::size_t k=1;k<=std::min<std::size_t>(4,r);++k){\n\
    \        auto l=r-k;if(!l){dp[r][k]=1;continue;}\n        for(std::size_t j=1;j<=std::min<std::size_t>(4,l);++j)if(dp[l][j]&&(j!=k||s.substr(l-j,j)!=s.substr(l,k)))\n\
    \            if(dp[r][k]<dp[l][j]+1){dp[r][k]=dp[l][j]+1;from[r][k]=static_cast<unsigned\
    \ char>(j);}}\n    std::vector<std::size_t> ends;std::size_t p=s.size(),k=std::size_t(std::max_element(dp.back().begin(),dp.back().end())-dp.back().begin());\n\
    \    while(p){ends.push_back(p);auto j=from[p][k];p-=k;k=j;}std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n\n// A witness in coordinates of the current word, never more than\
    \ two deletions.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unequal_endpoint_intervals(std::string_view s){\n    using V=std::vector<std::pair<std::size_t,std::size_t>>;\n\
    \    if(s.empty())return V{};\n    if(s.front()!=s.back())return V{{0,s.size()}};\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]!=s.front()&&s[i]!=s.front())return\
    \ V{{0,i},{0,s.size()-i}};\n    return {};\n}\n\ninline std::uint64_t maximum_following_pair_overwrites(std::string_view\
    \ s){\n    std::array<std::uint64_t,256> count{};std::uint64_t len=0,answer=0;\n\
    \    for(auto i=s.size();i>0;){--i;auto c=static_cast<unsigned char>(s[i]);\n\
    \        if(i+1<s.size()&&s[i+1]==s[i]){auto delta=len-count[c];\n           \
    \ if(answer>std::numeric_limits<std::uint64_t>::max()-delta)throw std::overflow_error(\"\
    overwrite count\");\n            answer+=delta;count.fill(0);count[c]=len;}\n\
    \        ++count[c];++len;}\n    return answer;\n}\n\n// Replace any selected\
    \ adjacent pair by the literal \"AB\". Return a palindrome witness (not shortest).\n\
    inline std::optional<std::vector<std::size_t>> overwrite_ab_to_palindrome(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"AB\")!=s.npos)throw std::invalid_argument(\"\
    A/B word required\");\n    std::vector<std::size_t> ops;if(std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ ops;\n    if(s.size()<=2||(s.front()=='A'&&s.back()=='B'))return {};\n    if(s.front()=='B'){for(std::size_t\
    \ i=1;i+1<s.size();++i)ops.push_back(i);}\n    else{for(std::size_t i=s.size()-2;i>0;){--i;ops.push_back(i);}}\n\
    \    return ops;\n}\n\ninline bool palindrome_in_both_concatenation_orders(std::string_view\
    \ s,std::uint64_t k){\n    if(s.empty())return true;\n    auto n=std::uint64_t(s.size());if(n>std::numeric_limits<std::uint64_t>::max()/3)throw\
    \ std::length_error(\"word length bound\");\n    k%=2*n;\n    auto t=[&](std::uint64_t\
    \ i){std::uint64_t j=(k>n&&i<n)?n-1-i:k-1-i;return s[std::size_t(j)];};\n    auto\
    \ value=[&](std::uint64_t i,bool before){if(before){if(i<k)return t(i);return\
    \ s[std::size_t(i-k)];}\n        if(i<n)return s[std::size_t(i)];\n        return\
    \ t(i-n);};\n    for(bool before:{false,true})for(std::uint64_t i=0;i<(n+k)/2;++i)if(value(i,before)!=value(n+k-1-i,before))return\
    \ false;\n    return true;\n}\n\nstruct RotationalOrbitRepair {std::size_t rotations,edits;std::string\
    \ word;};\ninline RotationalOrbitRepair minimize_rotations_after_substitution(std::string_view\
    \ s,std::size_t budget){\n    if(s.empty())return {1,0,{}};\n    auto n=s.size();std::vector<std::size_t>\
    \ divisors;\n    for(std::size_t d=1;d<=n/d;++d)if(n%d==0){divisors.push_back(d);if(n/d!=d)divisors.push_back(n/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());\n    for(auto d:divisors){std::string\
    \ block(d,' ');std::size_t cost=0;\n        for(std::size_t r=0;r<d;++r){std::array<std::size_t,256>\
    \ count{};\n            for(auto i=r;i<n;i+=d)++count[static_cast<unsigned char>(s[i])];\n\
    \            auto it=std::max_element(count.begin(),count.end());block[r]=char(it-count.begin());cost+=n/d-*it;if(cost>budget)break;}\n\
    \        if(cost<=budget){std::string w(s);for(std::size_t i=0;i<n;++i)w[i]=block[i%d];return\
    \ {d,cost,std::move(w)};}}\n    throw std::logic_error(\"unreachable word period\"\
    );\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_11_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){\n\
    \    if(argc!=2)return 2;\n    std::string op=argv[1],s;std::size_t n,k;\n   \
    \ const auto yn=[](bool x){return x?\"Yes\":\"No\";};\n    if(op==\"abc167_f\"\
    ){\n        std::cin>>n;std::vector<std::string> v(n);for(auto& w:v)std::cin>>w;\n\
    \        std::cout<<yn(order_into_balanced_parentheses(v).has_value());\n    }else\
    \ if(op==\"agc022_a\"){std::cin>>s;std::cout<<next_nonrepeating_word(s).value_or(\"\
    -1\");}\n    else if(op==\"agc026_c\"){std::cin>>n>>s;std::cout<<count_reverse_two_color_readings(s);}\n\
    \    else if(op==\"agc029_c\"){\n        std::cin>>n;std::vector<std::size_t>\
    \ v(n);for(auto& z:v)std::cin>>z;\n        std::cout<<min_alphabet_for_increasing_lengths(v);\n\
    \    }else if(op==\"agc037_a\"){std::cin>>s;std::cout<<maximum_adjacent_distinct_factor_ends(s).size();}\n\
    \    else if(op==\"agc054_a\"){std::cin>>n>>s;auto p=erase_unequal_endpoint_intervals(s);std::cout<<(p?std::to_string(p->size()):\"\
    -1\");}\n    else if(op==\"arc113_c\"){std::cin>>s;std::cout<<maximum_following_pair_overwrites(s);}\n\
    \    else if(op==\"arc145_a\"){std::cin>>n>>s;std::cout<<yn(overwrite_ab_to_palindrome(s).has_value());}\n\
    \    else if(op==\"arc155_a\"){std::size_t t;std::cin>>t;while(t--){std::cin>>n>>k>>s;std::cout<<yn(palindrome_in_both_concatenation_orders(s,k))<<'\\\
    n';}return 0;}\n    else if(op==\"arc140_a\"){std::cin>>n>>k>>s;std::cout<<minimize_rotations_after_substitution(s,k).rotations;}\n\
    \    else return 3;\n    std::cout<<'\\n';\n}\n"
  code: "#include \"../daily/string/AtCoderWordTransformations.hpp\"\n#include <iostream>\n\
    using namespace eez::daily;\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 2;\n    std::string op=argv[1],s;std::size_t n,k;\n    const auto yn=[](bool\
    \ x){return x?\"Yes\":\"No\";};\n    if(op==\"abc167_f\"){\n        std::cin>>n;std::vector<std::string>\
    \ v(n);for(auto& w:v)std::cin>>w;\n        std::cout<<yn(order_into_balanced_parentheses(v).has_value());\n\
    \    }else if(op==\"agc022_a\"){std::cin>>s;std::cout<<next_nonrepeating_word(s).value_or(\"\
    -1\");}\n    else if(op==\"agc026_c\"){std::cin>>n>>s;std::cout<<count_reverse_two_color_readings(s);}\n\
    \    else if(op==\"agc029_c\"){\n        std::cin>>n;std::vector<std::size_t>\
    \ v(n);for(auto& z:v)std::cin>>z;\n        std::cout<<min_alphabet_for_increasing_lengths(v);\n\
    \    }else if(op==\"agc037_a\"){std::cin>>s;std::cout<<maximum_adjacent_distinct_factor_ends(s).size();}\n\
    \    else if(op==\"agc054_a\"){std::cin>>n>>s;auto p=erase_unequal_endpoint_intervals(s);std::cout<<(p?std::to_string(p->size()):\"\
    -1\");}\n    else if(op==\"arc113_c\"){std::cin>>s;std::cout<<maximum_following_pair_overwrites(s);}\n\
    \    else if(op==\"arc145_a\"){std::cin>>n>>s;std::cout<<yn(overwrite_ab_to_palindrome(s).has_value());}\n\
    \    else if(op==\"arc155_a\"){std::size_t t;std::cin>>t;while(t--){std::cin>>n>>k>>s;std::cout<<yn(palindrome_in_both_concatenation_orders(s,k))<<'\\\
    n';}return 0;}\n    else if(op==\"arc140_a\"){std::cin>>n>>k>>s;std::cout<<minimize_rotations_after_substitution(s,k).rotations;}\n\
    \    else return 3;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/string/AtCoderWordTransformations.hpp
  isVerificationFile: false
  path: tests/sequence_text2_11_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_11_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_11_samples.cpp
- /library/tests/sequence_text2_11_samples.cpp.html
title: tests/sequence_text2_11_samples.cpp
---
