---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/LyndonFactorization.hpp
    title: "Lyndon \u5206\u89E3\u3068\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5DE1\u56DE\
      \u30B7\u30D5\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_41.cpp
    title: tests/sequence_text2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_41_samples.cpp
    title: tests/sequence_text2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordMultiplicityAndEditingProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMultiplicityAndEditingProfiles.hpp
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
    \        pal.swap(p2);near.swap(a2);\n    }return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMultiplicityAndEditingProfiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordMultiplicityAndEditingProfiles.hpp.html\n\
    #include \"LyndonFactorization.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cstdint>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace multiplicity_detail {\nusing U=std::uint64_t;\nconstexpr U mod=1000000007;\n\
    inline int length(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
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
    \        pal.swap(p2);near.swap(a2);\n    }return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/LyndonFactorization.hpp
  isVerificationFile: false
  path: daily/string/WordMultiplicityAndEditingProfiles.hpp
  requiredBy:
  - tests/sequence_text2_41_samples.cpp
  - tests/sequence_text2_41.cpp
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordMultiplicityAndEditingProfiles.hpp
layout: document
title: "\u6587\u5B57\u306E\u91CD\u8907\u5EA6\u30FB\u533A\u9593\u306E\u6570\u3048\u4E0A\
  \u3052\u3068\u7DE8\u96C6\u7BC4\u56F2"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-best-distinct-letter-extractions-by-global-frequency"></a>

## 相異なるK文字を抜き出すとき頻度和が最大の取り方を数える

文字列から異なるK文字を部分列として選ぶ。選んだ各文字の元の出現数の和を最大にし、その値と最適な添字集合の個数を求める。

- **API:** `count_best_distinct_letter_extractions(s,k)`。バイト列。K=0は空部分列一通り。
- **根拠:** 頻度の上位K種類が最善で、同点の境界のみ組合せが残る。各種類から添字を一つ選ぶ方法数は出現数の積。選んだ添字は順序を一意に定める。
- **計算量:** アルファベット幅A=256として $O(N+A^2)$ 時間、$O(A)$ 空間。

<a id="text-count-words-capable-of-covering-letter-quotas-after-reordering"></a>

## 並べ替えて必要な多重度を覆える長さNの語を数える

A種類の文字を使い、指定文字別の必要個数を全て満たす長さNの語を数える。これは並べ替え後に対象語を連続して含められる条件に等しい。

- **API:** `count_words_covering_letter_inventory(n,alphabet,required)`。Aは0～256。requiredは異なるラベルごとの正の必要数。必要総量がNを超えれば0。状態数は百万まで。
- **根拠:** 各指定文字の出現数を必要個数で打ち切った直積状態を用いる。未指定文字はどれを末尾に付けても状態が変わらないため、種類数を掛ける。
- **計算量:** 状態数 $S=\prod_i(q_i+1)$、指定数Dとして $O(NS(D+1))$ 時間、$O(S+D)$ 空間。

<a id="text-longest-uniform-factor-with-at-least-k-overlapping-starts"></a>

## K箇所以上で重なってよい同字連続語の最長を求める

本文中のK個以上の異なる開始位置で現れる、単一文字の繰り返しだけからなる部分語の最大長を求める。

