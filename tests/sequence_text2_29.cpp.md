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
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_29.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <queue>\n#include <random>\n\
    using namespace eez::daily;using S=std::string;using Z=std::size_t;using U=std::uint64_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic S bits(int x,int n){S s(n,'0');for(int i=0;i<n;++i)s[i]+=bool(x&(1<<i));return\
    \ s;}\nstatic void binary(){for(int n=0;n<=6;++n){int m=1<<n;for(int x=0;x<m;++x){std::vector<int>\
    \ d(m,-1),q{x};d[x]=0;\n            for(Z it=0;it<q.size();++it){int v=q[it];auto\
    \ push=[&](int y){if(d[y]<0){d[y]=d[v]+1;q.push_back(y);}};\n                for(int\
    \ i=0;i<n;++i){if(!(v&(1<<i)))push(v|(1<<i));if(i+1<n&&((v>>i)&3)==3)push(v^(3<<i));}}\n\
    \            for(int y=0;y<m;++y){auto s=bits(x,n),t=bits(y,n);auto plan=binary_raise_or_reset_adjacent_ones(s,t);assert(bool(plan)==(d[y]>=0));if(plan){assert(int(plan->steps.size())==d[y]);\n\
    \                    for(auto [i,pair]:plan->steps){if(pair){assert(s.at(i)=='1'&&s.at(i+1)=='1');s[i]=s[i+1]='0';}else{assert(s.at(i)=='0');s[i]='1';}}assert(s==t);}++checks;}}}\n\
    \    for(int n=0;n<=4;++n)for(auto cost:std::vector<std::array<int,3>>{{1,5,7},{7,4,0},{10,1,8},{5,4,8},{3,9,1},{6,0,2}}){\n\
    \        int m=1<<n,h=m*m;std::vector<int>d(h,1000000);std::priority_queue<std::pair<int,int>>\
    \ pq;for(int a=0;a<m;++a){int id=a*m+a;d[id]=0;pq.emplace(0,id);}\n        while(!pq.empty()){auto\
    \ [minus,x]=pq.top();pq.pop();if(-minus!=d[x])continue;auto offer=[&](int y,int\
    \ c){if(d[x]+c<d[y]){d[y]=d[x]+c;pq.emplace(-d[y],y);}};\n            for(int\
    \ i=0;i<2*n;++i){offer(x^(1<<i),cost[0]);if(i<n&&((x>>i)^(x>>(i+n)))%2)offer(x^(1<<i)^(1<<(i+n)),cost[2]);\n\
    \                for(int j=i+1;j<(i<n?n:2*n);++j)if(((x>>i)^(x>>j))%2)offer(x^(1<<i)^(1<<j),cost[1]);}}\n\
    \        for(int x=0;x<h;++x){assert(minimum_binary_row_column_repair_cost(bits(x%m,n),bits(x/m,n),cost[0],cost[1],cost[2])==U(d[x]));++checks;}}\n\
    \    for(int n=0;n<=8;++n)for(int x=0;x<(1<<n);++x){auto s=bits(x,n);auto [cost,target]=repair_no_011_or_110_subsequence(s);\n\
    \        int best=n+1;auto valid=[](const S& word){for(Z i=0;i<word.size();++i)for(Z\
    \ j=i+1;j<word.size();++j)for(Z k=j+1;k<word.size();++k){\n            auto p=word.substr(i,1)+word[j]+word[k];if(p==\"\
    011\"||p==\"110\")return false;}\n            return true;};\n        for(int\
    \ y=0;y<(1<<n);++y){auto v=bits(y,n);if(valid(v)){int h=0;for(int i=0;i<n;++i)h+=v[i]!=s[i];best=std::min(best,h);}}\n\
    \        int dist=0;for(int i=0;i<n;++i)dist+=s[i]!=target[i];assert(int(cost)==best&&dist==best&&valid(target));++checks;}\n\
    }\nstatic void strings(){std::mt19937 g(2829);for(int it=0;it<250;++it){S s;for(int\
    \ j=0;j<7;++j)s+=char('a'+g()%3);AlternatingRunDeletionIndex idx(s);\n       \
    \ for(int q=0;q<8;++q){Z p=g()%7;char c=char('a'+g()%3);idx.assign(p,c);s[p]=c;\n\
    \            for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){Z best=r-l;for(unsigned\
    \ m=0;m<(1u<<(r-l));++m){S w;for(Z j=l;j<r;++j)if(m&(1u<<(j-l)))w+=s[j];\n   \
    \                     if(std::adjacent_find(w.begin(),w.end())==w.end())best=std::min(best,r-l-w.size());}assert(idx.min_erases(l,r)==best);++checks;}}}\n\
    \    words(\"ab\",3,[](S a){words(\"ab\",3,[&](S b){words(\"ab\",4,[&](S t){auto\
    \ go=[&](auto&& self,Z i,Z j,Z h,bool A,bool B)->U{if(h==t.size())return A&&B;U\
    \ z=0;\n                    for(Z k=i;k<a.size();++k)if(a[k]==t[h])z+=self(self,k+1,j,h+1,true,B);\n\
    \                    for(Z k=j;k<b.size();++k)if(b[k]==t[h])z+=self(self,i,k+1,h+1,A,true);\n\
    \                    return z;};assert(count_two_source_partial_embeddings(a,b,t,13)==go(go,0,0,0,false,false)%13);++checks;});});});\n\
    \    words(\"abc\",7,[](S s){std::set<char> required(s.begin(),s.end());std::optional<S>\
    \ best;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(Z j=0;j<s.size();++j)if(m&(1u<<j))w+=s[j];\n\
    \            if(std::set<char>(w.begin(),w.end())==required&&(!best||w<*best))best=w;}assert(least_subsequence_preserving_all_present_letters(s)==*best);++checks;\n\
    \        std::pair<Z,Z> want{};for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){bool\
    \ yes=false;for(Z d=i;d<j;++d){auto w=s.substr(i,d-i)+s.substr(d+1,j-d-1);yes|=std::equal(w.begin(),w.end(),w.rbegin());}\n\
    \                if(yes&&j-i>want.second-want.first)want={i,j};}assert(longest_one_erasure_palindromic_factor(s)==want);++checks;\n\
    \        for(Z k=0;k<=s.size();++k){auto v=s;std::vector<Z> pos;for(Z i=0;i<s.size();++i)pos.push_back(i);std::vector<std::pair<Z,Z>>\
    \ merges;\n            for(;;){bool did=false;for(Z i=0;i<v.size()&&!did;++i)for(Z\
    \ j=i+1;j<v.size()&&j-i<=k;++j)if(v[i]==v[j]){merges.emplace_back(pos[i],pos[j]);v.erase(j,1);pos.erase(pos.begin()+j);did=true;break;}if(!did)break;}\n\
    \            auto p=merge_leftmost_close_equal_letters(s,k);assert(p.word==v&&p.merged==merges);++checks;}});\n\
    \    std::vector<std::set<S>> good(12);for(Z n=1;n<good.size();++n){if(n%2){good[n].insert(S(n,'a'));good[n].insert(S(n,'b'));}\n\
    \        for(Z j=1;j<n;++j)for(auto& a:good[j])for(auto& b:good[n-j])if(a.back()!=b.front())good[n].insert(a+b);\n\
    \        for(unsigned q:{1,5,1009}){assert(count_words_glued_at_unlike_odd_runs(n,q)==good[n].size()%q);++checks;}}\n\
    \    for(int it=0;it<2000;++it){Z n=g()%7;S s,t;for(Z j=0;j<n;++j){s+=char('a'+g()%2);t+=char('a'+g()%2);}std::vector<DisjointWildcardRewrite>\
    \ rules;\n        for(int j=0;j<4;++j){S a,b;Z len=1+g()%3;for(Z k=0;k<len;++k){a+=\"\
    ab*\"[g()%3];b+=char('a'+g()%2);}rules.push_back({a,b,unsigned(g()%4)});}\n  \
    \      auto oracle=[&](auto&& self,Z i,S v,U value)->std::optional<U>{if(i>=n)return\
    \ v==t?std::optional<U>{value}:std::nullopt;auto best=self(self,i+1,v,value);\n\
    \            for(auto& rule:rules){auto m=rule.pattern.size();if(m>n-i)continue;bool\
    \ ok=true;auto w=v;U charge=rule.base_cost;for(Z j=0;j<m;++j){if(rule.pattern[j]=='*')++charge;else\
    \ ok&=v[i+j]==rule.pattern[j];w[i+j]=rule.replacement[j];}\n                if(ok){auto\
    \ cand=self(self,i+m,w,value+charge);if(cand&&(!best||*cand<*best))best=cand;}}return\
    \ best;};\n        auto expected=oracle(oracle,0,s,0);auto plan=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);assert(bool(plan)==bool(expected));if(plan){assert(plan->cost==*expected);Z\
    \ end=0;U cost=0;for(auto [i,id]:plan->uses){\n                auto& r=rules.at(id);assert(i>=end);end=i+r.pattern.size();cost+=r.base_cost;for(Z\
    \ j=0;j<r.pattern.size();++j){assert(r.pattern[j]=='*'||r.pattern[j]==s.at(i+j));cost+=r.pattern[j]=='*';s[i+j]=r.replacement[j];}}assert(s==t&&cost==*expected);}++checks;}\n\
    }\nint main(){binary();strings();std::cout<<checks<<\" independent checks\\n\"\
    ;}\n"
  code: "#include \"../daily/string/BinaryRepairsAndIndexedRewrites.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <queue>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using Z=std::size_t;using U=std::uint64_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic S bits(int x,int n){S s(n,'0');for(int i=0;i<n;++i)s[i]+=bool(x&(1<<i));return\
    \ s;}\nstatic void binary(){for(int n=0;n<=6;++n){int m=1<<n;for(int x=0;x<m;++x){std::vector<int>\
    \ d(m,-1),q{x};d[x]=0;\n            for(Z it=0;it<q.size();++it){int v=q[it];auto\
    \ push=[&](int y){if(d[y]<0){d[y]=d[v]+1;q.push_back(y);}};\n                for(int\
    \ i=0;i<n;++i){if(!(v&(1<<i)))push(v|(1<<i));if(i+1<n&&((v>>i)&3)==3)push(v^(3<<i));}}\n\
    \            for(int y=0;y<m;++y){auto s=bits(x,n),t=bits(y,n);auto plan=binary_raise_or_reset_adjacent_ones(s,t);assert(bool(plan)==(d[y]>=0));if(plan){assert(int(plan->steps.size())==d[y]);\n\
    \                    for(auto [i,pair]:plan->steps){if(pair){assert(s.at(i)=='1'&&s.at(i+1)=='1');s[i]=s[i+1]='0';}else{assert(s.at(i)=='0');s[i]='1';}}assert(s==t);}++checks;}}}\n\
    \    for(int n=0;n<=4;++n)for(auto cost:std::vector<std::array<int,3>>{{1,5,7},{7,4,0},{10,1,8},{5,4,8},{3,9,1},{6,0,2}}){\n\
    \        int m=1<<n,h=m*m;std::vector<int>d(h,1000000);std::priority_queue<std::pair<int,int>>\
    \ pq;for(int a=0;a<m;++a){int id=a*m+a;d[id]=0;pq.emplace(0,id);}\n        while(!pq.empty()){auto\
    \ [minus,x]=pq.top();pq.pop();if(-minus!=d[x])continue;auto offer=[&](int y,int\
    \ c){if(d[x]+c<d[y]){d[y]=d[x]+c;pq.emplace(-d[y],y);}};\n            for(int\
    \ i=0;i<2*n;++i){offer(x^(1<<i),cost[0]);if(i<n&&((x>>i)^(x>>(i+n)))%2)offer(x^(1<<i)^(1<<(i+n)),cost[2]);\n\
    \                for(int j=i+1;j<(i<n?n:2*n);++j)if(((x>>i)^(x>>j))%2)offer(x^(1<<i)^(1<<j),cost[1]);}}\n\
    \        for(int x=0;x<h;++x){assert(minimum_binary_row_column_repair_cost(bits(x%m,n),bits(x/m,n),cost[0],cost[1],cost[2])==U(d[x]));++checks;}}\n\
    \    for(int n=0;n<=8;++n)for(int x=0;x<(1<<n);++x){auto s=bits(x,n);auto [cost,target]=repair_no_011_or_110_subsequence(s);\n\
    \        int best=n+1;auto valid=[](const S& word){for(Z i=0;i<word.size();++i)for(Z\
    \ j=i+1;j<word.size();++j)for(Z k=j+1;k<word.size();++k){\n            auto p=word.substr(i,1)+word[j]+word[k];if(p==\"\
    011\"||p==\"110\")return false;}\n            return true;};\n        for(int\
    \ y=0;y<(1<<n);++y){auto v=bits(y,n);if(valid(v)){int h=0;for(int i=0;i<n;++i)h+=v[i]!=s[i];best=std::min(best,h);}}\n\
    \        int dist=0;for(int i=0;i<n;++i)dist+=s[i]!=target[i];assert(int(cost)==best&&dist==best&&valid(target));++checks;}\n\
    }\nstatic void strings(){std::mt19937 g(2829);for(int it=0;it<250;++it){S s;for(int\
    \ j=0;j<7;++j)s+=char('a'+g()%3);AlternatingRunDeletionIndex idx(s);\n       \
    \ for(int q=0;q<8;++q){Z p=g()%7;char c=char('a'+g()%3);idx.assign(p,c);s[p]=c;\n\
    \            for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){Z best=r-l;for(unsigned\
    \ m=0;m<(1u<<(r-l));++m){S w;for(Z j=l;j<r;++j)if(m&(1u<<(j-l)))w+=s[j];\n   \
    \                     if(std::adjacent_find(w.begin(),w.end())==w.end())best=std::min(best,r-l-w.size());}assert(idx.min_erases(l,r)==best);++checks;}}}\n\
    \    words(\"ab\",3,[](S a){words(\"ab\",3,[&](S b){words(\"ab\",4,[&](S t){auto\
    \ go=[&](auto&& self,Z i,Z j,Z h,bool A,bool B)->U{if(h==t.size())return A&&B;U\
    \ z=0;\n                    for(Z k=i;k<a.size();++k)if(a[k]==t[h])z+=self(self,k+1,j,h+1,true,B);\n\
    \                    for(Z k=j;k<b.size();++k)if(b[k]==t[h])z+=self(self,i,k+1,h+1,A,true);\n\
    \                    return z;};assert(count_two_source_partial_embeddings(a,b,t,13)==go(go,0,0,0,false,false)%13);++checks;});});});\n\
    \    words(\"abc\",7,[](S s){std::set<char> required(s.begin(),s.end());std::optional<S>\
    \ best;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(Z j=0;j<s.size();++j)if(m&(1u<<j))w+=s[j];\n\
    \            if(std::set<char>(w.begin(),w.end())==required&&(!best||w<*best))best=w;}assert(least_subsequence_preserving_all_present_letters(s)==*best);++checks;\n\
    \        std::pair<Z,Z> want{};for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){bool\
    \ yes=false;for(Z d=i;d<j;++d){auto w=s.substr(i,d-i)+s.substr(d+1,j-d-1);yes|=std::equal(w.begin(),w.end(),w.rbegin());}\n\
    \                if(yes&&j-i>want.second-want.first)want={i,j};}assert(longest_one_erasure_palindromic_factor(s)==want);++checks;\n\
    \        for(Z k=0;k<=s.size();++k){auto v=s;std::vector<Z> pos;for(Z i=0;i<s.size();++i)pos.push_back(i);std::vector<std::pair<Z,Z>>\
    \ merges;\n            for(;;){bool did=false;for(Z i=0;i<v.size()&&!did;++i)for(Z\
    \ j=i+1;j<v.size()&&j-i<=k;++j)if(v[i]==v[j]){merges.emplace_back(pos[i],pos[j]);v.erase(j,1);pos.erase(pos.begin()+j);did=true;break;}if(!did)break;}\n\
    \            auto p=merge_leftmost_close_equal_letters(s,k);assert(p.word==v&&p.merged==merges);++checks;}});\n\
    \    std::vector<std::set<S>> good(12);for(Z n=1;n<good.size();++n){if(n%2){good[n].insert(S(n,'a'));good[n].insert(S(n,'b'));}\n\
    \        for(Z j=1;j<n;++j)for(auto& a:good[j])for(auto& b:good[n-j])if(a.back()!=b.front())good[n].insert(a+b);\n\
    \        for(unsigned q:{1,5,1009}){assert(count_words_glued_at_unlike_odd_runs(n,q)==good[n].size()%q);++checks;}}\n\
    \    for(int it=0;it<2000;++it){Z n=g()%7;S s,t;for(Z j=0;j<n;++j){s+=char('a'+g()%2);t+=char('a'+g()%2);}std::vector<DisjointWildcardRewrite>\
    \ rules;\n        for(int j=0;j<4;++j){S a,b;Z len=1+g()%3;for(Z k=0;k<len;++k){a+=\"\
    ab*\"[g()%3];b+=char('a'+g()%2);}rules.push_back({a,b,unsigned(g()%4)});}\n  \
    \      auto oracle=[&](auto&& self,Z i,S v,U value)->std::optional<U>{if(i>=n)return\
    \ v==t?std::optional<U>{value}:std::nullopt;auto best=self(self,i+1,v,value);\n\
    \            for(auto& rule:rules){auto m=rule.pattern.size();if(m>n-i)continue;bool\
    \ ok=true;auto w=v;U charge=rule.base_cost;for(Z j=0;j<m;++j){if(rule.pattern[j]=='*')++charge;else\
    \ ok&=v[i+j]==rule.pattern[j];w[i+j]=rule.replacement[j];}\n                if(ok){auto\
    \ cand=self(self,i+m,w,value+charge);if(cand&&(!best||*cand<*best))best=cand;}}return\
    \ best;};\n        auto expected=oracle(oracle,0,s,0);auto plan=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);assert(bool(plan)==bool(expected));if(plan){assert(plan->cost==*expected);Z\
    \ end=0;U cost=0;for(auto [i,id]:plan->uses){\n                auto& r=rules.at(id);assert(i>=end);end=i+r.pattern.size();cost+=r.base_cost;for(Z\
    \ j=0;j<r.pattern.size();++j){assert(r.pattern[j]=='*'||r.pattern[j]==s.at(i+j));cost+=r.pattern[j]=='*';s[i+j]=r.replacement[j];}}assert(s==t&&cost==*expected);}++checks;}\n\
    }\nint main(){binary();strings();std::cout<<checks<<\" independent checks\\n\"\
    ;}\n"
  dependsOn:
  - daily/string/BinaryRepairsAndIndexedRewrites.hpp
  isVerificationFile: false
  path: tests/sequence_text2_29.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_29.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_29.cpp
- /library/tests/sequence_text2_29.cpp.html
title: tests/sequence_text2_29.cpp
---
