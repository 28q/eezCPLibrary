---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/LyndonFactorization.hpp
    title: "Lyndon \u5206\u89E3\u3068\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5DE1\u56DE\
      \u30B7\u30D5\u30C8"
  - icon: ':warning:'
    path: daily/string/WordMultiplicityAndEditingProfiles.hpp
    title: "\u6587\u5B57\u306E\u91CD\u8907\u5EA6\u30FB\u533A\u9593\u306E\u6570\u3048\
      \u4E0A\u3052\u3068\u7DE8\u96C6\u7BC4\u56F2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordMultiplicityAndEditingProfiles.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordMultiplicityAndEditingProfiles.hpp.html\n\
    #line 2 \"daily/string/LyndonFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::vector<std::size_t>\
    \ lyndon_factor_boundaries(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> cuts{0};\n    for (std::size_t i\
    \ = 0; i < n;) {\n        auto j = i + 1, k = i;\n        while (j < n && !less(s[j],\
    \ s[k])) {\n            k = less(s[k], s[j]) ? i : k + 1;\n            ++j;\n\
    \        }\n        const auto len = j - k;\n        while (i <= k) {\n      \
    \      i += len;\n            cuts.push_back(i);\n        }\n    }\n    return\
    \ cuts;\n}\n\nstruct CyclicRotation {\n    std::size_t start = 0;\n    std::size_t\
    \ period = 0;\n};\n\ntemplate<class Seq, class Less = std::less<>>\nCyclicRotation\
    \ minimal_cyclic_rotation(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    const auto at = [&](std::size_t i) -> decltype(auto) { return\
    \ s[i < n ? i : i - n]; };\n    CyclicRotation out;\n    // Duval's algorithm\
    \ on the virtual concatenation S + S.\n    for (std::size_t i = 0; i < n;) {\n\
    \        out.start = i;\n        auto j = i + 1, k = i;\n        while (j < n\
    \ + n && !less(at(j), at(k))) {\n            k = less(at(k), at(j)) ? i : k +\
    \ 1;\n            ++j;\n        }\n        out.period = j - k;\n        while\
    \ (i <= k) i += out.period;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/string/WordMultiplicityAndEditingProfiles.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#line 8 \"daily/string/WordMultiplicityAndEditingProfiles.hpp\"\
    \n#include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #line 17 \"daily/string/WordMultiplicityAndEditingProfiles.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace multiplicity_detail {\nusing U=std::uint64_t;\nconstexpr\
    \ U mod=1000000007;\ninline int length(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"word too long\");return int(s.size());}\ninline int vowel(char\
    \ c){switch(c){case 'a':return 0;case 'e':return 1;case 'i':return 2;case 'o':return\
    \ 3;case 'u':return 4;default:return -1;}}\n}\nstruct MaximumFrequencyBeauty {std::size_t\
    \ score;std::uint64_t ways;};\ninline std::optional<MaximumFrequencyBeauty> count_best_distinct_letter_extractions(std::string_view\
    \ s,std::size_t k){\n    using namespace multiplicity_detail;std::array<std::size_t,256>\
    \ freq{};for(unsigned char c:s)++freq[c];\n    if(!k)return MaximumFrequencyBeauty{0,1};\n\
    \    std::sort(freq.begin(),freq.end(),std::greater<>());if(k>256||!freq[k-1])return\
    \ {};\n    auto t=freq[k-1];std::size_t fixed=0,ties=0,score=0;U ways=1;\n   \
    \ for(auto v:freq){if(v>t){ways=ways*(v%mod)%mod;score+=v;++fixed;}if(v==t)++ties;}\n\
    \    auto need=k-fixed;std::vector<U> choose(need+1);choose[0]=1;for(std::size_t\
    \ i=0;i<ties;++i)for(auto j=std::min(need,i+1);j;j--)choose[j]=(choose[j]+choose[j-1])%mod;\n\
    \    for(std::size_t i=0;i<need;++i)ways=ways*(t%mod)%mod;\n    return MaximumFrequencyBeauty{score+need*t,ways*choose[need]%mod};\n\
    }\n// Required multiplicities for labeled, distinct alphabet members; others unrestricted.\n\
    inline std::uint64_t count_words_covering_letter_inventory(int n,int alphabet,std::span<const\
    \ int> required){\n    using namespace multiplicity_detail;\n    if(n<0||alphabet<0||alphabet>256||required.size()>std::size_t(alphabet))throw\
    \ std::invalid_argument(\"invalid alphabet\");\n    std::vector<std::size_t> stride;std::size_t\
    \ states=1;std::int64_t sum=0;\n    for(auto x:required){if(x<=0)throw std::invalid_argument(\"\
    nonpositive requirement\");sum+=x;}\n    if(sum>n)return 0;\n    for(auto x:required){stride.push_back(states);if(states>1000000/(std::size_t(x)+1))throw\
    \ std::length_error(\"inventory DP exceeds one million cells\");states*=std::size_t(x)+1;}\n\
    \    std::vector<U> a(states),b(states);a[0]=1;\n    for(int i=0;i<n;++i){std::fill(b.begin(),b.end(),0);for(std::size_t\
    \ st=0;st<states;++st){if(a[st]){\n        b[st]=(b[st]+a[st]*(alphabet-required.size()))%mod;\n\
    \        for(std::size_t j=0;j<required.size();++j){auto dest=(st/stride[j])%(std::size_t(required[j])+1)==std::size_t(required[j])?st:st+stride[j];b[dest]=(b[dest]+a[st])%mod;}\n\
    \    }}\n        a.swap(b);\n    }return a.back();\n}\nstruct RepeatedUniformFactor{unsigned\
    \ char letter;int length;};\ninline std::optional<RepeatedUniformFactor> longest_uniform_factor_with_k_starts(std::string_view\
    \ s,int k){\n    const int n=multiplicity_detail::length(s);if(k<1)throw std::invalid_argument(\"\
    nonpositive occurrence count\");\n    std::array<std::vector<int>,256> runs;for(int\
    \ l=0;l<n;){int r=l+1;while(r<n&&s[l]==s[r])++r;runs[static_cast<unsigned char>(s[l])].push_back(r-l);l=r;}\n\
    \    auto feasible=[&](int len)->int{for(int c=0;c<256;++c){int cnt=0;for(int\
    \ h:runs[c])if(h>=len)cnt+=h-len+1;if(cnt>=k)return c;}return -1;};\n    int a=0,b=n+1;while(b-a>1){int\
    \ mid=a+(b-a)/2;if(feasible(mid)>=0)a=mid;else b=mid;}\n    if(!a)return {};\n\
    \    return RepeatedUniformFactor{static_cast<unsigned char>(feasible(a)),a};\n\
    }\ninline std::uint64_t count_factors_dominating_squared_zeros(std::string_view\
    \ s){\n    int n=multiplicity_detail::length(s);std::vector<int> zeros;for(int\
    \ i=0;i<n;++i){if(s[i]=='0')zeros.push_back(i);else if(s[i]!='1')throw std::invalid_argument(\"\
    expected bits\");}zeros.push_back(n);\n    std::uint64_t ans=0;std::size_t first=0;for(int\
    \ l=0;l<n;++l){while(zeros[first]<l)++first;ans+=zeros[first]-l;\n        for(std::size_t\
    \ j=first;j+1<zeros.size();++j){auto z=std::int64_t(j-first+1);auto len=z*z+z;if(len>n-l)break;auto\
    \ earliest=std::max<std::int64_t>(zeros[j]+1,l+len);\n            if(earliest<=zeros[j+1])ans+=std::uint64_t(zeros[j+1]-earliest+1);\n\
    \        }\n    }return ans;\n}\ninline std::uint64_t count_balanced_vowel_factors_with_product_multiple(std::string_view\
    \ s,int k){\n    using namespace multiplicity_detail;if(k<1||k>1000)throw std::invalid_argument(\"\
    expected 1..1000\");int n=length(s),step=1;while(step*step%k)++step;\n    std::map<std::pair<int,int>,U>\
    \ freq;freq[{0,0}]=1;int balance=0;U ans=0;for(int i=0;i<n;++i){balance+=vowel(s[i])<0?-1:1;auto&\
    \ f=freq[{balance,(i+1)%(2*step)}];ans+=f;++f;}return ans;\n}\ninline std::uint64_t\
    \ count_factors_with_all_vowels_and_k_other(std::string_view s,int k){\n    int\
    \ n=multiplicity_detail::length(s);if(k<0)throw std::invalid_argument(\"negative\
    \ consonant count\");\n    auto atmost=[&](int bound){std::uint64_t ret=0;if(bound<0)return\
    \ ret;std::array<int,5> pos;pos.fill(-1);int l=0,non=0;\n        for(int i=0;i<n;++i){int\
    \ c=multiplicity_detail::vowel(s[i]);if(c<0)++non;else pos[c]=i;while(non>bound)non-=multiplicity_detail::vowel(s[l++])<0;auto\
    \ last=*std::min_element(pos.begin(),pos.end());if(last>=l)ret+=last-l+1;}return\
    \ ret;};\n    return atmost(k)-atmost(k-1);\n}\ninline std::uint64_t count_factors_with_a_kfold_letter(std::string_view\
    \ s,int k){\n    int n=multiplicity_detail::length(s);if(k<1)throw std::invalid_argument(\"\
    nonpositive frequency\");std::array<int,256> freq{};int l=0;std::uint64_t ans=0;\n\
    \    for(int r=0;r<n;++r){auto c=static_cast<unsigned char>(s[r]);++freq[c];while(freq[c]>=k)--freq[static_cast<unsigned\
    \ char>(s[l++])];ans+=l;}return ans;\n}\ninline std::vector<std::size_t> group_independent_parity_rotations(std::span<const\
    \ std::string> words){\n    std::map<std::pair<std::string,std::string>,std::size_t>\
    \ ids;std::vector<std::size_t> which;which.reserve(words.size());\n    for(auto&\
    \ w:words){std::pair<std::string,std::string> k;for(std::size_t i=0;i<w.size();++i)(i%2?k.second:k.first)+=w[i];\n\
    \        auto norm=[](std::string& s){if(!s.empty())std::rotate(s.begin(),s.begin()+minimal_cyclic_rotation(s).start,s.end());};norm(k.first);norm(k.second);\n\
    \        auto [at,ok]=ids.emplace(std::move(k),ids.size());(void)ok;which.push_back(at->second);\n\
    \    }return which;\n}\ninline std::vector<std::pair<std::size_t,std::size_t>>\
    \ mismatch_patch_intervals(std::string_view source,std::string_view target){\n\
    \    if(source.size()!=target.size())throw std::invalid_argument(\"unequal lengths\"\
    );\n    std::vector<std::pair<std::size_t,std::size_t>> parts;for(std::size_t\
    \ i=0;i<source.size();){if(source[i]==target[i]){++i;continue;}\n        auto\
    \ j=i;while(j<source.size()&&source[j]!=target[j])++j;parts.emplace_back(i,j);i=j;\n\
    \    }return parts;\n}\n// [l,r) with one deletion making a palindrome. A longest\
    \ interval is returned.\n\ninline std::vector<std::size_t> longest_common_columns_sorting_each_word(std::span<const\
    \ std::string> rows) {\n    if(rows.empty())return {};\n    const auto n=rows.front().size();\n\
    \    for(const auto& row:rows) if(row.size()!=n)throw std::invalid_argument(\"\
    column deletion needs equal-width rows\");\n    if(!n)return {};\n    std::vector<std::size_t>\
    \ dp(n,1),back(n,n);\n    std::size_t best=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        for(std::size_t j=0;j<i;++j){\n            if(dp[j]+1<=dp[i])continue;\n\
    \            bool ok=true;\n            for(const auto& row:rows)if(static_cast<unsigned\
    \ char>(row[j])>static_cast<unsigned char>(row[i])){ok=false;break;}\n       \
    \     if(ok){dp[i]=dp[j]+1;back[i]=j;}\n        }\n        if(dp[i]>dp[best])best=i;\n\
    \    }\n    std::vector<std::size_t> out;\n    for(auto i=best;i<n;i=back[i])out.push_back(i);\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\ninline std::pair<int,int>\
    \ longest_factor_palindromic_after_one_erasure(std::string_view s){\n    int n=multiplicity_detail::length(s);std::vector<unsigned\
    \ char> pal(n+1,1),near(n+1,1),p2(n+1,1),a2(n+1,1);\n    std::pair<int,int> best{0,n?1:0};for(int\
    \ len=2;len<=n;++len){\n        for(int l=0;l<=n-len;++l){int r=l+len-1;bool eq=s[l]==s[r];auto\
    \ x=eq&&p2[l+1],y=(eq&&a2[l+1])||pal[l]||pal[l+1];p2[l]=x;a2[l]=y;if(y&&len>best.second-best.first)best={l,r+1};}\n\
    \        pal.swap(p2);near.swap(a2);\n    }return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"tests/sequence_text2_41_samples.cpp\"\n#include <iostream>\nusing namespace\
    \ eez::daily;using S=std::string;\nint main(int argc,char** argv){if(argc!=2)return\
    \ 2;S op=argv[1],s,t;int k;\nif(op==\"LC960\"){int n;std::cin>>n;std::vector<S>\
    \ a(n);for(auto& w:a)std::cin>>w;std::cout<<a.at(0).size()-longest_common_columns_sorting_each_word(a).size();}\n\
    else if(op==\"LC2842\"){std::cin>>s>>k;auto p=count_best_distinct_letter_extractions(s,k);std::cout<<(p?p->ways:0);}\n\
    else if(op==\"LC2930\"){std::cin>>k;std::array<int,3> need{1,2,1};std::cout<<count_words_covering_letter_inventory(k,26,need);}\n\
    else if(op==\"LC2982\"){std::cin>>s;auto p=longest_uniform_factor_with_k_starts(s,3);std::cout<<(p?p->length:-1);}\n\
    else if(op==\"LC3234\"){std::cin>>s;std::cout<<count_factors_dominating_squared_zeros(s);}\n\
    else if(op==\"LC2949\"){std::cin>>s>>k;std::cout<<count_balanced_vowel_factors_with_product_multiple(s,k);}\n\
    else if(op==\"LC3306\"){std::cin>>s>>k;std::cout<<count_factors_with_all_vowels_and_k_other(s,k);}\n\
    else if(op==\"LC3325\"){std::cin>>s>>k;std::cout<<count_factors_with_a_kfold_letter(s,k);}\n\
    else if(op==\"LC3999\"){std::cin>>k;std::vector<S> w(k);for(auto& x:w)std::cin>>x;auto\
    \ groups=group_independent_parity_rotations(w);std::cout<<(groups.empty()?0:1+*std::max_element(groups.begin(),groups.end()));}\n\
    else if(op==\"LC4106\"){std::cin>>s>>t;for(auto [l,r]:mismatch_patch_intervals(s,t))std::cout<<2<<'\
    \ '<<s.substr(l,r-l)<<' '<<t.substr(l,r-l)<<' ';}\nelse if(op==\"LC3844\"){std::cin>>s;auto\
    \ [l,r]=longest_factor_palindromic_after_one_erasure(s);std::cout<<r-l;}\nelse\
    \ return 3;}\n"
  code: '#include "../daily/string/WordMultiplicityAndEditingProfiles.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;

    int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int k;

    if(op=="LC960"){int n;std::cin>>n;std::vector<S> a(n);for(auto& w:a)std::cin>>w;std::cout<<a.at(0).size()-longest_common_columns_sorting_each_word(a).size();}

    else if(op=="LC2842"){std::cin>>s>>k;auto p=count_best_distinct_letter_extractions(s,k);std::cout<<(p?p->ways:0);}

    else if(op=="LC2930"){std::cin>>k;std::array<int,3> need{1,2,1};std::cout<<count_words_covering_letter_inventory(k,26,need);}

    else if(op=="LC2982"){std::cin>>s;auto p=longest_uniform_factor_with_k_starts(s,3);std::cout<<(p?p->length:-1);}

    else if(op=="LC3234"){std::cin>>s;std::cout<<count_factors_dominating_squared_zeros(s);}

    else if(op=="LC2949"){std::cin>>s>>k;std::cout<<count_balanced_vowel_factors_with_product_multiple(s,k);}

    else if(op=="LC3306"){std::cin>>s>>k;std::cout<<count_factors_with_all_vowels_and_k_other(s,k);}

    else if(op=="LC3325"){std::cin>>s>>k;std::cout<<count_factors_with_a_kfold_letter(s,k);}

    else if(op=="LC3999"){std::cin>>k;std::vector<S> w(k);for(auto& x:w)std::cin>>x;auto
    groups=group_independent_parity_rotations(w);std::cout<<(groups.empty()?0:1+*std::max_element(groups.begin(),groups.end()));}

    else if(op=="LC4106"){std::cin>>s>>t;for(auto [l,r]:mismatch_patch_intervals(s,t))std::cout<<2<<''
    ''<<s.substr(l,r-l)<<'' ''<<t.substr(l,r-l)<<'' '';}

    else if(op=="LC3844"){std::cin>>s;auto [l,r]=longest_factor_palindromic_after_one_erasure(s);std::cout<<r-l;}

    else return 3;}

    '
  dependsOn:
  - daily/string/WordMultiplicityAndEditingProfiles.hpp
  - daily/string/LyndonFactorization.hpp
  isVerificationFile: false
  path: tests/sequence_text2_41_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_41_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_41_samples.cpp
- /library/tests/sequence_text2_41_samples.cpp.html
title: tests/sequence_text2_41_samples.cpp
---
