---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordSplicesAndWindowCovers.hpp
    title: "\u9023\u7D50\u30FB\u90E8\u5206\u5217\u306E\u914D\u7F6E\u30FB\u56FA\u5B9A\
      \u9577\u533A\u9593\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordSplicesAndWindowCovers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndWindowCovers.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/string/WordSplicesAndWindowCovers.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/string/WordSplicesAndWindowCovers.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#line 16 \"daily/string/WordSplicesAndWindowCovers.hpp\"\
    \nnamespace eez::daily {\ninline std::array<std::uint64_t,26> run_profile_after_gap_insertions(const\
    \ std::vector<std::string>& layers){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();\n\
    \    std::array<U,26> old{};std::array<bool,26> huge{};\n    for(auto& s:layers){if(s.empty())continue;std::array<U,26>\
    \ cur{};std::array<bool,26> big{};U run=0;char last=' ';\n        for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase layer\");run=c==last?run+1:1;last=c;cur[c-'a']=std::max(cur[c-'a'],run);}\n\
    \        std::size_t head=0;while(head<s.size()&&s[head]==s.front())++head;\n\
    \        for(int c=0;c<26;++c)if(old[c]){if(head==s.size()&&c==s.front()-'a'){\n\
    \                U a=old[c],m=s.size();big[c]=huge[c]||a>(lim-m)/(m+1);cur[c]=big[c]?lim:a*(m+1)+m;\n\
    \            }else{U x=(c==s.front()-'a'?head:0),y=(c==s.back()-'a'?run:0);\n\
    \                if(x==lim||y>lim-1-x){big[c]=true;cur[c]=lim;}else cur[c]=std::max(cur[c],x+1+y);}}\n\
    \        old=cur;huge=big;}\n    if(std::find(huge.begin(),huge.end(),true)!=huge.end())throw\
    \ std::overflow_error(\"final longest run\");\n    return old;\n}\ninline std::optional<std::size_t>\
    \ split_for_two_extracted_subsequences(std::string_view s,std::string_view t){\n\
    \    if(t.size()>s.size())return {};\n    for(std::size_t h=0;h<=t.size();++h){auto\
    \ none=t.npos;std::vector<std::size_t> dp(h+1,none);dp[0]=h;\n        for(char\
    \ c:s){auto next=dp;for(std::size_t i=0;i<=h;++i)if(dp[i]!=none){auto update=[&](std::size_t\
    \ x,std::size_t y){if(next[x]==none||next[x]<y)next[x]=y;};\n                if(i<h&&t[i]==c)update(i+1,dp[i]);\n\
    \                if(dp[i]<t.size()&&t[dp[i]]==c)update(i,dp[i]+1);}\n        \
    \    dp=std::move(next);}\n        if(dp[h]==t.size())return h;}return {};\n}\n\
    class IrreducibleAnagramIndex {\n    std::string s_;std::vector<std::size_t> change_,third_;\n\
    public:\n    explicit IrreducibleAnagramIndex(std::string_view s):s_(s),change_(s.size()+1,s.size()),third_(s.size()){\n\
    \        auto n=s.size();for(auto i=n;i-- >0;)change_[i]=(i+1<n&&s[i]!=s[i+1]?i+1:change_[i+1]);\n\
    \        std::array<std::size_t,256> cnt{};std::size_t distinct=0,r=0;\n     \
    \   for(std::size_t l=0;l<n;++l){while(r<n){auto c=static_cast<unsigned char>(s[r]);if(!cnt[c]&&distinct==2)break;\n\
    \                if(!cnt[c]++)++distinct;\n                ++r;}third_[l]=r;auto\
    \ c=static_cast<unsigned char>(s[l]);if(!--cnt[c])--distinct;}}\n    using Swaps=std::vector<std::pair<std::size_t,std::size_t>>;\n\
    \    std::optional<Swaps> swaps(std::size_t l,std::size_t r)const{\n        if(l>r||r>s_.size())throw\
    \ std::out_of_range(\"word interval\");\n        if(r-l<=1)return Swaps{};\n \
    \       if(s_[l]!=s_[r-1])return Swaps{{l,r-1}};\n        if(third_[l]>=r)return\
    \ {};\n        return Swaps{{l,third_[l]},{change_[l],r-1}};}\n};\ninline std::optional<std::string>\
    \ anagram_without_equal_proper_prefix_bags(std::string s){\n    auto plan=IrreducibleAnagramIndex(s).swaps(0,s.size());if(!plan)return\
    \ {};\n    for(auto [i,j]:*plan)std::swap(s[i],s[j]);\n    return s;\n}\nstruct\
    \ EndpointDigitAgreement {std::size_t cost;std::string word;};\ninline EndpointDigitAgreement\
    \ minimize_endpoint_digit_agreement(std::string_view l,std::string_view r){\n\
    \    if(l.size()!=r.size()||l>r||l.find_first_not_of(\"0123456789\")!=l.npos||r.find_first_not_of(\"\
    0123456789\")!=r.npos)throw std::invalid_argument(\"invalid equal-width decimal\
    \ interval\");\n    std::vector<std::array<char,4>> pick(l.size());std::array<std::size_t,4>\
    \ dp{};\n    for(auto i=l.size();i-- >0;){auto tail=dp;for(unsigned f=0;f<4;++f){dp[f]=std::numeric_limits<std::size_t>::max();int\
    \ a=f&1?l[i]-'0':0,b=f&2?r[i]-'0':9;\n            for(int d=a;d<=b;++d){char c=char('0'+d);auto\
    \ next=f&((c==l[i]?1u:0u)|(c==r[i]?2u:0u));\n                if(tail[next]==std::numeric_limits<std::size_t>::max())continue;\n\
    \                auto cost=tail[next]+(c==l[i])+(c==r[i]);if(cost<dp[f]){dp[f]=cost;pick[i][f]=c;}}}}\n\
    \    std::string w;unsigned f=3;for(std::size_t i=0;i<l.size();++i){char c=pick[i][f];w+=c;f&=(c==l[i]?1u:0u)|(c==r[i]?2u:0u);}return\
    \ {dp[3],std::move(w)};\n}\ninline std::optional<std::size_t> longest_equal_decimal_merge_result(std::string_view\
    \ a,std::string_view b){\n    auto prefixes=[](std::string_view s){std::vector<unsigned>\
    \ p;unsigned sum=0;for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument(\"\
    decimal digits\");\n            sum=(sum+unsigned(c-'0'))%10;p.push_back(sum);}return\
    \ p;};\n    auto x=prefixes(a),y=prefixes(b);if(x.empty()||y.empty())return x.size()==y.size()?std::optional<std::size_t>{0}:std::nullopt;\n\
    \    if(x.back()!=y.back())return {};\n    x.pop_back();y.pop_back();if(x.size()<y.size())x.swap(y);auto\
    \ z=y.size()/64+(y.size()%64!=0);\n    using U=std::uint64_t;std::array<std::vector<U>,10>\
    \ mask;for(auto& v:mask)v.resize(z);\n    for(std::size_t i=0;i<y.size();++i)mask[y[i]][i/64]|=U{1}<<(i%64);\n\
    \    std::vector<U> row(z);for(auto c:x){U shift=1,borrow=0;for(std::size_t w=0;w<z;++w){U\
    \ old=row[w],bits=old|mask[c][w],v=(old<<1)|shift;\n            shift=old>>63;U\
    \ delta=bits-v-borrow;borrow=(bits<v)||(bits==v&&borrow);row[w]=bits&~delta;}}\n\
    \    std::size_t ans=1;for(auto w:row)ans+=std::popcount(w);return ans;\n}\nstruct\
    \ LexMinimaxBagDistribution {std::vector<std::string> words;std::string maximum;};\n\
    inline std::optional<LexMinimaxBagDistribution> minimize_largest_distributed_word(std::string\
    \ s,std::size_t k){\n    if(!k)return s.empty()?std::optional<LexMinimaxBagDistribution>{LexMinimaxBagDistribution{}}:std::nullopt;\n\
    \    if(k>s.size())return {};\n    auto less=[](char x,char y){return static_cast<unsigned\
    \ char>(x)<static_cast<unsigned char>(y);};std::sort(s.begin(),s.end(),less);\n\
    \    std::vector<std::string> w(k);for(std::size_t i=0;i<k;++i)w[i]+=s[i];\n \
    \   if(k<s.size()){if(s.front()!=s[k-1]||s[k]!=s.back())w.front().append(s,k,s.npos);\n\
    \        else for(std::size_t i=k;i<s.size();++i)w[(i-k)%k]+=s[i];}\n    auto\
    \ maximum=*std::max_element(w.begin(),w.end());return LexMinimaxBagDistribution{std::move(w),std::move(maximum)};\n\
    }\ninline std::uint32_t decimal_bounded_piece_partitions(std::string_view s,std::string_view\
    \ low,std::string_view high,std::uint32_t mod=998244353){\n    if(!mod||low.empty()||high.empty()||(low.size()>1&&low[0]=='0')||(high.size()>1&&high[0]=='0')||low.size()>high.size()||(low.size()==high.size()&&low>high))throw\
    \ std::invalid_argument(\"invalid bounds\");\n    for(auto v:{s,low,high})if(v.find_first_not_of(\"\
    0123456789\")!=v.npos)throw std::invalid_argument(\"decimal digits\");\n    auto\
    \ z=[&](std::string_view t){auto w=std::string(t)+\"#\"+std::string(s);return\
    \ z_algorithm(w);};auto zl=z(low),zh=z(high);auto n=s.size();\n    auto cmp=[&](std::size_t\
    \ i,std::string_view t,const std::vector<std::size_t>& a){auto h=a[t.size()+1+i];return\
    \ h==t.size()?0:int(s[i+h])-int(t[h]);};\n    std::vector<std::uint32_t> suf(n+2);suf[n]=1%mod;\n\
    \    for(auto i=n;i-- >0;){std::uint32_t value=0;\n        if(s[i]=='0'){if(low==\"\
    0\")value=std::uint32_t((std::uint64_t(suf[i+1])+mod-suf[i+2])%mod);}\n      \
    \  else if(n-i>=low.size()){auto lo=low.size()+(cmp(i,low,zl)<0),hi=std::min(n-i,high.size());\n\
    \            if(hi==high.size()&&cmp(i,high,zh)>0)--hi;\n            if(lo<=hi)value=std::uint32_t((std::uint64_t(suf[i+lo])+mod-suf[i+hi+1])%mod);}\n\
    \        suf[i]=std::uint32_t((std::uint64_t(suf[i+1])+value)%mod);}\n    return\
    \ std::uint32_t((std::uint64_t(suf[0])+mod-suf[1])%mod);\n}\nstruct LexWindowHittingBag\
    \ {std::string sorted_word;std::vector<std::size_t> selected;};\ninline LexWindowHittingBag\
    \ least_sorted_window_hitting_bag(std::string_view s,std::size_t m){\n    if(!m)throw\
    \ std::invalid_argument(\"positive window width\");\n    if(m>s.size())return\
    \ {};\n    auto passes=[&](int c){std::size_t gap=0;for(unsigned char v:s){if(v<=c)gap=0;else\
    \ if(++gap==m)return false;}return true;};\n    int lo=0,hi=255;while(lo<hi){int\
    \ c=(lo+hi)/2;if(passes(c))hi=c;else lo=c+1;}\n    std::vector<bool> take(s.size());std::size_t\
    \ last=0,eq=0;\n    for(std::size_t i=0;i<s.size();++i){int x=static_cast<unsigned\
    \ char>(s[i]);if(x<lo){last=i+1;take[i]=true;}if(x==lo)eq=i+1;\n        if(i+1-last==m){take[eq-1]=true;last=eq;}}\n\
    \    std::array<std::size_t,256> counts{};LexWindowHittingBag out;for(std::size_t\
    \ i=0;i<s.size();++i)if(take[i]){++counts[static_cast<unsigned char>(s[i])];out.selected.push_back(i);}\n\
    \    for(std::size_t c=0;c<256;++c)out.sorted_word.append(counts[c],static_cast<char>(c));\n\
    \    return out;\n}\nstruct AlternatingOccurrenceFill {std::size_t writes;std::vector<std::size_t>\
    \ starts;};\ninline AlternatingOccurrenceFill maximum_alternating_word_packing(std::string_view\
    \ s,std::size_t m){\n    if(!m)throw std::invalid_argument(\"positive literal\
    \ width\");\n    auto n=s.size();std::vector<std::size_t> holes(n+1);\n    std::array<std::size_t,2>\
    \ last_bad{};using P=std::pair<std::size_t,std::size_t>;std::vector<P> dp(n+1);std::vector<bool>\
    \ chosen(n+1);\n    for(std::size_t r=1;r<=n;++r){char c=s[r-1];if(c!='a'&&c!='b'&&c!='?')throw\
    \ std::invalid_argument(\"expected ab?\");\n        holes[r]=holes[r-1]+(c=='?');for(unsigned\
    \ parity=0;parity<2;++parity)if(c!='?'&&c!=char('a'+(((r-1)%2)^parity)))last_bad[parity]=r;\n\
    \        dp[r]=dp[r-1];if(r>=m){auto l=r-m;if(last_bad[l%2]<=l){auto [cnt,cost]=dp[l];auto\
    \ w=cost+(holes[r]-holes[l]);\n                if(cnt+1>dp[r].first||(cnt+1==dp[r].first&&w<dp[r].second)){dp[r]={cnt+1,w};chosen[r]=true;}}}}\n\
    \    AlternatingOccurrenceFill out{dp[n].second,{}};for(auto r=n;r;){if(chosen[r]){r-=m;out.starts.push_back(r);}else\
    \ --r;}\n    std::reverse(out.starts.begin(),out.starts.end());return out;\n}\n\
    struct TernaryBalancingInsertions {std::vector<std::pair<std::size_t,char>> writes;};\n\
    inline std::optional<TernaryBalancingInsertions> equalize_by_insert_missing_third(std::string_view\
    \ s,std::string_view alphabet=\"LIT\"){\n    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw\
    \ std::invalid_argument(\"three distinct letters\");\n    std::array<std::size_t,3>\
    \ cnt{};for(char c:s){auto i=alphabet.find(c);if(i==alphabet.npos)throw std::invalid_argument(\"\
    letter outside alphabet\");++cnt[i];}\n    TernaryBalancingInsertions plan;if(cnt[0]==cnt[1]&&cnt[1]==cnt[2])return\
    \ plan;\n    auto z=std::size_t(std::min_element(cnt.begin(),cnt.end())-cnt.begin());std::size_t\
    \ i=0,x=0,y=0;\n    auto choose=[&](bool exclude){for(i=0;i+1<s.size();++i){x=alphabet.find(s[i]);y=alphabet.find(s[i+1]);\n\
    \        if(x!=y&&(!exclude||(x!=z&&y!=z)))return true;}return false;};\n    if(!choose(true)){if(!choose(false))return\
    \ {};auto other=3-x-y;plan.writes.emplace_back(i+1,alphabet[other]);++cnt[other];\n\
    \        if(x==z){++i;x=other;}else y=other;}\n    auto addx=cnt[y]-cnt[z],addy=cnt[x]-cnt[z];\n\
    \    for(std::size_t j=0;j<addx;++j){plan.writes.emplace_back(i+1,alphabet[z]);plan.writes.emplace_back(i+2,alphabet[x]);i+=2;}\n\
    \    for(std::size_t j=0;j<addy;++j){plan.writes.emplace_back(i+1,alphabet[z]);plan.writes.emplace_back(i+1,alphabet[y]);}\n\
    \    return plan;\n}\n}\n#line 2 \"tests/sequence_text2_23_samples.cpp\"\n#include\
    \ <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t,lo,hi;std::size_t n,k,q;\n    if(op==\"CF1131E\"\
    ){std::cin>>n;std::vector<std::string> w(n);for(auto& x:w)std::cin>>x;auto a=run_profile_after_gap_insertions(w);std::cout<<*std::max_element(a.begin(),a.end());}\n\
    \    else if(op==\"CF1303E\"){std::cin>>q;while(q--){std::cin>>s>>t;std::cout<<(split_for_two_extracted_subsequences(s,t)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(op==\"CF1290B\"){std::cin>>s>>q;IrreducibleAnagramIndex\
    \ idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<(idx.swaps(l-1,r)?\"\
    Yes\":\"No\")<<'\\n';}}\n    else if(op==\"CF2121E\"){std::cin>>q;while(q--){std::cin>>lo>>hi;std::cout<<minimize_endpoint_digit_agreement(lo,hi).cost<<'\\\
    n';}}\n    else if(op==\"CF2242D\"){std::cin>>q;while(q--){std::cin>>s>>t;auto\
    \ a=longest_equal_decimal_merge_result(s,t);std::cout<<(a?std::to_string(*a):\"\
    -1\")<<'\\n';}}\n    else if(op==\"CF1348C\"){std::cin>>q;while(q--){std::cin>>n>>k>>s;std::cout<<minimize_largest_distributed_word(s,k)->maximum<<'\\\
    n';}}\n    else if(op==\"CF1051E\"){std::cin>>s>>lo>>hi;std::cout<<decimal_bounded_piece_partitions(s,lo,hi);}\n\
    \    else if(op==\"CF724D\"){std::cin>>k>>s;std::cout<<least_sorted_window_hitting_bag(s,k).sorted_word;}\n\
    \    else if(op==\"CF900E\"){std::cin>>n>>s>>k;std::cout<<maximum_alternating_word_packing(s,k).writes;}\n\
    \    else return 3;}\n"
  code: "#include \"../daily/string/WordSplicesAndWindowCovers.hpp\"\n#include <iostream>\n\
    using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 2;std::string\
    \ op=argv[1],s,t,lo,hi;std::size_t n,k,q;\n    if(op==\"CF1131E\"){std::cin>>n;std::vector<std::string>\
    \ w(n);for(auto& x:w)std::cin>>x;auto a=run_profile_after_gap_insertions(w);std::cout<<*std::max_element(a.begin(),a.end());}\n\
    \    else if(op==\"CF1303E\"){std::cin>>q;while(q--){std::cin>>s>>t;std::cout<<(split_for_two_extracted_subsequences(s,t)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(op==\"CF1290B\"){std::cin>>s>>q;IrreducibleAnagramIndex\
    \ idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<(idx.swaps(l-1,r)?\"\
    Yes\":\"No\")<<'\\n';}}\n    else if(op==\"CF2121E\"){std::cin>>q;while(q--){std::cin>>lo>>hi;std::cout<<minimize_endpoint_digit_agreement(lo,hi).cost<<'\\\
    n';}}\n    else if(op==\"CF2242D\"){std::cin>>q;while(q--){std::cin>>s>>t;auto\
    \ a=longest_equal_decimal_merge_result(s,t);std::cout<<(a?std::to_string(*a):\"\
    -1\")<<'\\n';}}\n    else if(op==\"CF1348C\"){std::cin>>q;while(q--){std::cin>>n>>k>>s;std::cout<<minimize_largest_distributed_word(s,k)->maximum<<'\\\
    n';}}\n    else if(op==\"CF1051E\"){std::cin>>s>>lo>>hi;std::cout<<decimal_bounded_piece_partitions(s,lo,hi);}\n\
    \    else if(op==\"CF724D\"){std::cin>>k>>s;std::cout<<least_sorted_window_hitting_bag(s,k).sorted_word;}\n\
    \    else if(op==\"CF900E\"){std::cin>>n>>s>>k;std::cout<<maximum_alternating_word_packing(s,k).writes;}\n\
    \    else return 3;}\n"
  dependsOn:
  - daily/string/WordSplicesAndWindowCovers.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/sequence_text2_23_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_23_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_23_samples.cpp
- /library/tests/sequence_text2_23_samples.cpp.html
title: tests/sequence_text2_23_samples.cpp
---
