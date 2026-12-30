---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_23.cpp
    title: tests/sequence_text2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_23_samples.cpp
    title: tests/sequence_text2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndWindowCovers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndWindowCovers.hpp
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
    \    return plan;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndWindowCovers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndWindowCovers.hpp.html\n\
    #include \"ZAlgorithm.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\ninline std::array<std::uint64_t,26>\
    \ run_profile_after_gap_insertions(const std::vector<std::string>& layers){\n\
    \    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();\n  \
    \  std::array<U,26> old{};std::array<bool,26> huge{};\n    for(auto& s:layers){if(s.empty())continue;std::array<U,26>\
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
    \    return plan;\n}\n}\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/WordSplicesAndWindowCovers.hpp
  requiredBy:
  - tests/sequence_text2_23.cpp
  - tests/sequence_text2_23_samples.cpp
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordSplicesAndWindowCovers.hpp
layout: document
title: "\u9023\u7D50\u30FB\u90E8\u5206\u5217\u306E\u914D\u7F6E\u30FB\u56FA\u5B9A\u9577\
  \u533A\u9593\u88AB\u8986"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-gap-multiplication-longest-runs"></a>

## 全文字間と両端への一斉文字列挿入後の最長同字連続長

語の列に対し、空語から始め、各段で現在の全ての文字の間と両端へ次の語を挿入した結果の、各文字の最長連続長を求める。

- **API:** `run_profile_after_gap_insertions(layers)`。展開不要。最終ランがuint64を超えると例外。途中だけの超過は後で切れれば許容。
- **根拠:** 挿入語が非単色なら、挿入語内のラン、または元の1文字を挟む両隣の接尾・接頭ランしかない。長さ $m$ の単色挿入語と同じ文字の元ラン長 $g$ だけは $g(m+1)+m$ に伸びる。この式を文字ごとに更新する。
- **計算量:** 段数 $B$、入力総長 $T$ に対し $O(T+26B)$ 時間、$O(26)$ 空間。

<a id="text-split-two-erased-subsequences-to-target"></a>

## 取り除いた部分列を2回分つないで目標を作れるか求める

元語から部分列を選んで除き、取り出した順に右へ連結する。高々2回の取り出しで目標語を作れるか求める。

- **API:** `split_for_two_extracted_subsequences(s,t)`。未使用位置を残してよい。片側を空にできる。
- **根拠:** 目標を前後2語に切り、元語を左から読む。前半に割り当てた長さを固定したとき、後半に割り当てた長さの最大値だけを保持できる。より先へ進んだ後半は、少なく進んだ解の残りの割当から十分な接尾辞だけ採れば追随できる。各元位置は不使用・前・後の一つ。
- **計算量:** 元長 $N$、目標長 $M>0$ で $O(NM^2)$ 時間、$O(M)$ 空間。空目標は切れ目0。

<a id="text-irreducible-anagram-interval-witness"></a>

## 真の非空接頭辞の文字多重集合が元と一致しない並べ替え

固定文字列の指定区間に対し、元と文字多重集合が同じで、真の非空接頭辞では一度も文字多重集合が元と一致しない並べ替えを求める。

- **API:** `IrreducibleAnagramIndex(s); swaps(l,r)`。単独語の構成は anagram_without_equal_proper_prefix_bags(s)。返す位置は元語の絶対添字。
- **根拠:** 両端が異なれば両端交換で足りる。両端同字Aで間に異なるB,Cがこの順にあれば、部分列A,B,C,AをC,A,A,Bにすれば全中間で袋が異なる。二種類以下かつ両端Aなら、Aの累積個数差は最初で正・最後の直前で負になる必要があり、途中で0を通る。各開始位置で2種目・3種目の初出を前計算する。
- **計算量:** 構築 $O(N)$ 時間・空間。区間照会 $O(1)$ 時間・空間。

<a id="text-minimum-two-endpoint-digit-agreements"></a>

## 上下限との同一桁数の和を最小にする区間内表記を求める

等幅の十進表記 $L\le R$ に対し、$L\le X\le R$ で、XとLの同一桁数およびXとRの同一桁数の合計を最小化する。

- **API:** `minimize_endpoint_digit_agreement(l,r)`。固定幅なので先頭0も桁に数える。
- **根拠:** 上下限の各接頭辞とまだ等しいかを状態にし、許容桁ごとに両端との一致分を足す。後ろから最小費用を求め、同点では小さい桁を採って復元する。
- **計算量:** $O(40N)$ 時間、$O(N)$ 空間。

<a id="text-longest-common-adjacent-modulo-digit-merge"></a>

## 隣接2桁を和 mod 10 で縮約して一致させる最大長

二つの十進語に対し、各語で隣接2桁を和の下1桁にまとめる操作を繰り返したとき、一致可能な最大長を求める。

- **API:** `longest_equal_decimal_merge_result(a,b)`。非空語の長さは0にできない。空語同士のみ答え0。
- **根拠:** 各結果桁は1個以上の連続桁の和を10で割った余り。末尾の総和が一致すれば、内部の切れ目では両語の累積和の余りが一致することが必要十分。内部剰余列のLCS長に1を足す。LCS行の隣接差をビット列にし、各行で各レベル間の最初の一致位置を一括更新する。
- **計算量:** $N\ge M$ として $O(N+M+N\lceil M/64\rceil)$ 時間、累積列込み $O(N+M)$ 空間。

