---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_29.cpp
    title: tests/sequence_text2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_29_samples.cpp
    title: tests/sequence_text2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BinaryRepairsAndIndexedRewrites.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryRepairsAndIndexedRewrites.hpp
  bundledCode: "#line 2 \"daily/string/BinaryRepairsAndIndexedRewrites.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryRepairsAndIndexedRewrites.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <set>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\nnamespace binary_rewrite_detail {\n\
    class Counts{std::vector<std::size_t> a_;\npublic:explicit Counts(std::size_t\
    \ n):a_(n+1){}\n    void adjust(std::size_t p,bool up){for(++p;p<a_.size();p+=p&-p){if(up)++a_[p];else\
    \ --a_[p];}}\n    std::size_t prefix(std::size_t r)const{std::size_t v=0;for(;r;r-=r&-r)v+=a_[r];return\
    \ v;}\n};\ninline void binary(std::string_view s){if(s.find_first_not_of(\"01\"\
    )!=s.npos)throw std::invalid_argument(\"binary word\");}\n}\nclass AlternatingRunDeletionIndex{\n\
    \    std::string s_;binary_rewrite_detail::Counts eq_;\npublic:\n    explicit\
    \ AlternatingRunDeletionIndex(std::string_view s):s_(s),eq_(s.size()){for(std::size_t\
    \ i=1;i<s.size();++i)if(s[i-1]==s[i])eq_.adjust(i,true);}\n    void assign(std::size_t\
    \ i,char c){if(i>=s_.size())throw std::out_of_range(\"letter\");\n        auto\
    \ set=[&](std::size_t j,char adjacent){bool old=adjacent==s_[i],fresh=adjacent==c;if(old!=fresh)eq_.adjust(j,fresh);};\n\
    \        if(i)set(i,s_[i-1]);\n        if(i+1<s_.size())set(i+1,s_[i+1]);\n  \
    \      s_[i]=c;}\n    std::size_t min_erases(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw\
    \ std::out_of_range(\"range\");return l==r?0:eq_.prefix(r)-eq_.prefix(l+1);}\n\
    };\nstruct AdjacentPairResetPlan{struct Step{std::size_t index;bool erase_pair;};std::vector<Step>\
    \ steps;};\ninline std::optional<AdjacentPairResetPlan> binary_raise_or_reset_adjacent_ones(std::string\
    \ s,std::string_view t){\n    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return\
    \ {};\n    auto n=s.size();std::vector<bool> take(n);for(std::size_t i=0;i<n;){if(s[i]!='1'||t[i]!='0'){++i;continue;}if(n==1)return\
    \ {};\n        if(i+1<n&&s[i+1]=='1'&&t[i+1]=='0'){take[i]=true;i+=2;}else{take[i+1<n?i:i-1]=true;++i;}}\n\
    \    AdjacentPairResetPlan a;auto raise=[&](std::size_t i){if(s[i]=='0'){a.steps.push_back({i,false});s[i]='1';}};\n\
    \    for(std::size_t i=0;i<n;++i)if(take[i]){raise(i);raise(i+1);a.steps.push_back({i,true});s[i]=s[i+1]='0';}\n\
    \    for(std::size_t i=0;i<n;++i)if(t[i]=='1')raise(i);\n    return a;\n}\ninline\
    \ std::pair<std::size_t,std::string> repair_no_011_or_110_subsequence(std::string_view\
    \ s){\n    binary_rewrite_detail::binary(s);auto n=s.size();auto ones=std::size_t(std::count(s.begin(),s.end(),'1'));auto\
    \ best=ones?ones-1:0;std::string w(n,'0');if(ones)w[s.find('1')]='1';\n    if(n-ones<best){best=n-ones;w.assign(n,'1');}if(n>=2){auto\
    \ d=(s[0]=='0')+(s[n-1]=='0')+(ones-(s[0]=='1')-(s[n-1]=='1'));if(d<best){best=d;w.assign(n,'0');w.front()=w.back()='1';}}return\
    \ {best,w};\n}\ninline std::optional<std::uint64_t> minimum_binary_row_column_repair_cost(std::string_view\
    \ s,std::string_view t,\n        std::uint32_t flip,std::uint32_t swap,std::uint32_t\
    \ cross){\n    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return\
    \ {};\n    using U=std::uint64_t;U a=0,b=0;for(std::size_t i=0;i<s.size();++i)if(s[i]!=t[i]){if(s[i]=='1')++a;else\
    \ ++b;}\n    U opposite=std::min(a,b),same=std::max(a,b)-opposite,c1=std::min(U(flip)*2,U(swap)),c2=std::min(U(flip)*2,U(swap)+cross),result=0;\n\
    \    auto add=[&](U k,U v){if(k&&v>(std::numeric_limits<U>::max()-result)/k)throw\
    \ std::overflow_error(\"repair cost\");result+=k*v;};\n    add(opposite,c1);add(same/2,c2);add(same%2,flip);return\
    \ result;\n}\ninline std::uint32_t count_two_source_partial_embeddings(std::string_view\
    \ a,std::string_view b,std::string_view t,std::uint32_t mod=1000000007){\n   \
    \ if(!mod)throw std::invalid_argument(\"positive modulus\");\n    auto n=a.size(),m=b.size();using\
    \ U=std::uint64_t;using Row=std::vector<std::uint32_t>;std::vector<Row> d(n+1,Row(m+1));d[0][0]=1%mod;\n\
    \    for(char c:t){std::vector<Row> fresh(n+1,Row(m+1));Row col(m+1);for(std::size_t\
    \ i=0;i<=n;++i){std::uint32_t row=0;\n            for(std::size_t j=0;j<=m;++j){fresh[i][j]=std::uint32_t(((i&&a[i-1]==c?U(col[j]):0)+(j&&b[j-1]==c?U(row):0))%mod);\n\
    \                col[j]=std::uint32_t((U(col[j])+d[i][j])%mod);row=std::uint32_t((U(row)+d[i][j])%mod);}}d.swap(fresh);}\n\
    \    U res=0;for(std::size_t i=1;i<=n;++i)for(std::size_t j=1;j<=m;++j)res=(res+d[i][j])%mod;return\
    \ std::uint32_t(res);\n}\ninline std::string least_subsequence_preserving_all_present_letters(std::string_view\
    \ s){\n    std::array<std::vector<std::size_t>,26> positions;std::array<std::size_t,26>\
    \ ptr{};std::set<std::size_t> must;\n    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw\
    \ std::invalid_argument(\"lowercase\");positions[s[i]-'a'].push_back(i);}\n  \
    \  for(auto& v:positions)if(!v.empty())must.insert(v.back());\n    std::string\
    \ ans;std::size_t left=0;while(!must.empty()){auto bound=*must.begin();for(int\
    \ c=0;c<26;++c){auto& v=positions[c];auto& j=ptr[c];while(j<v.size()&&v[j]<left)++j;\n\
    \            if(j<v.size()&&v[j]<=bound){left=v[j]+1;must.erase(v.back());ans+=char('a'+c);break;}}}return\
    \ ans;\n}\ninline std::pair<std::size_t,std::size_t> longest_one_erasure_palindromic_factor(std::string_view\
    \ s){\n    using B=std::vector<unsigned char>;auto n=s.size();B pal0(n+1,1),pal1(n+1,1),ok0(n+1),ok1(n+1,1);std::pair<std::size_t,std::size_t>\
    \ best{0,std::min(n,std::size_t(1))};\n    for(std::size_t len=2;len<=n;++len){B\
    \ pal(n+1),ok(n+1);for(std::size_t i=0;i<=n-len;++i){bool same=s[i]==s[i+len-1];\n\
    \            pal[i]=same&&pal0[i+1];ok[i]=pal1[i]||pal1[i+1]||(same&&ok0[i+1]);if(ok[i]&&len>best.second-best.first)best={i,i+len};}\n\
    \        pal0.swap(pal1);pal1.swap(pal);ok0.swap(ok1);ok1.swap(ok);}return best;\n\
    }\ninline std::uint32_t count_words_glued_at_unlike_odd_runs(std::uint64_t n,std::uint32_t\
    \ mod=1000000007){\n    using U=std::uint64_t;using M=std::array<std::array<std::uint32_t,2>,2>;if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    auto mul=[&](M a,M b){M c{};for(int\
    \ i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)c[i][j]=std::uint32_t((c[i][j]+U(a[i][k])*b[k][j])%mod);return\
    \ c;};\n    M p{},z{};p[0][0]=p[0][1]=p[1][0]=z[0][0]=z[1][1]=1%mod;while(n){if(n%2)z=mul(z,p);n/=2;if(n)p=mul(p,p);}return\
    \ std::uint32_t(2*U(z[0][1])%mod);\n}\nstruct CloseLetterMergeResult{std::string\
    \ word;std::vector<std::pair<std::size_t,std::size_t>> merged;};\ninline CloseLetterMergeResult\
    \ merge_leftmost_close_equal_letters(std::string_view s,std::size_t k){\n    std::array<std::set<std::size_t>,26>\
    \ pos;binary_rewrite_detail::Counts live(s.size());std::set<std::size_t> candidates;\n\
    \    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw std::invalid_argument(\"\
    lowercase letters\");pos[s[i]-'a'].insert(i);live.adjust(i,true);}\n    auto refresh=[&](auto&\
    \ group,auto p){auto id=*p;auto next=std::next(p);if(next!=group.end()&&live.prefix(*next)-live.prefix(id)<=k)candidates.insert(id);else\
    \ candidates.erase(id);};\n    for(auto& g:pos)for(auto it=g.begin();it!=g.end();++it)refresh(g,it);\n\
    \    CloseLetterMergeResult res;std::vector<bool> gone(s.size());while(!candidates.empty()){auto\
    \ x=*candidates.begin();auto& g=pos[s[x]-'a'];auto jt=std::next(g.find(x));auto\
    \ y=*jt;res.merged.emplace_back(x,y);\n        gone[y]=true;candidates.erase(y);g.erase(jt);live.adjust(y,false);for(auto&\
    \ other:pos){auto after=other.lower_bound(y);if(after!=other.begin())refresh(other,std::prev(after));}}\n\
    \    for(std::size_t i=0;i<s.size();++i)if(!gone[i])res.word+=s[i];\n    return\
    \ res;\n}\nstruct DisjointWildcardRewrite{std::string pattern,replacement;std::uint32_t\
    \ base_cost;};\nstruct DisjointRewriteCover{std::uint64_t cost;std::vector<std::pair<std::size_t,std::size_t>>\
    \ uses;};\ninline std::optional<DisjointRewriteCover> cheapest_disjoint_wildcard_word_rewrites(std::string_view\
    \ s,std::string_view t,const std::vector<DisjointWildcardRewrite>& rules){\n \
    \   if(s.size()!=t.size())return {};\n    using U=std::uint64_t;auto n=s.size();std::vector<U>\
    \ price;for(auto& rule:rules){if(rule.pattern.empty()||rule.pattern.size()!=rule.replacement.size())throw\
    \ std::invalid_argument(\"nonempty length-preserving rule\");\n        auto wild=U(std::count(rule.pattern.begin(),rule.pattern.end(),'*'));if(wild>std::numeric_limits<U>::max()-rule.base_cost)throw\
    \ std::overflow_error(\"rule price\");price.push_back(wild+rule.base_cost);}\n\
    \    std::vector<std::optional<U>> dp(n+1);dp[0]=0;std::vector<std::size_t> from(n+1),which(n+1,rules.size());\n\
    \    auto offer=[&](std::size_t l,std::size_t r,std::size_t id,U val){if(!dp[r]||val<*dp[r]){dp[r]=val;from[r]=l;which[r]=id;}};\n\
    \    for(std::size_t i=0;i<n;++i){if(!dp[i])continue;if(s[i]==t[i])offer(i,i+1,rules.size(),*dp[i]);\n\
    \        for(std::size_t j=0;j<rules.size();++j){auto& rule=rules[j];auto m=rule.pattern.size();if(m>n-i||t.substr(i,m)!=rule.replacement)continue;\n\
    \            bool yes=true;for(std::size_t h=0;h<m;++h)if(rule.pattern[h]!='*'&&rule.pattern[h]!=s[i+h]){yes=false;break;}if(!yes)continue;\n\
    \            if(price[j]>std::numeric_limits<U>::max()-*dp[i])throw std::overflow_error(\"\
    cover cost\");\n            offer(i,i+m,j,*dp[i]+price[j]);}}\n    if(!dp[n])return\
    \ {};\n    DisjointRewriteCover out{*dp[n],{}};for(auto i=n;i;i=from[i])if(which[i]!=rules.size())out.uses.emplace_back(from[i],which[i]);std::reverse(out.uses.begin(),out.uses.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryRepairsAndIndexedRewrites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BinaryRepairsAndIndexedRewrites.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <set>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\nnamespace binary_rewrite_detail {\n\
    class Counts{std::vector<std::size_t> a_;\npublic:explicit Counts(std::size_t\
    \ n):a_(n+1){}\n    void adjust(std::size_t p,bool up){for(++p;p<a_.size();p+=p&-p){if(up)++a_[p];else\
    \ --a_[p];}}\n    std::size_t prefix(std::size_t r)const{std::size_t v=0;for(;r;r-=r&-r)v+=a_[r];return\
    \ v;}\n};\ninline void binary(std::string_view s){if(s.find_first_not_of(\"01\"\
    )!=s.npos)throw std::invalid_argument(\"binary word\");}\n}\nclass AlternatingRunDeletionIndex{\n\
    \    std::string s_;binary_rewrite_detail::Counts eq_;\npublic:\n    explicit\
    \ AlternatingRunDeletionIndex(std::string_view s):s_(s),eq_(s.size()){for(std::size_t\
    \ i=1;i<s.size();++i)if(s[i-1]==s[i])eq_.adjust(i,true);}\n    void assign(std::size_t\
    \ i,char c){if(i>=s_.size())throw std::out_of_range(\"letter\");\n        auto\
    \ set=[&](std::size_t j,char adjacent){bool old=adjacent==s_[i],fresh=adjacent==c;if(old!=fresh)eq_.adjust(j,fresh);};\n\
    \        if(i)set(i,s_[i-1]);\n        if(i+1<s_.size())set(i+1,s_[i+1]);\n  \
    \      s_[i]=c;}\n    std::size_t min_erases(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw\
    \ std::out_of_range(\"range\");return l==r?0:eq_.prefix(r)-eq_.prefix(l+1);}\n\
    };\nstruct AdjacentPairResetPlan{struct Step{std::size_t index;bool erase_pair;};std::vector<Step>\
    \ steps;};\ninline std::optional<AdjacentPairResetPlan> binary_raise_or_reset_adjacent_ones(std::string\
    \ s,std::string_view t){\n    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return\
    \ {};\n    auto n=s.size();std::vector<bool> take(n);for(std::size_t i=0;i<n;){if(s[i]!='1'||t[i]!='0'){++i;continue;}if(n==1)return\
    \ {};\n        if(i+1<n&&s[i+1]=='1'&&t[i+1]=='0'){take[i]=true;i+=2;}else{take[i+1<n?i:i-1]=true;++i;}}\n\
    \    AdjacentPairResetPlan a;auto raise=[&](std::size_t i){if(s[i]=='0'){a.steps.push_back({i,false});s[i]='1';}};\n\
    \    for(std::size_t i=0;i<n;++i)if(take[i]){raise(i);raise(i+1);a.steps.push_back({i,true});s[i]=s[i+1]='0';}\n\
    \    for(std::size_t i=0;i<n;++i)if(t[i]=='1')raise(i);\n    return a;\n}\ninline\
    \ std::pair<std::size_t,std::string> repair_no_011_or_110_subsequence(std::string_view\
    \ s){\n    binary_rewrite_detail::binary(s);auto n=s.size();auto ones=std::size_t(std::count(s.begin(),s.end(),'1'));auto\
    \ best=ones?ones-1:0;std::string w(n,'0');if(ones)w[s.find('1')]='1';\n    if(n-ones<best){best=n-ones;w.assign(n,'1');}if(n>=2){auto\
    \ d=(s[0]=='0')+(s[n-1]=='0')+(ones-(s[0]=='1')-(s[n-1]=='1'));if(d<best){best=d;w.assign(n,'0');w.front()=w.back()='1';}}return\
    \ {best,w};\n}\ninline std::optional<std::uint64_t> minimum_binary_row_column_repair_cost(std::string_view\
    \ s,std::string_view t,\n        std::uint32_t flip,std::uint32_t swap,std::uint32_t\
    \ cross){\n    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return\
    \ {};\n    using U=std::uint64_t;U a=0,b=0;for(std::size_t i=0;i<s.size();++i)if(s[i]!=t[i]){if(s[i]=='1')++a;else\
    \ ++b;}\n    U opposite=std::min(a,b),same=std::max(a,b)-opposite,c1=std::min(U(flip)*2,U(swap)),c2=std::min(U(flip)*2,U(swap)+cross),result=0;\n\
    \    auto add=[&](U k,U v){if(k&&v>(std::numeric_limits<U>::max()-result)/k)throw\
    \ std::overflow_error(\"repair cost\");result+=k*v;};\n    add(opposite,c1);add(same/2,c2);add(same%2,flip);return\
    \ result;\n}\ninline std::uint32_t count_two_source_partial_embeddings(std::string_view\
    \ a,std::string_view b,std::string_view t,std::uint32_t mod=1000000007){\n   \
    \ if(!mod)throw std::invalid_argument(\"positive modulus\");\n    auto n=a.size(),m=b.size();using\
    \ U=std::uint64_t;using Row=std::vector<std::uint32_t>;std::vector<Row> d(n+1,Row(m+1));d[0][0]=1%mod;\n\
    \    for(char c:t){std::vector<Row> fresh(n+1,Row(m+1));Row col(m+1);for(std::size_t\
    \ i=0;i<=n;++i){std::uint32_t row=0;\n            for(std::size_t j=0;j<=m;++j){fresh[i][j]=std::uint32_t(((i&&a[i-1]==c?U(col[j]):0)+(j&&b[j-1]==c?U(row):0))%mod);\n\
    \                col[j]=std::uint32_t((U(col[j])+d[i][j])%mod);row=std::uint32_t((U(row)+d[i][j])%mod);}}d.swap(fresh);}\n\
    \    U res=0;for(std::size_t i=1;i<=n;++i)for(std::size_t j=1;j<=m;++j)res=(res+d[i][j])%mod;return\
    \ std::uint32_t(res);\n}\ninline std::string least_subsequence_preserving_all_present_letters(std::string_view\
    \ s){\n    std::array<std::vector<std::size_t>,26> positions;std::array<std::size_t,26>\
    \ ptr{};std::set<std::size_t> must;\n    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw\
    \ std::invalid_argument(\"lowercase\");positions[s[i]-'a'].push_back(i);}\n  \
    \  for(auto& v:positions)if(!v.empty())must.insert(v.back());\n    std::string\
    \ ans;std::size_t left=0;while(!must.empty()){auto bound=*must.begin();for(int\
    \ c=0;c<26;++c){auto& v=positions[c];auto& j=ptr[c];while(j<v.size()&&v[j]<left)++j;\n\
    \            if(j<v.size()&&v[j]<=bound){left=v[j]+1;must.erase(v.back());ans+=char('a'+c);break;}}}return\
    \ ans;\n}\ninline std::pair<std::size_t,std::size_t> longest_one_erasure_palindromic_factor(std::string_view\
    \ s){\n    using B=std::vector<unsigned char>;auto n=s.size();B pal0(n+1,1),pal1(n+1,1),ok0(n+1),ok1(n+1,1);std::pair<std::size_t,std::size_t>\
    \ best{0,std::min(n,std::size_t(1))};\n    for(std::size_t len=2;len<=n;++len){B\
    \ pal(n+1),ok(n+1);for(std::size_t i=0;i<=n-len;++i){bool same=s[i]==s[i+len-1];\n\
    \            pal[i]=same&&pal0[i+1];ok[i]=pal1[i]||pal1[i+1]||(same&&ok0[i+1]);if(ok[i]&&len>best.second-best.first)best={i,i+len};}\n\
    \        pal0.swap(pal1);pal1.swap(pal);ok0.swap(ok1);ok1.swap(ok);}return best;\n\
    }\ninline std::uint32_t count_words_glued_at_unlike_odd_runs(std::uint64_t n,std::uint32_t\
    \ mod=1000000007){\n    using U=std::uint64_t;using M=std::array<std::array<std::uint32_t,2>,2>;if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    auto mul=[&](M a,M b){M c{};for(int\
    \ i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)c[i][j]=std::uint32_t((c[i][j]+U(a[i][k])*b[k][j])%mod);return\
    \ c;};\n    M p{},z{};p[0][0]=p[0][1]=p[1][0]=z[0][0]=z[1][1]=1%mod;while(n){if(n%2)z=mul(z,p);n/=2;if(n)p=mul(p,p);}return\
    \ std::uint32_t(2*U(z[0][1])%mod);\n}\nstruct CloseLetterMergeResult{std::string\
    \ word;std::vector<std::pair<std::size_t,std::size_t>> merged;};\ninline CloseLetterMergeResult\
    \ merge_leftmost_close_equal_letters(std::string_view s,std::size_t k){\n    std::array<std::set<std::size_t>,26>\
    \ pos;binary_rewrite_detail::Counts live(s.size());std::set<std::size_t> candidates;\n\
    \    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw std::invalid_argument(\"\
    lowercase letters\");pos[s[i]-'a'].insert(i);live.adjust(i,true);}\n    auto refresh=[&](auto&\
    \ group,auto p){auto id=*p;auto next=std::next(p);if(next!=group.end()&&live.prefix(*next)-live.prefix(id)<=k)candidates.insert(id);else\
    \ candidates.erase(id);};\n    for(auto& g:pos)for(auto it=g.begin();it!=g.end();++it)refresh(g,it);\n\
    \    CloseLetterMergeResult res;std::vector<bool> gone(s.size());while(!candidates.empty()){auto\
    \ x=*candidates.begin();auto& g=pos[s[x]-'a'];auto jt=std::next(g.find(x));auto\
    \ y=*jt;res.merged.emplace_back(x,y);\n        gone[y]=true;candidates.erase(y);g.erase(jt);live.adjust(y,false);for(auto&\
    \ other:pos){auto after=other.lower_bound(y);if(after!=other.begin())refresh(other,std::prev(after));}}\n\
    \    for(std::size_t i=0;i<s.size();++i)if(!gone[i])res.word+=s[i];\n    return\
    \ res;\n}\nstruct DisjointWildcardRewrite{std::string pattern,replacement;std::uint32_t\
    \ base_cost;};\nstruct DisjointRewriteCover{std::uint64_t cost;std::vector<std::pair<std::size_t,std::size_t>>\
    \ uses;};\ninline std::optional<DisjointRewriteCover> cheapest_disjoint_wildcard_word_rewrites(std::string_view\
    \ s,std::string_view t,const std::vector<DisjointWildcardRewrite>& rules){\n \
    \   if(s.size()!=t.size())return {};\n    using U=std::uint64_t;auto n=s.size();std::vector<U>\
    \ price;for(auto& rule:rules){if(rule.pattern.empty()||rule.pattern.size()!=rule.replacement.size())throw\
    \ std::invalid_argument(\"nonempty length-preserving rule\");\n        auto wild=U(std::count(rule.pattern.begin(),rule.pattern.end(),'*'));if(wild>std::numeric_limits<U>::max()-rule.base_cost)throw\
    \ std::overflow_error(\"rule price\");price.push_back(wild+rule.base_cost);}\n\
    \    std::vector<std::optional<U>> dp(n+1);dp[0]=0;std::vector<std::size_t> from(n+1),which(n+1,rules.size());\n\
    \    auto offer=[&](std::size_t l,std::size_t r,std::size_t id,U val){if(!dp[r]||val<*dp[r]){dp[r]=val;from[r]=l;which[r]=id;}};\n\
    \    for(std::size_t i=0;i<n;++i){if(!dp[i])continue;if(s[i]==t[i])offer(i,i+1,rules.size(),*dp[i]);\n\
    \        for(std::size_t j=0;j<rules.size();++j){auto& rule=rules[j];auto m=rule.pattern.size();if(m>n-i||t.substr(i,m)!=rule.replacement)continue;\n\
    \            bool yes=true;for(std::size_t h=0;h<m;++h)if(rule.pattern[h]!='*'&&rule.pattern[h]!=s[i+h]){yes=false;break;}if(!yes)continue;\n\
    \            if(price[j]>std::numeric_limits<U>::max()-*dp[i])throw std::overflow_error(\"\
    cover cost\");\n            offer(i,i+m,j,*dp[i]+price[j]);}}\n    if(!dp[n])return\
    \ {};\n    DisjointRewriteCover out{*dp[n],{}};for(auto i=n;i;i=from[i])if(which[i]!=rules.size())out.uses.emplace_back(from[i],which[i]);std::reverse(out.uses.begin(),out.uses.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BinaryRepairsAndIndexedRewrites.hpp
  requiredBy:
  - tests/sequence_text2_29_samples.cpp
  - tests/sequence_text2_29.cpp
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BinaryRepairsAndIndexedRewrites.hpp
layout: document
title: "\u5C40\u6240\u7DE8\u96C6\u306E\u6700\u77ED\u624B\u9806\u30FB\u6587\u5B57\u306E\
  \u5408\u6D41\u30FB\u4E8C\u8A9E\u304B\u3089\u306E\u57CB\u3081\u8FBC\u307F"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-point-assignment-alternating-deletion-queries"></a>

