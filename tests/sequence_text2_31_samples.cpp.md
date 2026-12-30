---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordCompositionAndRailRepairs.hpp
    title: "\u6587\u5B57\u5217\u306E\u9023\u7D50\u30FB\u4E8C\u5217\u4EA4\u63DB\u30FB\
      \u540C\u5B57\u9023\u7D9A\u9577\u306E\u6700\u5927\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordCompositionAndRailRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nstruct UniformRunGuarantee\
    \ {std::size_t width;std::string word;};\ninline UniformRunGuarantee maximize_smallest_monochromatic_letter_run(std::string\
    \ s,int k){\n    if(k<1||k>18)throw std::invalid_argument(\"1..18 letters\");\n\
    \    for(char c:s)if(c!='?'&&(c<'a'||c>='a'+k))throw std::invalid_argument(\"\
    invalid alphabet\");\n    auto n=s.size();unsigned states=1u<<k;\n    auto trial=[&](std::size_t\
    \ width,bool write){std::vector<std::vector<std::size_t>> end(k,std::vector<std::size_t>(n+1,n+1));\n\
    \        for(int c=0;c<k;++c){std::size_t run=0;for(auto i=n;i-- >0;){run=s[i]=='?'||s[i]==char('a'+c)?run+1:0;end[c][i]=run>=width?i+width:end[c][i+1];}}\n\
    \        std::vector<std::size_t> dp(states,n+1);std::vector<int> last(states,-1);dp[0]=0;\n\
    \        for(unsigned mask=0;mask<states;++mask)if(dp[mask]<=n)for(int c=0;c<k;++c)if(!(mask&(1u<<c))){auto\
    \ t=mask|(1u<<c);auto r=end[c][dp[mask]];if(r<dp[t]){dp[t]=r;last[t]=c;}}\n  \
    \      if(dp.back()>n)return false;\n        if(write){for(unsigned m=states-1;m;){auto\
    \ c=last[m];for(std::size_t i=dp[m]-width;i<dp[m];++i)s[i]=char('a'+c);m^=1u<<c;}}return\
    \ true;};\n    std::size_t lo=0,hi=n/k+1;while(hi-lo>1){auto m=lo+(hi-lo)/2;if(trial(m,false))lo=m;else\
    \ hi=m;}\n    if(lo)trial(lo,true);\n    std::replace(s.begin(),s.end(),'?','a');return\
    \ {lo,s};\n}\ninline std::optional<std::string> equal_rows_by_prefix_suffix_exchange(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())return {};\n    std::array<std::array<std::size_t,26>,26>\
    \ h{};for(std::size_t i=0;i<a.size();++i){char x=a[i],y=b[b.size()-1-i];\n   \
    \     if(x<'a'||x>'z'||y<'a'||y>'z')throw std::invalid_argument(\"lowercase\"\
    );\n        if(x>y)std::swap(x,y);\n        ++h[x-'a'][y-'a'];}\n    std::string\
    \ result(a.size(),' ');std::size_t pos=0;bool center=false;\n    for(int x=0;x<26;++x)for(int\
    \ y=x;y<26;++y){auto freq=h[x][y];if(freq%2){if(x!=y||center)return {};center=true;result[a.size()/2]=char('a'+x);}\n\
    \        for(std::size_t j=0;j<freq/2;++j){result[pos]=char('a'+x);result[a.size()-1-pos]=char('a'+y);++pos;}}\n\
    \    return result;\n}\ninline std::optional<std::size_t> order_of_unit_arrow_type(std::string_view\
    \ s){\n    struct Frame{std::size_t left=0,term=0;bool atom=false;};std::vector<Frame>\
    \ frames(1);\n    for(std::size_t i=0;i<s.size();){auto& f=frames.back();if(s[i]=='('&&!f.atom){++i;if(i<s.size()&&s[i]==')'){++i;f.term=0;f.atom=true;}else\
    \ frames.emplace_back();}\n        else if(s[i]==')'&&f.atom&&frames.size()>1){auto\
    \ v=std::max(f.term,f.left);frames.pop_back();frames.back().term=v;frames.back().atom=true;++i;}\n\
    \        else if(s[i]=='-'&&i+1<s.size()&&s[i+1]=='>'&&f.atom){f.left=std::max(f.left,f.term+1);f.atom=false;i+=2;}else\
    \ return {};}\n    if(frames.size()!=1||!frames[0].atom)return {};\n    return\
    \ std::max(frames[0].left,frames[0].term);\n}\ninline std::optional<std::array<std::size_t,25>>\
    \ adjacent_reordering_with_equal_batch_promotions(std::string_view s,std::string_view\
    \ t,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive batch\"\
    );\n    if(s.size()!=t.size())return {};\n    std::array<std::size_t,26>a{},b{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++a[c-'a'];}\n\
    \    for(char c:t){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++b[c-'a'];}\n\
    \    std::array<std::size_t,25> plan{};for(int j=0;j<25;++j){if(a[j]<b[j]||(a[j]-b[j])%k)return\
    \ {};auto pass=a[j]-b[j];plan[j]=pass/k;a[j+1]+=pass;}\n    return a[25]==b[25]?std::optional{plan}:std::nullopt;\n\
    }\nstruct WordDequeBuild{std::string word;std::vector<bool> prepend;};\ninline\
    \ WordDequeBuild least_word_by_ordered_whole_piece_end_inserts(const std::vector<std::string>&\
    \ pieces){\n    WordDequeBuild a;for(auto& w:pieces){auto f=w+a.word,b=a.word+w;bool\
    \ use=f<b;a.prepend.push_back(use);a.word=use?std::move(f):std::move(b);}return\
    \ a;\n}\ninline std::optional<std::pair<std::size_t,std::string>> force_equal_nearest_marker_distances(std::string\
    \ s,char mark='s',char other='u'){\n    if(mark==other)throw std::invalid_argument(\"\
    two distinct symbols\");\n    for(char c:s)if(c!=mark&&c!=other)throw std::invalid_argument(\"\
    outside alphabet\");\n    if(s.size()<2)return {};\n    std::size_t mutations=0;auto\
    \ make=[&](std::size_t i){if(s[i]!=mark){++mutations;s[i]=mark;}};make(0);make(s.size()-1);\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]==other&&s[i]==other)make(i);\n\
    \    return std::pair{mutations,s};\n}\ninline std::optional<std::string> letter_template_accepting_two_rejecting_third(std::string_view\
    \ a,std::string_view b,std::string_view c){\n    if(a.size()!=b.size()||a.size()!=c.size())return\
    \ {};\n    for(auto s:{a,b,c})if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase\");\n    std::string w;bool\
    \ denied=false;for(std::size_t i=0;i<a.size();++i){if(c[i]!=a[i]&&c[i]!=b[i]){w+=char(c[i]-'a'+'A');denied=true;}\n\
    \        else if(a[i]==b[i])w+=a[i];else{char z='a';while(z==a[i]||z==b[i])++z;w+=char(z-'a'+'A');}}\n\
    \    return denied?std::optional{w}:std::nullopt;\n}\nstruct UniformLiteralExpansionCount{bool\
    \ infinite;std::size_t power_of_two;};\ninline UniformLiteralExpansionCount count_a_replacements_from_uniform_source(std::size_t\
    \ source_length,std::string_view replacement){\n    if(replacement.empty())throw\
    \ std::invalid_argument(\"nonempty replacement\");\n    if(!source_length||replacement==\"\
    a\")return {false,0};\n    return replacement.find('a')==replacement.npos?UniformLiteralExpansionCount{false,source_length}:UniformLiteralExpansionCount{true,0};\n\
    }\ninline std::vector<std::string> fewest_equal_length_palindromes_from_character_bag(std::string_view\
    \ s){\n    if(s.empty())return {};\n    std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:s)++counts[c];std::size_t odd=0;for(auto n:counts)odd+=n%2;\n    std::size_t\
    \ pieces=1;for(;pieces<s.size();++pieces)if(s.size()%pieces==0&&((s.size()/pieces)%2?odd<=pieces:!odd))break;\n\
    \    auto len=s.size()/pieces;std::vector<std::string> p(pieces,std::string(len,'\
    \ '));\n    if(len%2){std::size_t j=0;for(std::size_t c=0;c<256;++c)if(counts[c]%2){p[j++][len/2]=static_cast<char>(c);--counts[c];}\n\
    \        for(std::size_t c=0;c<256&&j<pieces;++c)while(j<pieces&&counts[c]>=2){p[j++][len/2]=static_cast<char>(c);p[j++][len/2]=static_cast<char>(c);counts[c]-=2;}}\n\
    \    std::size_t c=0;for(auto& w:p)for(std::size_t i=0;i<len/2;++i){while(!counts[c])++c;w[i]=w[len-i-1]=static_cast<char>(c);counts[c]-=2;}return\
    \ p;\n}\nstruct EqualBinarySubsequencesPlan{std::vector<std::size_t> rotate_right,first,second;};\n\
    inline std::optional<EqualBinarySubsequencesPlan> rotate_one_subsequence_to_create_binary_twins(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    if(s.size()%2||std::count(s.begin(),s.end(),'1')%2)return {};\n\
    \    EqualBinarySubsequencesPlan p;char take='0';for(std::size_t i=0;i<s.size();i+=2){p.first.push_back(i);p.second.push_back(i+1);if(s[i]!=s[i+1]){p.rotate_right.push_back(s[i]==take?i:i+1);take=take=='0'?'1':'0';}}\n\
    \    return p;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_31_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],a,b,c;std::size_t t=1,n,k;if(op!=\"CF1550E\"&&op!=\"\
    CF1578H\"&&op!=\"CF883H\")std::cin>>t;\nwhile(t--){if(op==\"CF1550E\"){std::cin>>n>>k>>a;std::cout<<maximize_smallest_monochromatic_letter_run(a,int(k)).width;}\n\
    else if(op==\"CF1730D\"){std::cin>>n>>a>>b;std::cout<<(equal_rows_by_prefix_suffix_exchange(a,b)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1578H\"){std::cin>>a;std::cout<<*order_of_unit_arrow_type(a);}\n\
    else if(op==\"CF1451C\"){std::cin>>n>>k>>a>>b;std::cout<<(adjacent_reordering_with_equal_batch_promotions(a,b,k)?\"\
    Yes\":\"No\");}\nelse if(op==\"CF2180B\"){std::cin>>n;std::vector<std::string>w(n);for(auto&\
    \ s:w)std::cin>>s;std::cout<<least_word_by_ordered_whole_piece_end_inserts(w).word;}\n\
    else if(op==\"CF2178B\"){std::cin>>a;std::cout<<force_equal_nearest_marker_distances(a)->first;}\n\
    else if(op==\"CF1922A\"){std::cin>>n>>a>>b>>c;std::cout<<(letter_template_accepting_two_rejecting_third(a,b,c)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1674C\"){std::cin>>a>>b;auto p=count_a_replacements_from_uniform_source(a.size(),b);if(p.infinite)std::cout<<-1;else\
    \ std::cout<<(std::uint64_t{1}<<p.power_of_two);}\nelse if(op==\"CF883H\"){std::cin>>n>>a;std::cout<<fewest_equal_length_palindromes_from_character_bag(a).size();}\n\
    else if(op==\"CF1736D\"){std::cin>>n>>a;std::cout<<(rotate_one_subsequence_to_create_binary_twins(a)?\"\
    YES\":\"NO\");}\nelse return 3;\nstd::cout<<' ';}}\n"
  code: '#include "../daily/string/WordCompositionAndRailRepairs.hpp"

    #include <iostream>

    using namespace eez::daily;

    int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],a,b,c;std::size_t
    t=1,n,k;if(op!="CF1550E"&&op!="CF1578H"&&op!="CF883H")std::cin>>t;

    while(t--){if(op=="CF1550E"){std::cin>>n>>k>>a;std::cout<<maximize_smallest_monochromatic_letter_run(a,int(k)).width;}

    else if(op=="CF1730D"){std::cin>>n>>a>>b;std::cout<<(equal_rows_by_prefix_suffix_exchange(a,b)?"YES":"NO");}

    else if(op=="CF1578H"){std::cin>>a;std::cout<<*order_of_unit_arrow_type(a);}

    else if(op=="CF1451C"){std::cin>>n>>k>>a>>b;std::cout<<(adjacent_reordering_with_equal_batch_promotions(a,b,k)?"Yes":"No");}

    else if(op=="CF2180B"){std::cin>>n;std::vector<std::string>w(n);for(auto& s:w)std::cin>>s;std::cout<<least_word_by_ordered_whole_piece_end_inserts(w).word;}

    else if(op=="CF2178B"){std::cin>>a;std::cout<<force_equal_nearest_marker_distances(a)->first;}

    else if(op=="CF1922A"){std::cin>>n>>a>>b>>c;std::cout<<(letter_template_accepting_two_rejecting_third(a,b,c)?"YES":"NO");}

    else if(op=="CF1674C"){std::cin>>a>>b;auto p=count_a_replacements_from_uniform_source(a.size(),b);if(p.infinite)std::cout<<-1;else
    std::cout<<(std::uint64_t{1}<<p.power_of_two);}

    else if(op=="CF883H"){std::cin>>n>>a;std::cout<<fewest_equal_length_palindromes_from_character_bag(a).size();}

    else if(op=="CF1736D"){std::cin>>n>>a;std::cout<<(rotate_one_subsequence_to_create_binary_twins(a)?"YES":"NO");}

    else return 3;

    std::cout<<'' '';}}

    '
  dependsOn:
  - daily/string/WordCompositionAndRailRepairs.hpp
  isVerificationFile: false
  path: tests/sequence_text2_31_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_31_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_31_samples.cpp
- /library/tests/sequence_text2_31_samples.cpp.html
title: tests/sequence_text2_31_samples.cpp
---