<a id="text-minimax-inventory-distribution-into-words"></a>

## 全文字の K 個の非空文字列への分配で辞書順最大値を最小化

文字袋と個数 $K$ に対し、全ての文字を $K$ 個の非空語に配って各語を並べ替え、その中の辞書順最大語を可能な限り小さくする。

- **API:** `minimize_largest_distributed_word(s,k)`。空入力を0語へ配る場合も許す。
- **根拠:** 昇順の最初の $K$ 字を各語の先頭に配る。これらが異なるなら残りは最小で始まる語へ渡す。先頭が全て同じで残りが単色なら均等分配する。残りが多色なら昇順の残りを1語へ集める。残りの最小字を分散すると、その字以外を持つ語の先頭連長が短くなるか、より大きい字で始まる尾部ができるため改善しない。
- **計算量:** $O(N\log N)$ 時間、出力込み $O(N+K)$ 空間。

<a id="text-split-decimal-into-bounded-pieces"></a>

## 十進語を指定数値範囲の整数表記に分ける方法を数える

十進語と上下限の十進表記に対し、各片に先頭0がなく数値が閉区間内である連続分割の個数を求める。

- **API:** `decimal_bounded_piece_partitions(s,low,high,mod)`。0の1桁だけは有効。上下限は正規表記、法は正のuint32。空語の分割は1通り。
- **根拠:** 非零桁から始める片の許される長さは連続範囲になる。端の同じ桁数だけは境界表記との比較が要るが、Z配列が最初の相違桁を与える。各接尾辞の分割数の累積和から範囲内の答えを取り出す。
- **計算量:** 両境界の総桁数 $B$ として $O(N+B)$ 時間・空間。

<a id="text-least-sorted-bag-hitting-each-window"></a>

## 全固定長区間を1点以上選ぶ選択文字の昇順辞書順最小列

文字列と幅 $m$ に対し、全ての長さ $m$ 区間から少なくとも1位置が選ばれるようにし、選んだ文字を昇順にした語を辞書順で最小化する。

- **API:** `least_sorted_window_hitting_bag(s,m)`。幅は正。窓がなければ空選択。
- **根拠:** 全窓で少なくとも1字取れる最小の文字上限を決める。それ未満の文字は全採用すべきで、必須の上限文字より前へ挿入できる。残りの窓が初めて未被覆になるたび、その窓の最も右の上限文字を採ると以後を最も遠くまで覆い、必要個数が最少となる。
- **計算量:** バイト文字で $O(N\log 256+256)$ 時間、$O(N+256)$ 空間。

<a id="text-disjoint-alternating-template-fill-cost"></a>

## 固定幅の交互語を最多配置し必要な穴埋め数を最少にする

a・b・疑問符の語に対し、aで始まる長さ $m$ の交互語を互いに重ならない位置へ最多配置し、使用する疑問符の個数を最小化する。

- **API:** `maximum_alternating_word_packing(s,m)`。選んだ窓以外の穴は埋めなくてよい。
- **根拠:** 交互開始位相2種の最後の矛盾位置を保持すれば各右端で配置可能か判定できる。右端を使わない前の最良状態と、使って幅だけさかのぼった最良状態を、配置数優先・修復数次点で比べる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-balance-ternary-by-inserting-third-between-neighbors"></a>

## 異なる隣接2字の間に残る1字を挿入して3種類を等数にする

三文字語に対し、異なる隣接二文字に挟まれた隙間へ第三の文字を挿入する操作で、三種類の個数を等しくする。

- **API:** `equalize_by_insert_missing_third(s,alphabet)`。各位置はその時の語の0始まり挿入位置。最少手数は主張しない。
- **根拠:** 最少個数の文字Z、他の2字X,Yを取り、XYの隙間を選ぶ（なければ異色の隙間へ1字挿入して作る）。XY→XZXYならX,Zを、XY→XYZYならY,Zを1個ずつ増やしつつXYを維持できる。それぞれ現在の個数差 $c_Y-c_Z,c_X-c_Z$ 回繰り返せば等数。初手不要なら追加数は $2N-6c_Z$、必要なら元からZがあり $2N+3-6c_Z\le2N$。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/WordSplicesAndWindowCovers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(run_profile_after_gap_insertions({"a","b","a"})[0]==3);
    assert(split_for_two_extracted_subsequences("ababcd","abcba").has_value());
    assert(IrreducibleAnagramIndex("abca").swaps(0,4)->size()==2);
    assert(minimize_endpoint_digit_agreement("199","201").cost==2);
    assert(longest_equal_decimal_merge_result("5147","44441")==2);
    assert(minimize_largest_distributed_word("baacb",2)->maximum=="abbc");
    assert(decimal_bounded_piece_partitions("135","1","15")==2);
    assert(least_sorted_window_hitting_bag("cbabc",3).sorted_word=="a");
    assert(maximum_alternating_word_packing("bb?a?",1).writes==2);
    assert(equalize_by_insert_missing_third("LI")->writes.size()<=4);
}
~~~