## 点置換のたびに指定区間を交互列へ直す最少削除数を求める

文字列への点置換と区間問合せに対し、区間内で同じ文字が隣り合わなくなるまでに必要な最少削除数を求める。

- **API:** `AlternatingRunDeletionIndex(s); assign(i,c); min_erases(l,r)`。任意バイトに対応。最少削除数の問合せ自体は本文を変更しない。
- **根拠:** 同字ランからは高々1字しか残せず各ランの先頭を残せば最適。答えは隣接同字の辺数なので、その指標をFenwick木に載せる。点の変更で変化し得る辺は両側の2本だけ。
- **計算量:** 構築 $O(N\log N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

<a id="text-single-bit-raise-adjacent-pair-reset-plan"></a>

## 0の単点昇格と隣接11の同時消去で目標二進列を作る

等長の二進列に対し、0を1にする操作と隣接11を00にする操作によって一方を他方へ変換する最短手順を求める。

- **API:** `binary_raise_or_reset_adjacent_ones(s,t)`。Stepのerase_pairが真ならindexとその右を同時に0、偽ならindexを1にする。
- **根拠:** 消去の回数を $E$、最初と最後の1数の差を $d$（最後から最初を引く）とすると昇格は $d+2E$ 回で、$E$ を最小化すればよい。元1から目標0の各位置を辺で覆う必要がある。連続する必要位置を2個ずつ組み、余りを任意の隣と組むと最少。選択辺の端を昇格して消去し、最後に必要な1を立てる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-repair-two-forbidden-binary-subsequences"></a>

## 011と110のどちらも部分列に持たない最小反転語を作る

二進列に対し、011と110がいずれも部分列として現れない語へ変える最少点反転数を求める。

- **API:** `repair_no_011_or_110_subsequence(s)`。禁止は連続部分文字列でなく飛び飛びの部分列。
- **根拠:** 0を含むとき、その各0の左右にはそれぞれ高々1個の1しか置けない。従って1が高々1個か、先頭と末尾にだけ1があるか、0のない全1かのいずれか。3形態へのHamming距離を比較する。
- **計算量:** $O(N)$ 時間、返す語以外 $O(1)$ 空間。

<a id="text-equalize-binary-rows-with-swap-cross-flip"></a>

## 列内交換・同位置の行間交換・反転を使い二行を一致させる

同長の二進列2本と3種類の料金に対し、各列内の2位置交換、対応位置の2列間交換、任意の1ビット反転で両列を一致させる最少費用を求める。

- **API:** `minimum_binary_row_column_repair_cost(s,t,flip,swap,cross)`。料金は0以上のuint32。合計はuint64で検査。
- **根拠:** 不一致01・10を逆向きに組めば列内交換1回、同向きなら一方の行間交換を加えてから列内交換1回で直る。いずれも2反転と安い方を選ぶ。最短性は、不一致数を $D$、向きの個数差を $I$、反転数を $f$ とすると列内交換は少なくとも $(D-f)/2$ 回、行間交換は少なくとも $(|I|-f)/2$ 回（負なら0）必要なことによる。多数側から反転する組合せでこの下界は同時に達成される。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-count-target-shuffles-of-two-nonempty-subsequences"></a>

## 二語それぞれの非空部分列を混ぜて目標を作る埋め込み数を求める

二語 $A,B$ と目標語 $T$ に対し、両方の語から1文字以上を選び、語内順序を保って混ぜて $T$ を作る方法を数える。

- **API:** `count_two_source_partial_embeddings(a,b,t,mod)`。法は正のuint32。使わない位置があってよいが、片方の語だけの方法は除く。
- **根拠:** 各語の直近の選択位置（未使用には番兵）を状態とし、次の1字をどちらから選ぶかで遷移。各列または行の直前までの全状態の和を累積すれば、1層あたり表のサイズに比例する。最後は両位置が番兵でない状態を合計。
- **計算量:** 各長さを $A,B,T$ として $O((A+1)(B+1)(T+1))$ 時間、$O((A+1)(B+1))$ 空間（空入力を含む）。

<a id="text-least-subsequence-retaining-each-letter-at-least-once"></a>

## 最後の1個を消せないときの辞書順最小の残り語を求める

英小文字列で、現在2個以上ある文字の好きな1個を消せる。0回以上の削除で得られる辞書順最小の語を求める。

- **API:** `least_subsequence_preserving_all_present_letters(s)`。各字をちょうど1個残す制約ではない。たとえば aab は aab のままの方が ab より小さい。
- **根拠:** 未採用文字の最終出現のうち最も早い位置を越えてはならない。それまでで最小の字を最も早い場所から取り、最終出現制約を更新する。全種を採用した後はそこで止める方が短い接頭辞として小さい。
- **計算量:** $O(26N)$ 時間、$O(N+26)$ 空間。

<a id="text-longest-factor-palindrome-after-one-erasure"></a>

## ちょうど1文字消すと回文になる最長連続区間を求める

文字列に対し、区間内の1文字を消すと回文になる最長の非空連続区間を求める。

- **API:** `longest_one_erasure_palindromic_factor(s)`。1文字の区間も空語へ削除してよい。
- **根拠:** 消した字が端なら残った1文字短い区間が回文であることが必要十分。内側なら両端が等しく、内側の区間が1消去可能でなければならない。回文・1消去可能の2種類を長さ順に更新し、直前2層だけ持つ。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。
- **関連:** [同じ最適値を求める旧API](WordMultiplicityAndEditingProfiles.hpp.html#text-longest-factor-palindromic-after-exactly-one-erasure)。

<a id="text-count-binary-words-glued-from-odd-monochrome-runs"></a>

## 奇数長の単色片から異色境界で合成できる語数を求める

奇数長の単色語を出発点とし、端の文字が異なる2語だけを連結できる。長さ $N$ の異なる完成二進語の個数を求める。

- **API:** `count_words_glued_at_unlike_odd_runs(n,mod)`。空語は生成しない。$N$ はuint64、法は正のuint32。
- **根拠:** 新しい境界でランは融合しないので各ラン長が奇数であることが必要十分。最初の字を決めれば語と奇数の順序付き和が一対一。先頭の項が1ならそれを除き、3以上なら2減らすとFibonacci漸化式になる。2次行列の累乗で計算する。
- **計算量:** $O(\log(N+2))$ 時間、$O(1)$ 空間。

<a id="text-priority-close-equal-letter-merges"></a>

## 更新後の距離に従い優先順で近い同字を合流させる

文字列で現在位置の距離が $K$ 以下の同字対を選び、右側を消す。左端が最小、次に右端が最小の対を毎回使った後の語を求める。

- **API:** `merge_leftmost_close_equal_letters(s,k)`。英小文字。距離は元添字の差でなく現在残っている字の位置差。
- **根拠:** 各左端では同字の次出現だけ調べればよい。生存数をFenwick木で持つ。1削除で距離が縮む各字種の連続同字対は、その位置をまたぐ1対だけなので各字種の直前出現の候補だけ更新し、最小の有効左端を取り続ける。
- **計算量:** $O(26N\log N)$ 時間、$O(N+26)$ 空間。

<a id="text-disjoint-single-use-wildcard-rewrite-cover"></a>

## 重ならない1回限りのワイルドカード置換で目標語を作る

同長の二語と、入力側だけにワイルドカードを含められる等長の置換候補が与えられる。使用区間を重ねずに目標語を作る最少費用を求める。

- **API:** `cheapest_disjoint_wildcard_word_rewrites(s,t,rules)`。* は任意の1字。費用は基本料金＋ワイルドカード数。検査した到達接頭辞費用がuint64を超える場合は例外。
- **根拠:** 使用位置が重ならないため左から順に処理できる。先頭から位置までを作る最少費用を持ち、等しい1字をそのまま残すか、原文に一致し対応する目標区間をそのまま書くルールを一度使う。
- **計算量:** 規則長合計を $L$ として $O(N(L+1))$ 時間、規則数 $R$ に対し $O(N+R)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/BinaryRepairsAndIndexedRewrites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    AlternatingRunDeletionIndex idx("AAB"); assert(idx.min_erases(0,3)==1);
    idx.assign(1,'B'); assert(idx.min_erases(0,2)==0);
    assert(binary_raise_or_reset_adjacent_ones("11","00")->steps.size()==1);
    assert(repair_no_011_or_110_subsequence("0110").first==1);
    assert(minimum_binary_row_column_repair_cost("01","10",10,2,3)==2);
    assert(count_two_source_partial_embeddings("ab","cde","ace")==1);
    assert(least_subsequence_preserving_all_present_letters("aab")=="aab");
    auto p=longest_one_erasure_palindromic_factor("abca"); assert(p.second-p.first==4);
    assert(count_words_glued_at_unlike_odd_runs(4)==6);
    assert(merge_leftmost_close_equal_letters("abba",2).word=="ab");
    std::vector<DisjointWildcardRewrite> rules{DisjointWildcardRewrite{"a*","xy",3}};
    assert(cheapest_disjoint_wildcard_word_rewrites("ab","xy",rules)->cost==4);
}
~~~
