---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BinaryRepairsAndIndexedRewrites.hpp
    title: "\u5C40\u6240\u7DE8\u96C6\u306E\u6700\u77ED\u624B\u9806\u30FB\u6587\u5B57\
      \u306E\u5408\u6D41\u30FB\u4E8C\u8A9E\u304B\u3089\u306E\u57CB\u3081\u8FBC\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_29_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t,w;std::size_t n,m,k;unsigned f,b,c;\nif(op==\"\
    LC3777\"){std::cin>>s>>n;AlternatingRunDeletionIndex idx(s);while(n--){int kind;std::cin>>m>>kind>>k;if(kind==1){s.at(k)=s.at(k)=='A'?'B':'A';idx.assign(k,s[k]);}else\
    \ {std::size_t r;std::cin>>r;std::cout<<idx.min_erases(k,r+1)<<' ';}}}\nelse if(op==\"\
    LC3980\"){std::cin>>s>>t;auto p=binary_raise_or_reset_adjacent_ones(s,t);std::cout<<(p?int(p->steps.size()):-1);}\n\
    else if(op==\"LC3922\"){std::cin>>s;std::cout<<repair_no_011_or_110_subsequence(s).first;}\n\
    else if(op==\"LC3800\"){std::cin>>s>>t>>f>>b>>c;std::cout<<*minimum_binary_row_column_repair_cost(s,t,f,b,c);}\n\
    else if(op==\"LC3981\"){std::cin>>s>>t>>w;std::cout<<count_two_source_partial_embeddings(s,t,w);}\n\
    else if(op==\"LC3816\"){std::cin>>s;std::cout<<least_subsequence_preserving_all_present_letters(s);}\n\
    else if(op==\"LC3844\"){std::cin>>s;auto p=longest_one_erasure_palindromic_factor(s);std::cout<<p.second-p.first;}\n\
    else if(op==\"LC4073\"){std::uint64_t v;std::cin>>v;std::cout<<count_words_glued_at_unlike_odd_runs(v);}\n\
    else if(op==\"LC3853\"){std::cin>>s>>k;std::cout<<merge_leftmost_close_equal_letters(s,k).word;}\n\
    else if(op==\"LC3995\"){std::cin>>s>>t>>n;std::vector<DisjointWildcardRewrite>\
    \ rules(n);for(auto& x:rules){std::cin>>m>>x.pattern>>x.replacement;if(m!=2)return\
    \ 4;}std::cin>>m;if(m!=n)return 4;for(auto& x:rules)std::cin>>x.base_cost;auto\
    \ p=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);std::cout<<(p?std::int64_t(p->cost):-1);}\n\
    else return 3;}\n"
  code: '#include "../daily/string/BinaryRepairsAndIndexedRewrites.hpp"

    #include <iostream>

    using namespace eez::daily;

    int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t,w;std::size_t
    n,m,k;unsigned f,b,c;

    if(op=="LC3777"){std::cin>>s>>n;AlternatingRunDeletionIndex idx(s);while(n--){int
    kind;std::cin>>m>>kind>>k;if(kind==1){s.at(k)=s.at(k)==''A''?''B'':''A'';idx.assign(k,s[k]);}else
    {std::size_t r;std::cin>>r;std::cout<<idx.min_erases(k,r+1)<<'' '';}}}

    else if(op=="LC3980"){std::cin>>s>>t;auto p=binary_raise_or_reset_adjacent_ones(s,t);std::cout<<(p?int(p->steps.size()):-1);}

    else if(op=="LC3922"){std::cin>>s;std::cout<<repair_no_011_or_110_subsequence(s).first;}

    else if(op=="LC3800"){std::cin>>s>>t>>f>>b>>c;std::cout<<*minimum_binary_row_column_repair_cost(s,t,f,b,c);}

    else if(op=="LC3981"){std::cin>>s>>t>>w;std::cout<<count_two_source_partial_embeddings(s,t,w);}

    else if(op=="LC3816"){std::cin>>s;std::cout<<least_subsequence_preserving_all_present_letters(s);}

    else if(op=="LC3844"){std::cin>>s;auto p=longest_one_erasure_palindromic_factor(s);std::cout<<p.second-p.first;}

    else if(op=="LC4073"){std::uint64_t v;std::cin>>v;std::cout<<count_words_glued_at_unlike_odd_runs(v);}

    else if(op=="LC3853"){std::cin>>s>>k;std::cout<<merge_leftmost_close_equal_letters(s,k).word;}

    else if(op=="LC3995"){std::cin>>s>>t>>n;std::vector<DisjointWildcardRewrite> rules(n);for(auto&
    x:rules){std::cin>>m>>x.pattern>>x.replacement;if(m!=2)return 4;}std::cin>>m;if(m!=n)return
    4;for(auto& x:rules)std::cin>>x.base_cost;auto p=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);std::cout<<(p?std::int64_t(p->cost):-1);}

    else return 3;}

    '
  dependsOn:
  - daily/string/BinaryRepairsAndIndexedRewrites.hpp
  isVerificationFile: false
  path: tests/sequence_text2_29_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_29_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_29_samples.cpp
- /library/tests/sequence_text2_29_samples.cpp.html
title: tests/sequence_text2_29_samples.cpp
---
