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
    );\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_11.cpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t cnt;\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool\
    \ pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void\
    \ orders(){\n    W choices{\"\",\"(\",\")\",\"()\",\"((\", \"))\",\"())\",\"())(\"\
    ,\"((\"};std::mt19937 g(3728);\n    for(int trial=0;trial<4500;++trial){W w(g()%8);for(auto&v:w)v=choices[g()%choices.size()];std::vector<std::size_t>\
    \ ids(w.size());std::iota(ids.begin(),ids.end(),0);\n        auto ok=[&](const\
    \ auto& v){int d=0;std::set<std::size_t> used;for(auto i:v){assert(i<w.size()&&used.insert(i).second);for(char\
    \ c:w[i]){d+=(c=='(')?1:-1;if(d<0)return false;}}return d==0&&v.size()==w.size();};\n\
    \        bool possible=false;do{possible|=ok(ids);}while(!possible&&std::next_permutation(ids.begin(),ids.end()));auto\
    \ out=order_into_balanced_parentheses(w);assert(bool(out)==possible);if(out)assert(ok(*out));++cnt;}\n\
    \    for(S a:{\"a\",\"ab\",\"abc\",\"abcd\",\"qxya\"}){W all;\n        auto generate=[&](auto&&\
    \ f,const S&s)->void{all.push_back(s);for(char c:a)if(s.find(c)==s.npos)f(f,s+c);};generate(generate,\"\
    \");\n        for(std::size_t i=0;i<all.size();++i){auto got=next_nonrepeating_word(all[i],a);\n\
    \            if(i+1<all.size())assert(got==all[i+1]);else assert(!got);++cnt;}}\n\
    \    words(\"ab\",10,[](const S&s){if(s.size()%2)return;\n        U count=0;for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];std::reverse(b.begin(),b.end());count+=a==b;}\n\
    \        assert(count_reverse_two_color_readings(s)==count);++cnt;});\n    words(\"\
    123\",6,[&](const S&s){std::vector<std::size_t> lengths;for(char c:s)lengths.push_back(c-'0');\n\
    \        unsigned k=lengths.empty()?0:1;for(;k<=lengths.size()&&k>0;++k){S alphabet=\"\
    abcdef\";W all;words(alphabet.substr(0,k),3,[&](const S&w){all.push_back(w);});\n\
    \            S prev;bool ok=true;for(auto n:lengths){auto it=std::find_if(all.begin(),all.end(),[&](const\
    \ S&w){return w.size()==n&&w>prev;});if(it==all.end()){ok=false;break;}prev=*it;}if(ok)break;}\n\
    \        assert(min_alphabet_for_increasing_lengths(lengths)==k);++cnt;});\n \
    \   assert(min_alphabet_for_increasing_lengths({~std::size_t(0),~std::size_t(0),~std::size_t(0)})==2);\n\
    }\nstatic void edits(){\n    std::map<S,int> best_delete,best_invasion;\n    auto\
    \ del=[&](auto&& rec,const S&s)->int{if(s.empty())return 0;if(best_delete.contains(s))return\
    \ best_delete[s];int ans=999;\n        for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<s.size();++j)if(s[i]!=s[j])ans=std::min(ans,1+rec(rec,s.substr(0,i)+s.substr(j+1)));\n\
    \        return best_delete[s]=ans;};\n    auto invade=[&](auto&& rec,const S&s)->int{if(best_invasion.contains(s))return\
    \ best_invasion[s];int ans=0;\n        for(std::size_t i=2;i<s.size();++i)if(s[i-2]==s[i-1]&&s[i-1]!=s[i]){auto\
    \ t=s;t[i]=t[i-1];ans=std::max(ans,1+rec(rec,t));}\n        return best_invasion[s]=ans;};\n\
    \    words(\"abc\",8,[&](const S&s){std::size_t best=0;\n        if(!s.empty())for(unsigned\
    \ m=0;m<(1u<<(s.size()-1));++m){std::size_t p=0,k=0;bool ok=true;S prev;\n   \
    \         for(std::size_t j=1;j<=s.size();++j){if(j==s.size()||(m>>(j-1)&1)){\n\
    \            auto t=s.substr(p,j-p);ok&=t!=prev;prev=t;p=j;++k;}}\n          \
    \  if(ok)best=std::max(best,k);}\n        auto got=maximum_adjacent_distinct_factor_ends(s);assert(got.size()==best);std::size_t\
    \ p=0;S prev;for(auto e:got){assert(p<e&&e<=s.size());auto t=s.substr(p,e-p);assert(t!=prev);prev=t;p=e;}assert(p==s.size());++cnt;\n\
    \        auto cost=del(del,s);auto plan=erase_unequal_endpoint_intervals(s);assert(bool(plan)==(cost<999));if(plan){auto\
    \ t=s;assert(plan->size()==std::size_t(cost));for(auto[l,r]:*plan){assert(l<r&&r<=t.size()&&t[l]!=t[r-1]);t.erase(l,r-l);}assert(t.empty());}++cnt;\n\
    \        assert(maximum_following_pair_overwrites(s)==U(invade(invade,s)));++cnt;\n\
    \    });\n    words(\"AB\",8,[](const S&s){std::set<S> seen{s};W q{s};bool ok=false;for(std::size_t\
    \ i=0;!ok&&i<q.size();++i){auto t=q[i];if(pal(t)){ok=true;break;}\n          \
    \  for(std::size_t j=1;j<t.size();++j){auto v=t;v[j-1]='A';v[j]='B';if(seen.insert(v).second)q.push_back(v);}}\n\
    \        auto got=overwrite_ab_to_palindrome(s);assert(bool(got)==ok);if(got){auto\
    \ t=s;for(auto j:*got){assert(j+1<t.size());t[j]='A';t[j+1]='B';}assert(pal(t));}++cnt;});\n\
    }\nstatic void cyclic(){\n    words(\"ab\",6,[](const S&s){for(unsigned k=0;k<=12;++k){bool\
    \ good=false;\n        for(unsigned m=0;m<(1u<<k)&&!good;++m){S w(k,'a');for(unsigned\
    \ i=0;i<k;++i)if(m>>i&1)w[i]='b';good=pal(w+s)&&pal(s+w);}\n        assert(palindrome_in_both_concatenation_orders(s,k)==good);++cnt;}\n\
    \        for(std::size_t k=0;k<=s.size();++k){std::size_t best=s.empty()?1:s.size();\n\
    \            words(\"ab\",int(s.size()),[&](const S&w){if(w.size()!=s.size())return;\n\
    \                std::size_t d=0;for(std::size_t i=0;i<s.size();++i)d+=w[i]!=s[i];if(d>k)return;\n\
    \                std::set<S> rotations{w};for(std::size_t i=1;i<w.size();++i)rotations.insert(w.substr(i)+w.substr(0,i));best=std::min(best,rotations.size());});\n\
    \            auto got=minimize_rotations_after_substitution(s,k);assert(got.rotations==best&&got.word.size()==s.size());std::size_t\
    \ d=0;\n            for(std::size_t i=0;i<s.size();++i)d+=got.word[i]!=s[i];\n\
    \            std::set<S> rot{got.word};for(std::size_t i=1;i<s.size();++i)rot.insert(got.word.substr(i)+got.word.substr(0,i));assert(d==got.edits&&d<=k&&rot.size()==best);++cnt;}\n\
    \    });\n}\nint main(){orders();edits();cyclic();std::cout<<cnt<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/AtCoderWordTransformations.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t cnt;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static void orders(){\n    W choices{\"\",\"(\",\")\",\"()\",\"((\", \"))\",\"\
    ())\",\"())(\",\"((\"};std::mt19937 g(3728);\n    for(int trial=0;trial<4500;++trial){W\
    \ w(g()%8);for(auto&v:w)v=choices[g()%choices.size()];std::vector<std::size_t>\
    \ ids(w.size());std::iota(ids.begin(),ids.end(),0);\n        auto ok=[&](const\
    \ auto& v){int d=0;std::set<std::size_t> used;for(auto i:v){assert(i<w.size()&&used.insert(i).second);for(char\
    \ c:w[i]){d+=(c=='(')?1:-1;if(d<0)return false;}}return d==0&&v.size()==w.size();};\n\
    \        bool possible=false;do{possible|=ok(ids);}while(!possible&&std::next_permutation(ids.begin(),ids.end()));auto\
    \ out=order_into_balanced_parentheses(w);assert(bool(out)==possible);if(out)assert(ok(*out));++cnt;}\n\
    \    for(S a:{\"a\",\"ab\",\"abc\",\"abcd\",\"qxya\"}){W all;\n        auto generate=[&](auto&&\
    \ f,const S&s)->void{all.push_back(s);for(char c:a)if(s.find(c)==s.npos)f(f,s+c);};generate(generate,\"\
    \");\n        for(std::size_t i=0;i<all.size();++i){auto got=next_nonrepeating_word(all[i],a);\n\
    \            if(i+1<all.size())assert(got==all[i+1]);else assert(!got);++cnt;}}\n\
    \    words(\"ab\",10,[](const S&s){if(s.size()%2)return;\n        U count=0;for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];std::reverse(b.begin(),b.end());count+=a==b;}\n\
    \        assert(count_reverse_two_color_readings(s)==count);++cnt;});\n    words(\"\
    123\",6,[&](const S&s){std::vector<std::size_t> lengths;for(char c:s)lengths.push_back(c-'0');\n\
    \        unsigned k=lengths.empty()?0:1;for(;k<=lengths.size()&&k>0;++k){S alphabet=\"\
    abcdef\";W all;words(alphabet.substr(0,k),3,[&](const S&w){all.push_back(w);});\n\
    \            S prev;bool ok=true;for(auto n:lengths){auto it=std::find_if(all.begin(),all.end(),[&](const\
    \ S&w){return w.size()==n&&w>prev;});if(it==all.end()){ok=false;break;}prev=*it;}if(ok)break;}\n\
    \        assert(min_alphabet_for_increasing_lengths(lengths)==k);++cnt;});\n \
    \   assert(min_alphabet_for_increasing_lengths({~std::size_t(0),~std::size_t(0),~std::size_t(0)})==2);\n\
    }\nstatic void edits(){\n    std::map<S,int> best_delete,best_invasion;\n    auto\
    \ del=[&](auto&& rec,const S&s)->int{if(s.empty())return 0;if(best_delete.contains(s))return\
    \ best_delete[s];int ans=999;\n        for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<s.size();++j)if(s[i]!=s[j])ans=std::min(ans,1+rec(rec,s.substr(0,i)+s.substr(j+1)));\n\
    \        return best_delete[s]=ans;};\n    auto invade=[&](auto&& rec,const S&s)->int{if(best_invasion.contains(s))return\
    \ best_invasion[s];int ans=0;\n        for(std::size_t i=2;i<s.size();++i)if(s[i-2]==s[i-1]&&s[i-1]!=s[i]){auto\
    \ t=s;t[i]=t[i-1];ans=std::max(ans,1+rec(rec,t));}\n        return best_invasion[s]=ans;};\n\
    \    words(\"abc\",8,[&](const S&s){std::size_t best=0;\n        if(!s.empty())for(unsigned\
    \ m=0;m<(1u<<(s.size()-1));++m){std::size_t p=0,k=0;bool ok=true;S prev;\n   \
    \         for(std::size_t j=1;j<=s.size();++j){if(j==s.size()||(m>>(j-1)&1)){\n\
    \            auto t=s.substr(p,j-p);ok&=t!=prev;prev=t;p=j;++k;}}\n          \
    \  if(ok)best=std::max(best,k);}\n        auto got=maximum_adjacent_distinct_factor_ends(s);assert(got.size()==best);std::size_t\
    \ p=0;S prev;for(auto e:got){assert(p<e&&e<=s.size());auto t=s.substr(p,e-p);assert(t!=prev);prev=t;p=e;}assert(p==s.size());++cnt;\n\
    \        auto cost=del(del,s);auto plan=erase_unequal_endpoint_intervals(s);assert(bool(plan)==(cost<999));if(plan){auto\
    \ t=s;assert(plan->size()==std::size_t(cost));for(auto[l,r]:*plan){assert(l<r&&r<=t.size()&&t[l]!=t[r-1]);t.erase(l,r-l);}assert(t.empty());}++cnt;\n\
    \        assert(maximum_following_pair_overwrites(s)==U(invade(invade,s)));++cnt;\n\
    \    });\n    words(\"AB\",8,[](const S&s){std::set<S> seen{s};W q{s};bool ok=false;for(std::size_t\
    \ i=0;!ok&&i<q.size();++i){auto t=q[i];if(pal(t)){ok=true;break;}\n          \
    \  for(std::size_t j=1;j<t.size();++j){auto v=t;v[j-1]='A';v[j]='B';if(seen.insert(v).second)q.push_back(v);}}\n\
    \        auto got=overwrite_ab_to_palindrome(s);assert(bool(got)==ok);if(got){auto\
    \ t=s;for(auto j:*got){assert(j+1<t.size());t[j]='A';t[j+1]='B';}assert(pal(t));}++cnt;});\n\
    }\nstatic void cyclic(){\n    words(\"ab\",6,[](const S&s){for(unsigned k=0;k<=12;++k){bool\
    \ good=false;\n        for(unsigned m=0;m<(1u<<k)&&!good;++m){S w(k,'a');for(unsigned\
    \ i=0;i<k;++i)if(m>>i&1)w[i]='b';good=pal(w+s)&&pal(s+w);}\n        assert(palindrome_in_both_concatenation_orders(s,k)==good);++cnt;}\n\
    \        for(std::size_t k=0;k<=s.size();++k){std::size_t best=s.empty()?1:s.size();\n\
    \            words(\"ab\",int(s.size()),[&](const S&w){if(w.size()!=s.size())return;\n\
    \                std::size_t d=0;for(std::size_t i=0;i<s.size();++i)d+=w[i]!=s[i];if(d>k)return;\n\
    \                std::set<S> rotations{w};for(std::size_t i=1;i<w.size();++i)rotations.insert(w.substr(i)+w.substr(0,i));best=std::min(best,rotations.size());});\n\
    \            auto got=minimize_rotations_after_substitution(s,k);assert(got.rotations==best&&got.word.size()==s.size());std::size_t\
    \ d=0;\n            for(std::size_t i=0;i<s.size();++i)d+=got.word[i]!=s[i];\n\
    \            std::set<S> rot{got.word};for(std::size_t i=1;i<s.size();++i)rot.insert(got.word.substr(i)+got.word.substr(0,i));assert(d==got.edits&&d<=k&&rot.size()==best);++cnt;}\n\
    \    });\n}\nint main(){orders();edits();cyclic();std::cout<<cnt<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/AtCoderWordTransformations.hpp
  isVerificationFile: false
  path: tests/sequence_text2_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_11.cpp
- /library/tests/sequence_text2_11.cpp.html
title: tests/sequence_text2_11.cpp
---
