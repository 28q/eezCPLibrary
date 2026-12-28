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
    #line 2 \"tests/sequence_text2_41.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void profile(){words(\"aeb\",7,[](S s){std::array<int,256>\
    \ freq{};for(unsigned char c:s)++freq[c];for(int k=0;k<=4;++k){int score=-1,ways=0;for(unsigned\
    \ m=0;m<1u<<s.size();++m){std::set<char> used;int sum=0,take=0;for(Z i=0;i<s.size();++i)if(m>>i&1){++take;sum+=freq[static_cast<unsigned\
    \ char>(s[i])];used.insert(s[i]);}\n        if(take!=k||used.size()!=Z(k))continue;\n\
    \        if(sum>score){score=sum;ways=0;}if(score==sum)++ways;}\n        auto\
    \ got=count_best_distinct_letter_extractions(s,k);assert(bool(got)==(score>=0));if(got)assert(int(got->score)==score&&int(got->ways)==ways);++checks;\n\
    \    }\n    std::map<S,int> occ;std::array<int,6> freqhit{},balanced{};int longest=0;\n\
    \    for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r){auto w=s.substr(l,r-l);std::map<char,int>\
    \ f;int v=0;for(char c:w){++f[c];v+=c=='a'||c=='e';}if(f.size()==1)++occ[w];for(int\
    \ k=1;k<=5;++k){int hi=0;for(auto [c,x]:f){(void)c;hi=std::max(hi,x);}freqhit[k]+=hi>=k;balanced[k]+=(2*v==int(w.size())&&v*v%k==0);}\n\
    \        for(Z j=0;j<w.size();++j){auto v0=w;v0.erase(j,1);if(std::equal(v0.begin(),v0.end(),v0.rbegin()))longest=std::max(longest,int(w.size()));}\n\
    \    }\n    for(int k=1;k<=5;++k){int best=0;for(auto& [w,n]:occ)if(n>=k)best=std::max(best,int(w.size()));auto\
    \ p=longest_uniform_factor_with_k_starts(s,k);assert((p?p->length:0)==best);if(p)assert(occ[S(best,char(p->letter))]>=k);\n\
    \        assert(count_factors_with_a_kfold_letter(s,k)==std::uint64_t(freqhit[k]));assert(count_balanced_vowel_factors_with_product_multiple(s,k)==std::uint64_t(balanced[k]));checks+=3;}\n\
    \    auto [l,r]=longest_factor_palindromic_after_one_erasure(s);assert(r-l==longest);if(r>l){auto\
    \ w=s.substr(l,r-l);bool ok=false;for(Z j=0;j<w.size();++j){auto v=w;v.erase(j,1);ok|=std::equal(v.begin(),v.end(),v.rbegin());}assert(ok);}++checks;\n\
    });}\nstatic void other(){for(int k=0;k<=3;++k){for(int n=0;n<=6;++n){for(int\
    \ a=1;a<=3;++a){for(int b=1;b<=3;++b){std::vector<int> need;if(k>0)need.push_back(a);if(k>1)need.push_back(b);if(k>2)need.push_back(1);int\
    \ abc=3,ans=0;words(\"abc\",n,[&](const S&s){if(int(s.size())!=n)return;bool ok=true;for(Z\
    \ j=0;j<need.size();++j)ok&=std::count(s.begin(),s.end(),char('a'+j))>=need[j];ans+=ok;});assert(count_words_covering_letter_inventory(n,abc,need)==std::uint64_t(ans));++checks;}}}}\n\
    \    words(\"10\",10,[](S s){int ans=0;for(Z l=0;l<s.size();++l){int zero=0,one=0;for(auto\
    \ r=l;r<s.size();++r){if(s[r]=='1')++one;else ++zero;ans+=one>=zero*zero;}}assert(count_factors_dominating_squared_zeros(s)==std::uint64_t(ans));++checks;});\n\
    \    words(\"aeioux\",6,[](const S&s){std::array<int,4> h{};for(Z l=0;l<s.size();++l){std::set<char>\
    \ v;Z x=0;for(auto r=l;r<s.size();++r){if(s[r]=='x')++x;else v.insert(s[r]);if(v.size()==5&&x<h.size())++h[x];}}\n\
    \        for(int k=0;k<4;++k){assert(count_factors_with_all_vowels_and_k_other(s,k)==std::uint64_t(h[k]));++checks;}});\n\
    \    std::vector<S> ws;words(\"ab\",7,[&](S s){ws.push_back(s);});auto group=group_independent_parity_rotations(ws);for(Z\
    \ i=0;i<ws.size();++i){auto s=ws[i];std::set<S> reachable;for(Z a=0;a<std::max<Z>(1,(s.size()+1)/2);++a)for(Z\
    \ b=0;b<std::max<Z>(1,s.size()/2);++b){auto w=s;for(Z j=0;j<s.size();++j){auto\
    \ n=(s.size()+(j%2?0:1))/2;w[j]=s[(j%2)+2*((j/2+(j%2?b:a))%n)];}reachable.insert(w);}\n\
    \        for(Z j=0;j<ws.size();++j){assert((group[i]==group[j])==reachable.contains(ws[j]));++checks;if(s.size()!=ws[j].size())continue;auto\
    \ ranges=mismatch_patch_intervals(s,ws[j]);auto v=s;std::vector<int> changed(s.size());Z\
    \ prev=0;bool first=true;for(auto [l,r]:ranges){assert(l<r&&r<=s.size()&&(first||l>prev));first=false;prev=r;for(auto\
    \ k=l;k<r;++k){v[k]=ws[j][k];++changed[k];}}assert(v==ws[j]);for(Z k=0;k<s.size();++k)assert(changed[k]==(s[k]!=ws[j][k]));++checks;}\n\
    \    }\n}\n\nstatic void columns_oracle(){\n    auto compare=[](const std::vector<S>&\
    \ rows){\n        auto ids=longest_common_columns_sorting_each_word(rows);const\
    \ std::size_t n=rows.empty()?0:rows.front().size();\n        auto fits=[&](const\
    \ std::vector<std::size_t>& selected){\n            for(const S& row:rows){int\
    \ previous=-1;for(auto i:selected){int value=static_cast<unsigned char>(row.at(i));if(value<previous)return\
    \ false;previous=value;}}\n            return true;\n        };\n        std::size_t\
    \ best=0;\n        for(unsigned m=0;m<(1U<<n);++m){std::vector<std::size_t> cols;for(std::size_t\
    \ i=0;i<n;++i)if(m&(1U<<i))cols.push_back(i);if(fits(cols))best=std::max(best,cols.size());}\n\
    \        assert(ids.size()==best&&fits(ids)&&std::is_sorted(ids.begin(),ids.end())&&std::adjacent_find(ids.begin(),ids.end())==ids.end());++checks;\n\
    \    };\n    compare({});compare({\"\",\"\"});compare({S(\"a\\0b\",3), S{static_cast<char>(255),'a','z'}});\n\
    \    for(int n=1;n<=4;++n){\n        std::vector<S> rows;words(\"ab\",n,[&](const\
    \ S& s){if(int(s.size())==n)rows.push_back(s);});\n        for(const auto& a:rows){for(const\
    \ auto& b:rows){for(const auto& c:rows)compare({a,b,c});}}\n    }\n    bool threw=false;try{longest_common_columns_sorting_each_word(std::vector<S>{\"\
    a\",\"ab\"});}catch(const std::invalid_argument&){threw=true;}assert(threw);++checks;\n\
    }\nint main(){columns_oracle();profile();other();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/WordMultiplicityAndEditingProfiles.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class F>static\
    \ void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static void profile(){words(\"aeb\",7,[](S s){std::array<int,256> freq{};for(unsigned\
    \ char c:s)++freq[c];for(int k=0;k<=4;++k){int score=-1,ways=0;for(unsigned m=0;m<1u<<s.size();++m){std::set<char>\
    \ used;int sum=0,take=0;for(Z i=0;i<s.size();++i)if(m>>i&1){++take;sum+=freq[static_cast<unsigned\
    \ char>(s[i])];used.insert(s[i]);}\n        if(take!=k||used.size()!=Z(k))continue;\n\
    \        if(sum>score){score=sum;ways=0;}if(score==sum)++ways;}\n        auto\
    \ got=count_best_distinct_letter_extractions(s,k);assert(bool(got)==(score>=0));if(got)assert(int(got->score)==score&&int(got->ways)==ways);++checks;\n\
    \    }\n    std::map<S,int> occ;std::array<int,6> freqhit{},balanced{};int longest=0;\n\
    \    for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r){auto w=s.substr(l,r-l);std::map<char,int>\
    \ f;int v=0;for(char c:w){++f[c];v+=c=='a'||c=='e';}if(f.size()==1)++occ[w];for(int\
    \ k=1;k<=5;++k){int hi=0;for(auto [c,x]:f){(void)c;hi=std::max(hi,x);}freqhit[k]+=hi>=k;balanced[k]+=(2*v==int(w.size())&&v*v%k==0);}\n\
    \        for(Z j=0;j<w.size();++j){auto v0=w;v0.erase(j,1);if(std::equal(v0.begin(),v0.end(),v0.rbegin()))longest=std::max(longest,int(w.size()));}\n\
    \    }\n    for(int k=1;k<=5;++k){int best=0;for(auto& [w,n]:occ)if(n>=k)best=std::max(best,int(w.size()));auto\
    \ p=longest_uniform_factor_with_k_starts(s,k);assert((p?p->length:0)==best);if(p)assert(occ[S(best,char(p->letter))]>=k);\n\
    \        assert(count_factors_with_a_kfold_letter(s,k)==std::uint64_t(freqhit[k]));assert(count_balanced_vowel_factors_with_product_multiple(s,k)==std::uint64_t(balanced[k]));checks+=3;}\n\
    \    auto [l,r]=longest_factor_palindromic_after_one_erasure(s);assert(r-l==longest);if(r>l){auto\
    \ w=s.substr(l,r-l);bool ok=false;for(Z j=0;j<w.size();++j){auto v=w;v.erase(j,1);ok|=std::equal(v.begin(),v.end(),v.rbegin());}assert(ok);}++checks;\n\
    });}\nstatic void other(){for(int k=0;k<=3;++k){for(int n=0;n<=6;++n){for(int\
    \ a=1;a<=3;++a){for(int b=1;b<=3;++b){std::vector<int> need;if(k>0)need.push_back(a);if(k>1)need.push_back(b);if(k>2)need.push_back(1);int\
    \ abc=3,ans=0;words(\"abc\",n,[&](const S&s){if(int(s.size())!=n)return;bool ok=true;for(Z\
    \ j=0;j<need.size();++j)ok&=std::count(s.begin(),s.end(),char('a'+j))>=need[j];ans+=ok;});assert(count_words_covering_letter_inventory(n,abc,need)==std::uint64_t(ans));++checks;}}}}\n\
    \    words(\"10\",10,[](S s){int ans=0;for(Z l=0;l<s.size();++l){int zero=0,one=0;for(auto\
    \ r=l;r<s.size();++r){if(s[r]=='1')++one;else ++zero;ans+=one>=zero*zero;}}assert(count_factors_dominating_squared_zeros(s)==std::uint64_t(ans));++checks;});\n\
    \    words(\"aeioux\",6,[](const S&s){std::array<int,4> h{};for(Z l=0;l<s.size();++l){std::set<char>\
    \ v;Z x=0;for(auto r=l;r<s.size();++r){if(s[r]=='x')++x;else v.insert(s[r]);if(v.size()==5&&x<h.size())++h[x];}}\n\
    \        for(int k=0;k<4;++k){assert(count_factors_with_all_vowels_and_k_other(s,k)==std::uint64_t(h[k]));++checks;}});\n\
    \    std::vector<S> ws;words(\"ab\",7,[&](S s){ws.push_back(s);});auto group=group_independent_parity_rotations(ws);for(Z\
    \ i=0;i<ws.size();++i){auto s=ws[i];std::set<S> reachable;for(Z a=0;a<std::max<Z>(1,(s.size()+1)/2);++a)for(Z\
    \ b=0;b<std::max<Z>(1,s.size()/2);++b){auto w=s;for(Z j=0;j<s.size();++j){auto\
    \ n=(s.size()+(j%2?0:1))/2;w[j]=s[(j%2)+2*((j/2+(j%2?b:a))%n)];}reachable.insert(w);}\n\
    \        for(Z j=0;j<ws.size();++j){assert((group[i]==group[j])==reachable.contains(ws[j]));++checks;if(s.size()!=ws[j].size())continue;auto\
    \ ranges=mismatch_patch_intervals(s,ws[j]);auto v=s;std::vector<int> changed(s.size());Z\
    \ prev=0;bool first=true;for(auto [l,r]:ranges){assert(l<r&&r<=s.size()&&(first||l>prev));first=false;prev=r;for(auto\
    \ k=l;k<r;++k){v[k]=ws[j][k];++changed[k];}}assert(v==ws[j]);for(Z k=0;k<s.size();++k)assert(changed[k]==(s[k]!=ws[j][k]));++checks;}\n\
    \    }\n}\n\nstatic void columns_oracle(){\n    auto compare=[](const std::vector<S>&\
    \ rows){\n        auto ids=longest_common_columns_sorting_each_word(rows);const\
    \ std::size_t n=rows.empty()?0:rows.front().size();\n        auto fits=[&](const\
    \ std::vector<std::size_t>& selected){\n            for(const S& row:rows){int\
    \ previous=-1;for(auto i:selected){int value=static_cast<unsigned char>(row.at(i));if(value<previous)return\
    \ false;previous=value;}}\n            return true;\n        };\n        std::size_t\
    \ best=0;\n        for(unsigned m=0;m<(1U<<n);++m){std::vector<std::size_t> cols;for(std::size_t\
    \ i=0;i<n;++i)if(m&(1U<<i))cols.push_back(i);if(fits(cols))best=std::max(best,cols.size());}\n\
    \        assert(ids.size()==best&&fits(ids)&&std::is_sorted(ids.begin(),ids.end())&&std::adjacent_find(ids.begin(),ids.end())==ids.end());++checks;\n\
    \    };\n    compare({});compare({\"\",\"\"});compare({S(\"a\\0b\",3), S{static_cast<char>(255),'a','z'}});\n\
    \    for(int n=1;n<=4;++n){\n        std::vector<S> rows;words(\"ab\",n,[&](const\
    \ S& s){if(int(s.size())==n)rows.push_back(s);});\n        for(const auto& a:rows){for(const\
    \ auto& b:rows){for(const auto& c:rows)compare({a,b,c});}}\n    }\n    bool threw=false;try{longest_common_columns_sorting_each_word(std::vector<S>{\"\
    a\",\"ab\"});}catch(const std::invalid_argument&){threw=true;}assert(threw);++checks;\n\
    }\nint main(){columns_oracle();profile();other();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/WordMultiplicityAndEditingProfiles.hpp
  - daily/string/LyndonFactorization.hpp
  isVerificationFile: false
  path: tests/sequence_text2_41.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_41.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_41.cpp
- /library/tests/sequence_text2_41.cpp.html
title: tests/sequence_text2_41.cpp
---