- **API:** `longest_uniform_factor_with_k_starts(s,k)`。長さはINT_MAX未満。Kは正。
- **根拠:** 長さhの極大ランは候補長Lの開始位置をmax(0,h−L+1)個もつ。同一文字のランで合計した数がKに達するかはLについて単調。
- **計算量:** $O((N+256)\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-binary-factors-with-ones-at-least-squared-zeros"></a>

## 1の個数が0の個数の二乗以上になる区間を数える

二進列の非空な連続区間で、1の個数が0の個数の二乗以上のものを数える。

- **API:** `count_factors_dominating_squared_zeros(s)`。長さはINT_MAX未満。
- **根拠:** 左端と含む0の個数zを決めれば可能な右端は連続区間である。必要長は $z^2+z$。0の位置に直接飛び、必要長が残りを超えた時に打ち切る。
- **計算量:** $O(N\sqrt{N})$ 時間、$O(N)$ 空間。

<a id="text-count-vowel-balanced-factors-with-divisible-cross-product"></a>

## 母音数と子音数が等しく積がKの倍数である区間を数える

英小文字列について母音とそれ以外が同数で、その双方の個数の積がKの倍数となる非空区間を数える。

- **API:** `count_balanced_vowel_factors_with_product_multiple(s,k)`。母音はaeiou。1≤K≤1000、長さはINT_MAX未満。
- **根拠:** 母音数と子音数の差を接頭和にする。共通個数xの二乗がKで割り切れる条件は、二乗がKの倍数となる最小正整数dの倍数であることと同値（各素因数の必要指数で確認）。長さは2dの倍数なので接頭差と添字剰余が両方一致する端点を数える。
- **計算量:** $O(K+N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-factors-covering-all-vowels-with-exact-consonant-budget"></a>

## 全母音を含み子音がちょうどK個の区間を数える

英小文字列の非空区間のうちaeiouを全種類少なくとも一度含み、それ以外がちょうどK個のものを数える。

- **API:** `count_factors_with_all_vowels_and_k_other(s,k)`。Kは非負。長さはINT_MAX未満。
- **根拠:** 右端を固定する。高々K個の子音という条件は左端の下限、五母音の直近位置の最小は左端の上限になる。両者の交差の長さを足し、高々K−1を引く。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-count-factors-having-a-letter-at-least-k-times"></a>

## いずれかの文字がK回以上現れる区間を数える

本文の非空な部分文字列で、少なくとも一種類の文字がK回以上現れるものを開始終了位置の組として数える。

- **API:** `count_factors_with_a_kfold_letter(s,k)`。バイト語、Kは正、長さはINT_MAX未満。
- **根拠:** 新しい右端の文字だけがしきい値を越えうる。左端を進めて全ての頻度をK未満に戻すと、それより前の左端を選ぶ場合がちょうど条件を満たす。
- **計算量:** $O(N)$ 時間、$O(256)$ 空間。

<a id="text-group-words-by-independent-even-and-odd-rotations"></a>

## 偶奇位置ごとの独立回転で同値な語を分類する

各語の偶数位置と奇数位置の部分列をそれぞれ独立に巡回移動できる。互いに移れる語に同じグループ番号を付ける。

- **API:** `group_independent_parity_rotations(words)`。各語の長さは異なってよい。空の側は空の正規形。
- **根拠:** 二つの偶奇列を分離し、それぞれ最小巡回語に正規化する。二つの正規形が両方等しい場合に限り独立回転で相互に移れる。
- **計算量:** 総長L・語数D・最大長Wで $O(L+D(W+1)\log(D+1))$ 時間、$O(L+D)$ 空間。

<a id="text-decompose-positionwise-word-patch-into-disagreements"></a>

## 文字が異なる箇所だけを覆う極大な修正区間へ分ける

等長の二語に対し、全位置が不一致で隣の一致位置を含まない極大な半開区間を、左から全て求める。

- **API:** `mismatch_patch_intervals(source,target)`。挿入や削除を伴うアラインメントは行わない。
- **根拠:** 左から最初の不一致で区間を開き、次の一致（または末尾）の直前まで含める。次に再開した時には間に一致点があるので、得られる分割は一意で最少個数。
- **計算量:** $O(N)$ 時間、区間数Hに対し出力 $O(H)$ 空間。

<a id="text-longest-factor-palindromic-after-exactly-one-erasure"></a>

互換用の見出しです。現在のカタログでは [統合先の解説](BinaryRepairsAndIndexedRewrites.hpp.html#text-longest-factor-palindrome-after-one-erasure) に一本化しています。旧APIとこのリンク先は引き続き使えます。

## ちょうど一文字消すと回文になる最長の連続区間を求める

本文の非空な一区間を選び、ちょうど一文字を消して残りが回文となる条件で区間長を最大化する。

- **API:** `longest_factor_palindromic_after_one_erasure(s)`。長さはINT_MAX未満。1字を消して空になる場合も回文とする。
- **根拠:** 各長さについて通常の回文と一字削除可能の二状態を持つ。端を消すなら残りが通常回文、内部を消すなら両端が一致して内部が一字削除可能。長さ1と2の差しか使わないので帯を使い回す。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-retain-common-columns-sorting-each-word"></a>

## 共通の列削除で各語を行内非減少にする

同じ長さの語が複数ある。全語で同じ位置を削除し、各語がそれぞれバイト昇順（同値可）となるようにする。残せる列数が最大となる列番号を求める。

- **API:** `longest_common_columns_sorting_each_word(rows)`。保持列番号の狭義昇順列。最少削除数は元の幅と保持数の差。符号なしバイト順。空の行集合は空を返し、幅が不一致なら例外。行どうしの辞書順は問わない。
- **根拠:** 列iの直前に保持できる列jは、j<iかつ全行で列jの文字が列i以下となるものに限る。この関係は推移的なので、最後の列ごとの最長長と一つ前の列を記録すれば最適解を復元できる。
- **計算量:** 行数H・列数Wで $O(HW^2+H)$ 時間、入力以外 $O(W)$ 空間。
- **出典:** [LC960](https://leetcode.com/problems/delete-columns-to-make-sorted-iii/)。

## 使用例

~~~cpp
#include "daily/string/WordMultiplicityAndEditingProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::string> rows = {"babca","bbazb"};
    assert(longest_common_columns_sorting_each_word(rows).size()==2);
    assert(count_factors_dominating_squared_zeros("00011")==5);
    assert(count_factors_with_all_vowels_and_k_other("aeiou",0)==1);
    auto p=longest_factor_palindromic_after_one_erasure("zzabba");
    assert(p.second-p.first==5);
}
~~~
