---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/KeyboardSpellingOperations.hpp
    title: "\u96A3\u63A5\u79FB\u52D5\u30FB\u5186\u74B0\u30B7\u30D5\u30C8\u30FB\u6587\
      \u5B57\u591A\u91CD\u96C6\u5408\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/string/LiteralExpansionOperations.hpp
    title: "\u56FA\u5B9A\u8A9E\u306E\u5C55\u958B\u30FB\u633F\u5165\u3068\u524A\u9664\
      \u5F97\u70B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/KeyboardSpellingOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/KeyboardSpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::size_t>\
    \ spelling_walk_turns(std::string_view tape,std::string_view q,\n            \
    \                    int first=0,std::size_t work=50'000'000){\n    if(first <\
    \ -1 || first>1)throw std::invalid_argument(\"first must be -1, 0, or +1\");\n\
    \    if(q.empty())return 0;\n    auto n=tape.size(),m=q.size();if(!n)return std::nullopt;\n\
    \    if(m>work/n)throw std::length_error(\"walk work limit\");\n    const auto\
    \ inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::array<std::size_t,2>>\
    \ d(n,{inf,inf}),next=d;\n    for(std::size_t i=0;i<n;++i)if(tape[i]==q[0])d[i]={0,0};\n\
    \    for(std::size_t j=1;j<m;++j){\n        std::fill(next.begin(),next.end(),std::array<std::size_t,2>{inf,inf});\n\
    \        for(std::size_t i=0;i<n;++i)if(tape[i]==q[j])for(int v=0;v<2;++v){\n\
    \            if((j==1 && first && first!=2*v-1)||(v && i==0)||(!v && i+1==n))continue;\n\
    \            const auto& prev=d[v?i-1:i+1];\n            next[i][v]=std::min(prev[v],prev[1-v]==inf?inf:prev[1-v]+1);\n\
    \        }\n        d.swap(next);\n    }\n    auto best=inf;for(const auto& v:d)best=std::min({best,v[0],v[1]});\n\
    \    if(best==inf)return std::nullopt;\n    return best;\n}\n// Dial starts at\
    \ index 0; each step rotates one position or presses the current key.\ninline\
    \ std::optional<std::size_t> ring_dial_spelling(std::string_view ring,std::string_view\
    \ q,\n                                                  std::size_t work=50'000'000){\n\
    \    if(q.empty())return 0;\n    const auto n=ring.size();if(!n)return std::nullopt;\n\
    \    if(q.size()>work/n)throw std::length_error(\"dial work limit\");\n    const\
    \ auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>d(n,inf);d[0]=0;\n\
    \    for(char c:q){\n        auto relax=[&](std::size_t i,std::size_t j){if(d[i]!=inf)d[j]=std::min(d[j],d[i]+1);};\n\
    \        for(int sweep=0;sweep<2;sweep++)for(std::size_t i=0;i<n;++i)relax(i,i+1==n?0:i+1);\n\
    \        for(int sweep=0;sweep<2;sweep++)for(auto i=n;i--;)relax(i,i?i-1:n-1);\n\
    \        for(std::size_t i=0;i<n;++i)if(ring[i]==c&&d[i]!=inf){\n            if(d[i]==inf-1)throw\
    \ std::overflow_error(\"dial steps\");\n            ++d[i];\n        }else d[i]=inf;\n\
    \    }\n    auto x=*std::min_element(d.begin(),d.end());if(x==inf)return std::nullopt;return\
    \ x;\n}\nstruct SpellingPass {bool backwards;std::size_t end;};\n// Each fresh\
    \ pass scans all of P in a freely chosen direction, emitting a subsequence.\n\
    inline std::optional<std::vector<SpellingPass>> bidirectional_spelling_passes(std::string_view\
    \ p,std::string_view q){\n    std::array<std::vector<std::size_t>,256> at;\n \
    \   for(std::size_t i=0;i<p.size();++i)at[static_cast<unsigned char>(p[i])].push_back(i);\n\
    \    std::vector<SpellingPass> out;\n    for(std::size_t start=0;start<q.size();){\n\
    \        std::size_t f=start,b=start,left=0,right=p.size();\n        while(f<q.size()){const\
    \ auto& v=at[static_cast<unsigned char>(q[f])];\n            auto it=std::lower_bound(v.begin(),v.end(),left);if(it==v.end())break;left=*it+1;++f;}\n\
    \        while(b<q.size()){const auto& v=at[static_cast<unsigned char>(q[b])];\n\
    \            auto it=std::lower_bound(v.begin(),v.end(),right);if(it==v.begin())break;right=*--it;++b;}\n\
    \        if(f==start&&b==start)return std::nullopt;\n        start=std::max(f,b);out.push_back({b>f,start});\n\
    \    }\n    return out;\n}\n// Cover a target by unlimited copies of named literal\
    \ stickers; letters on a\n// sticker can be cut apart and reordered, unused letters\
    \ may be discarded.\ninline std::optional<std::vector<std::size_t>> sticker_spelling(std::span<const\
    \ std::string_view> stickers,\n        std::string_view q,std::size_t max_letters=18,std::size_t\
    \ work=150'000'000){\n    const auto m=q.size();if(!m)return std::vector<std::size_t>{};\n\
    \    if(stickers.empty())return std::nullopt;\n    if(m>max_letters||m>=std::numeric_limits<std::size_t>::digits)throw\
    \ std::length_error(\"sticker mask limit\");\n    const std::size_t states=std::size_t(1)<<m;\n\
    \    if(states>work/m/stickers.size())throw std::length_error(\"sticker work limit\"\
    );\n    std::vector<std::array<std::size_t,256>> cnt(stickers.size());\n    for(std::size_t\
    \ i=0;i<stickers.size();++i)for(unsigned char c:stickers[i])++cnt[i][c];\n   \
    \ std::array<int,256> compressed{};compressed.fill(-1);int a=0;\n    std::vector<unsigned>\
    \ key;for(unsigned char c:q){if(compressed[c]<0)compressed[c]=a++;key.push_back(unsigned(compressed[c]));}\n\
    \    std::vector<std::size_t> d(states,m+1),prev(states),who(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask+1<states;++mask)if(d[mask]<=m) {\n        std::size_t\
    \ first=0;while(mask&(std::size_t(1)<<first))++first;\n        for(std::size_t\
    \ id=0;id<stickers.size();++id){\n            if(!cnt[id][static_cast<unsigned\
    \ char>(q[first])])continue;\n            std::array<std::size_t,256> used{};\n\
    \            auto t=mask;for(std::size_t j=first;j<m;++j)if(!(t&(std::size_t(1)<<j))){\n\
    \                auto c=static_cast<unsigned char>(q[j]);if(used[key[j]]<cnt[id][c]){++used[key[j]];t|=std::size_t(1)<<j;}\n\
    \            }\n            if(d[t]>d[mask]+1){d[t]=d[mask]+1;prev[t]=mask;who[t]=id;}\n\
    \        }\n    }\n    if(d.back()>m)return std::nullopt;\n    std::vector<std::size_t>\
    \ out;for(auto t=states-1;t;t=prev[t])out.push_back(who[t]);\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Two initially unplaced fingers on the row-major A..Z keyboard of\
    \ the stated width.\ninline std::optional<std::size_t> two_finger_spelling(std::string_view\
    \ q,unsigned width=6){\n    if(!width||width>26||q.find_first_not_of(\"ABCDEFGHIJKLMNOPQRSTUVWXYZ\"\
    )!=q.npos)return std::nullopt;\n    if(q.empty())return 0;\n    auto dist=[&](unsigned\
    \ a,unsigned b)->unsigned{if(a==26)return 0;return std::max(a/width,b/width)-std::min(a/width,b/width)+std::max(a%width,b%width)-std::min(a%width,b%width);};\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::array<std::size_t,27>\
    \ d{};d.fill(inf);d[26]=0;unsigned last=q[0]-'A';\n    for(std::size_t j=1;j<q.size();++j){unsigned\
    \ next=q[j]-'A';std::array<std::size_t,27> nd;nd.fill(inf);\n        auto upd=[&](std::size_t\
    \ &v,std::size_t x,unsigned dx){if(x<inf-dx)v=std::min(v,x+dx);};\n        for(unsigned\
    \ idle=0;idle<=26;++idle)if(d[idle]!=inf){upd(nd[idle],d[idle],dist(last,next));upd(nd[last],d[idle],dist(idle,next));}\n\
    \        d=nd;last=next;\n    }\n    auto best=*std::min_element(d.begin(),d.end());if(best==inf)throw\
    \ std::overflow_error(\"keyboard distance\");\n    return best;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/LiteralExpansionOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LiteralExpansionOperations.hpp.html\n\
    #line 5 \"daily/string/LiteralExpansionOperations.hpp\"\n#include <bit>\n#line\
    \ 7 \"daily/string/LiteralExpansionOperations.hpp\"\n#include <cstdint>\n#line\
    \ 10 \"daily/string/LiteralExpansionOperations.hpp\"\n#include <set>\n#line 12\
    \ \"daily/string/LiteralExpansionOperations.hpp\"\n#include <string>\n#line 15\
    \ \"daily/string/LiteralExpansionOperations.hpp\"\n\nnamespace eez::daily {\n\n\
    // Delete at most k bytes; minimize decimal run-length encoding length, omitting\
    \ a count of 1.\ninline std::size_t shortest_rle_after_deletions(std::string_view\
    \ s,std::size_t k,std::size_t max_n=400){\n    const auto n=s.size();if(k>=n)return\
    \ 0;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    RLE length limit\");\n    std::vector<std::size_t> run(n+1);for(std::size_t i=1;i<=n;++i)run[i]=1+(i>1?std::to_string(i).size():0);\n\
    \    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(k+1));\n\
    \    for(auto i=n;i--;)for(std::size_t b=0;b<=k;++b){\n        std::size_t best=b\
    \ ? d[i+1][b-1] : n,count=0,removed=0;\n        for(auto j=i;j<n;++j){if(s[j]==s[i])++count;else\
    \ if(++removed>b)break;\n            best=std::min(best,run[count]+d[j+1][b-removed]);}\n\
    \        d[i][b]=best;\n    }\n    return d[0][k];\n}\n// Remove a block of c\
    \ equal adjacent bytes for c*c points. Maximize total points.\ninline std::size_t\
    \ square_run_removal_score(std::string_view s,std::size_t max_n=90){\n    const\
    \ auto n=s.size();if(!n)return 0;auto lim=std::numeric_limits<std::size_t>::max();\n\
    \    if(n>max_n||n>lim/n/n)throw std::length_error(\"remove boxes table limit\"\
    );\n    std::vector<std::size_t> memo(n*n*n);\n    auto solve=[&](auto&& self,std::size_t\
    \ l,std::size_t r,std::size_t carry)->std::size_t{\n        if(l==r)return 0;\n\
    \        while(r>l+1&&s[r-1]==s[r-2]){--r;++carry;}\n        auto& v=memo[(l*n+(r-1))*n+carry];if(v)return\
    \ v;\n        auto group=carry+1;v=self(self,l,r-1,0)+group*group;\n        for(auto\
    \ j=l;j+1<r;++j)if(s[j]==s[r-1])v=std::max(v,self(self,j+1,r-1,0)+self(self,l,j+1,group));\n\
    \        return v;\n    };return solve(solve,0,n,0);\n}\n// Positive digit runs\
    \ have length <=3 and may be split into several decimal lengths;\n// each length\
    \ represents that many arbitrary lowercase letters.\ninline bool abbreviated_words_intersect(std::string_view\
    \ p,std::string_view q,std::size_t visit_limit=2'000'000){\n    auto digit=[](char\
    \ c){return c>='1'&&c<='9';};\n    auto validate=[&](std::string_view s){unsigned\
    \ k=0;for(char c:s)if(digit(c)){if(++k>3)throw std::invalid_argument(\"digit run\
    \ longer than three\");}\n        else{if(c<'a'||c>'z')throw std::invalid_argument(\"\
    invalid abbreviation\");k=0;}};\n    validate(p);validate(q);const auto n=p.size(),m=q.size(),max=std::numeric_limits<std::size_t>::max();\n\
    \    if(n==max||m==max||n+1>visit_limit/(m+1))throw std::length_error(\"abbreviation\
    \ table limit\");\n    std::vector<std::set<int>> states((n+1)*(m+1));states[0].insert(0);std::size_t\
    \ visits=1;\n    auto add=[&](std::size_t i,std::size_t j,int d){if(states[i*(m+1)+j].insert(d).second\
    \ && ++visits>visit_limit)throw std::length_error(\"abbreviation state limit\"\
    );};\n    for(std::size_t i=0;i<=n;++i)for(std::size_t j=0;j<=m;++j)for(auto d:states[i*(m+1)+j]){\n\
    \        if(d<=0&&i<n&&digit(p[i])){int x=0;for(auto h=i;h<n&&digit(p[h]);++h){x=x*10+(p[h]-'0');add(h+1,j,d+x);}}\n\
    \        if(d>=0&&j<m&&digit(q[j])){int x=0;for(auto h=j;h<m&&digit(q[h]);++h){x=x*10+(q[h]-'0');add(i,h+1,d-x);}}\n\
    \        if(d<0&&i<n&&!digit(p[i]))add(i+1,j,d+1);\n        if(d>0&&j<m&&!digit(q[j]))add(i,j+1,d-1);\n\
    \        if(d==0&&i<n&&j<m&&!digit(p[i])&&p[i]==q[j])add(i+1,j+1,0);\n    }\n\
    \    return states.back().count(0)!=0;\n}\n// At every generation A->BC, B->CA,\
    \ C->AB simultaneously. Query without expansion.\nclass TernaryExpansionWord {\n\
    \    std::string base_;\npublic:\n    explicit TernaryExpansionWord(std::string_view\
    \ p):base_(p){\n        if(p.find_first_not_of(\"ABC\")!=p.npos)throw std::invalid_argument(\"\
    not an ABC word\");\n    }\n    std::optional<char> at(std::uint64_t t,std::uint64_t\
    \ i) const {\n        const auto parent=t>=64?0:i>>t;if(parent>=base_.size())return\
    \ std::nullopt;\n        auto bits=t>=64?i:i&((std::uint64_t(1)<<t)-1);\n    \
    \    unsigned delta=unsigned(t%3)+std::popcount(bits);\n        return char('A'+(base_[std::size_t(parent)]-'A'+delta)%3);\n\
    \    }\n};\n// Insert a full copy of literal W at any current boundary, starting\
    \ from empty.\n// Exact even when W overlaps with itself (a leftmost greedy erase\
    \ is NOT assumed).\ninline bool nested_literal_insertions(std::string_view s,std::string_view\
    \ w,std::size_t max_n=150){\n    if(w.empty())throw std::invalid_argument(\"empty\
    \ inserted word\");\n    const auto n=s.size(),m=w.size();if(!n)return true;if(n%m)return\
    \ false;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    literal insertion length\");\n    if(m==1)return s.find_first_not_of(w)==s.npos;\n\
    \    if((n+1)>std::numeric_limits<std::size_t>::max()/(n+1)/m)throw std::length_error(\"\
    literal insertion table\");\n    const auto width=n+1;std::vector<char> t(m*width*width);\n\
    \    auto id=[&](std::size_t j,std::size_t l,std::size_t r){return (j*width+l)*width+r;};\n\
    \    auto g=[&](std::size_t l,std::size_t r){return l==r||t[id(0,l,r)];};\n  \
    \  for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){const\
    \ auto r=l+len;\n        const auto j=(m-(len%m))%m;\n        if(s[l]!=w[j])continue;\n\
    \        if(j+1==m){t[id(j,l,r)]=g(l+1,r);continue;}\n        for(auto u=l+1;u<r;u+=m)if(g(l+1,u)&&t[id(j+1,u,r)]){t[id(j,l,r)]=true;break;}\n\
    \    }\n    return g(0,n);\n}\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_04.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(const S&a,const S&b){Z j=0;for(auto c:b)if(j<a.size()&&a[j]==c)++j;return\
    \ j==a.size();}\nstd::optional<Z> opt(Z x){return x==999?std::nullopt:std::optional<Z>{x};}\n\
    int main(){\n Z checks=0;auto bin=words(5,\"ab\");\n for(auto&p:bin)for(auto&q:bin){\n\
    \    for(int first=-1;first<=1;++first){\n        Z best=q.empty()?0:999;\n  \
    \      auto dfs=[&](auto&& self,int i,Z j,int dir,Z change)->void{\n         \
    \   if(j==q.size()){best=std::min(best,change);return;}\n            for(int v:{-1,1}){int\
    \ k=i+v;if(k<0 || k>=int(p.size()) || (j==1&&first&&first!=v) || p[k]!=q[j])continue;self(self,k,j+1,v,change+(dir&&v!=dir));}\n\
    \        };\n        if(!q.empty())for(int i=0;i<int(p.size());i++)if(p[i]==q[0])dfs(dfs,i,1,0,0);\n\
    \        assert(spelling_walk_turns(p,q,first)==opt(best));++checks;\n    }\n\
    \    Z min_dial=999;auto dial=[&](auto&& self,Z i,Z j,Z cost)->void{\n       \
    \ if(j==q.size()){min_dial=std::min(min_dial,cost);return;}\n        for(Z t=0;t<p.size();t++)if(p[t]==q[j]){auto\
    \ d=std::max(t,i)-std::min(t,i);self(self,t,j+1,cost+std::min(d,p.size()-d)+1);}\n\
    \    };dial(dial,0,0,0);assert(ring_dial_spelling(p,q)==opt(min_dial));++checks;\n\
    \    S rev(p.rbegin(),p.rend());std::vector<Z>d(q.size()+1,999);d[0]=0;\n    for(Z\
    \ i=0;i<q.size();i++)for(Z j=i+1;j<=q.size();j++){S t=q.substr(i,j-i);if(sub(t,p)||sub(t,rev))d[j]=std::min(d[j],d[i]+1);}\n\
    \    auto w=bidirectional_spelling_passes(p,q);assert(bool(w)==(d.back()!=999));if(w){assert(w->size()==d.back());Z\
    \ l=0;for(auto pass:*w){assert(l<pass.end&&sub(q.substr(l,pass.end-l),pass.backwards?rev:p));l=pass.end;}assert(l==q.size());}++checks;\n\
    \ }\n const std::array<std::string_view,6> all{\"a\",\"b\",\"aa\",\"bb\",\"ab\"\
    ,\"bbb\"};\n for(unsigned m=0;m<64;m++){std::vector<std::string_view> stickers;for(unsigned\
    \ i=0;i<6;i++)if(m>>i&1)stickers.push_back(all[i]);\n    for(auto&q:bin){Z a=std::count(q.begin(),q.end(),'a'),b=q.size()-a;std::map<std::pair<Z,Z>,Z>d{{{0,0},0}};std::queue<std::pair<Z,Z>>todo;todo.push({0,0});\n\
    \       while(!todo.empty()){auto u=todo.front();todo.pop();for(auto s:stickers){Z\
    \ x=std::count(s.begin(),s.end(),'a');std::pair<Z,Z> v{std::min(a,u.first+x),std::min(b,u.second+s.size()-x)};if(d.emplace(v,d.at(u)+1).second)todo.push(v);}}\n\
    \       auto w=sticker_spelling(stickers,q);auto it=d.find({a,b});assert(bool(w)==(it!=d.end()));if(w){assert(w->size()==it->second);S\
    \ t;for(auto i:*w)t+=stickers.at(i);assert(Z(std::count(t.begin(),t.end(),'a'))>=a&&Z(std::count(t.begin(),t.end(),'b'))>=b);}++checks;\n\
    \    }\n }\n for(auto&q:words(5,\"AFG\"))for(unsigned width=1;width<=9;width++){\n\
    \   Z best=999;for(unsigned mask=0;mask<(1u<<q.size());++mask){int pos[2]={-1,-1};Z\
    \ sum=0;for(Z j=0;j<q.size();++j){int& u=pos[(mask>>j)&1];int v=q[j]-'A';if(u>=0)sum+=std::abs(u/int(width)-v/int(width))+std::abs(u%int(width)-v%int(width));u=v;}best=std::min(best,sum);}\n\
    \   assert(two_finger_spelling(q,width)==best);++checks;\n }\n auto rle=[](S s){Z\
    \ len=0;for(Z i=0;i<s.size();){Z j=i+1;while(j<s.size()&&s[j]==s[i])++j;len+=1+(j-i>1?std::to_string(j-i).size():0);i=j;}return\
    \ len;};\n for(auto&s:words(8,\"ab\")){for(Z k=0;k<=s.size();++k){Z best=s.size();for(unsigned\
    \ mask=0;mask<(1u<<s.size());++mask){S t;for(Z i=0;i<s.size();i++)if(mask>>i&1)t+=s[i];if(s.size()-t.size()<=k)best=std::min(best,rle(t));}assert(shortest_rle_after_deletions(s,k)==best);++checks;}}\n\
    \ assert(shortest_rle_after_deletions(S(10,'a'),1)==2&&shortest_rle_after_deletions(S(100,'a'),1)==3);\n\
    \ std::map<S,Z> memo;auto boxes=[&](auto&& self,const S& s)->Z{if(auto it=memo.find(s);it!=memo.end())return\
    \ it->second;Z best=0;\n    for(Z l=0;l<s.size();l++)for(Z r=l;r<s.size()&&s[r]==s[l];r++){auto\
    \ len=r+1-l;best=std::max(best,len*len+self(self,s.substr(0,l)+s.substr(r+1)));}\n\
    \    return memo[s]=best;};\n for(auto&s:words(7,\"abc\")){assert(square_run_removal_score(s)==boxes(boxes,s));++checks;}\n\
    \ auto expansions=[](const S&s){std::set<S>out;auto go=[&](auto&& self,Z i,S t)->void{\n\
    \      if(i==s.size()){out.insert(t);return;}\n      if(s[i]=='a'||s[i]=='b'){self(self,i+1,t+s[i]);return;}\n\
    \      int num=0;for(Z j=i;j<s.size()&&s[j]>='1'&&s[j]<='2';++j){num=num*10+s[j]-'0';self(self,j+1,t+S(num,'?'));}\n\
    \    };go(go,0,\"\");return out;};\n std::map<S,std::set<S>> ex;for(auto&s:words(3,\"\
    ab12\"))ex.emplace(s,expansions(s));\n for(auto& [a,x]:ex)for(auto& [b,y]:ex){bool\
    \ ok=false;for(auto& u:x)for(auto& v:y)if(u.size()==v.size()){\n      bool match=true;for(Z\
    \ i=0;i<u.size();++i)if(u[i]!='?'&&v[i]!='?'&&u[i]!=v[i])match=false;\n      ok=ok||match;\n\
    \    }assert(abbreviated_words_intersect(a,b)==ok);++checks;}\n for(auto&s:words(3,\"\
    ABC\")){TernaryExpansionWord op(s);auto brute=s;for(unsigned t=0;t<=6;t++){\n\
    \    for(Z i=0;i<brute.size();++i){assert(op.at(t,i)==brute[i]);++checks;}assert(!op.at(t,brute.size()));\n\
    \    S next;for(char c:brute){next.push_back('A'+(c-'A'+1)%3);next.push_back('A'+(c-'A'+2)%3);}brute=next;\n\
    \ }}\n assert(TernaryExpansionWord(\"A\").at(UINT64_MAX,UINT64_MAX)=='B');\n for(auto&w:words(3,\"\
    ab\"))if(!w.empty()){\n   std::set<S>seen{\"\"};std::queue<S>todo;todo.push(\"\
    \");while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()+w.size()>8)continue;for(Z\
    \ i=0;i<=s.size();++i){auto t=s.substr(0,i)+w+s.substr(i);if(seen.insert(t).second)todo.push(t);}}\n\
    \   for(auto&s:words(8,\"ab\")){assert(nested_literal_insertions(s,w)==bool(seen.count(s)));++checks;}\n\
    \ }\n bool fail=false;try{(void)abbreviated_words_intersect(\"1111\",\"a\");}catch(const\
    \ std::invalid_argument&){fail=true;}assert(fail);\n fail=false;try{(void)nested_literal_insertions(\"\
    abab\",\"ab\",2);}catch(const std::length_error&){fail=true;}assert(fail);\n assert(!two_finger_spelling(\"\
    abc\"));assert(!ring_dial_spelling(\"\",\"a\"));assert(ring_dial_spelling(\"abc\"\
    ,\"\")==0);\n std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/KeyboardSpellingOperations.hpp\"\n#include \"\
    ../daily/string/LiteralExpansionOperations.hpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <map>\n#include <queue>\nusing namespace eez::daily;\n\
    using S=std::string;using Z=std::size_t;using VS=std::vector<S>;\nVS words(unsigned\
    \ hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(const S&a,const S&b){Z j=0;for(auto c:b)if(j<a.size()&&a[j]==c)++j;return\
    \ j==a.size();}\nstd::optional<Z> opt(Z x){return x==999?std::nullopt:std::optional<Z>{x};}\n\
    int main(){\n Z checks=0;auto bin=words(5,\"ab\");\n for(auto&p:bin)for(auto&q:bin){\n\
    \    for(int first=-1;first<=1;++first){\n        Z best=q.empty()?0:999;\n  \
    \      auto dfs=[&](auto&& self,int i,Z j,int dir,Z change)->void{\n         \
    \   if(j==q.size()){best=std::min(best,change);return;}\n            for(int v:{-1,1}){int\
    \ k=i+v;if(k<0 || k>=int(p.size()) || (j==1&&first&&first!=v) || p[k]!=q[j])continue;self(self,k,j+1,v,change+(dir&&v!=dir));}\n\
    \        };\n        if(!q.empty())for(int i=0;i<int(p.size());i++)if(p[i]==q[0])dfs(dfs,i,1,0,0);\n\
    \        assert(spelling_walk_turns(p,q,first)==opt(best));++checks;\n    }\n\
    \    Z min_dial=999;auto dial=[&](auto&& self,Z i,Z j,Z cost)->void{\n       \
    \ if(j==q.size()){min_dial=std::min(min_dial,cost);return;}\n        for(Z t=0;t<p.size();t++)if(p[t]==q[j]){auto\
    \ d=std::max(t,i)-std::min(t,i);self(self,t,j+1,cost+std::min(d,p.size()-d)+1);}\n\
    \    };dial(dial,0,0,0);assert(ring_dial_spelling(p,q)==opt(min_dial));++checks;\n\
    \    S rev(p.rbegin(),p.rend());std::vector<Z>d(q.size()+1,999);d[0]=0;\n    for(Z\
    \ i=0;i<q.size();i++)for(Z j=i+1;j<=q.size();j++){S t=q.substr(i,j-i);if(sub(t,p)||sub(t,rev))d[j]=std::min(d[j],d[i]+1);}\n\
    \    auto w=bidirectional_spelling_passes(p,q);assert(bool(w)==(d.back()!=999));if(w){assert(w->size()==d.back());Z\
    \ l=0;for(auto pass:*w){assert(l<pass.end&&sub(q.substr(l,pass.end-l),pass.backwards?rev:p));l=pass.end;}assert(l==q.size());}++checks;\n\
    \ }\n const std::array<std::string_view,6> all{\"a\",\"b\",\"aa\",\"bb\",\"ab\"\
    ,\"bbb\"};\n for(unsigned m=0;m<64;m++){std::vector<std::string_view> stickers;for(unsigned\
    \ i=0;i<6;i++)if(m>>i&1)stickers.push_back(all[i]);\n    for(auto&q:bin){Z a=std::count(q.begin(),q.end(),'a'),b=q.size()-a;std::map<std::pair<Z,Z>,Z>d{{{0,0},0}};std::queue<std::pair<Z,Z>>todo;todo.push({0,0});\n\
    \       while(!todo.empty()){auto u=todo.front();todo.pop();for(auto s:stickers){Z\
    \ x=std::count(s.begin(),s.end(),'a');std::pair<Z,Z> v{std::min(a,u.first+x),std::min(b,u.second+s.size()-x)};if(d.emplace(v,d.at(u)+1).second)todo.push(v);}}\n\
    \       auto w=sticker_spelling(stickers,q);auto it=d.find({a,b});assert(bool(w)==(it!=d.end()));if(w){assert(w->size()==it->second);S\
    \ t;for(auto i:*w)t+=stickers.at(i);assert(Z(std::count(t.begin(),t.end(),'a'))>=a&&Z(std::count(t.begin(),t.end(),'b'))>=b);}++checks;\n\
    \    }\n }\n for(auto&q:words(5,\"AFG\"))for(unsigned width=1;width<=9;width++){\n\
    \   Z best=999;for(unsigned mask=0;mask<(1u<<q.size());++mask){int pos[2]={-1,-1};Z\
    \ sum=0;for(Z j=0;j<q.size();++j){int& u=pos[(mask>>j)&1];int v=q[j]-'A';if(u>=0)sum+=std::abs(u/int(width)-v/int(width))+std::abs(u%int(width)-v%int(width));u=v;}best=std::min(best,sum);}\n\
    \   assert(two_finger_spelling(q,width)==best);++checks;\n }\n auto rle=[](S s){Z\
    \ len=0;for(Z i=0;i<s.size();){Z j=i+1;while(j<s.size()&&s[j]==s[i])++j;len+=1+(j-i>1?std::to_string(j-i).size():0);i=j;}return\
    \ len;};\n for(auto&s:words(8,\"ab\")){for(Z k=0;k<=s.size();++k){Z best=s.size();for(unsigned\
    \ mask=0;mask<(1u<<s.size());++mask){S t;for(Z i=0;i<s.size();i++)if(mask>>i&1)t+=s[i];if(s.size()-t.size()<=k)best=std::min(best,rle(t));}assert(shortest_rle_after_deletions(s,k)==best);++checks;}}\n\
    \ assert(shortest_rle_after_deletions(S(10,'a'),1)==2&&shortest_rle_after_deletions(S(100,'a'),1)==3);\n\
    \ std::map<S,Z> memo;auto boxes=[&](auto&& self,const S& s)->Z{if(auto it=memo.find(s);it!=memo.end())return\
    \ it->second;Z best=0;\n    for(Z l=0;l<s.size();l++)for(Z r=l;r<s.size()&&s[r]==s[l];r++){auto\
    \ len=r+1-l;best=std::max(best,len*len+self(self,s.substr(0,l)+s.substr(r+1)));}\n\
    \    return memo[s]=best;};\n for(auto&s:words(7,\"abc\")){assert(square_run_removal_score(s)==boxes(boxes,s));++checks;}\n\
    \ auto expansions=[](const S&s){std::set<S>out;auto go=[&](auto&& self,Z i,S t)->void{\n\
    \      if(i==s.size()){out.insert(t);return;}\n      if(s[i]=='a'||s[i]=='b'){self(self,i+1,t+s[i]);return;}\n\
    \      int num=0;for(Z j=i;j<s.size()&&s[j]>='1'&&s[j]<='2';++j){num=num*10+s[j]-'0';self(self,j+1,t+S(num,'?'));}\n\
    \    };go(go,0,\"\");return out;};\n std::map<S,std::set<S>> ex;for(auto&s:words(3,\"\
    ab12\"))ex.emplace(s,expansions(s));\n for(auto& [a,x]:ex)for(auto& [b,y]:ex){bool\
    \ ok=false;for(auto& u:x)for(auto& v:y)if(u.size()==v.size()){\n      bool match=true;for(Z\
    \ i=0;i<u.size();++i)if(u[i]!='?'&&v[i]!='?'&&u[i]!=v[i])match=false;\n      ok=ok||match;\n\
    \    }assert(abbreviated_words_intersect(a,b)==ok);++checks;}\n for(auto&s:words(3,\"\
    ABC\")){TernaryExpansionWord op(s);auto brute=s;for(unsigned t=0;t<=6;t++){\n\
    \    for(Z i=0;i<brute.size();++i){assert(op.at(t,i)==brute[i]);++checks;}assert(!op.at(t,brute.size()));\n\
    \    S next;for(char c:brute){next.push_back('A'+(c-'A'+1)%3);next.push_back('A'+(c-'A'+2)%3);}brute=next;\n\
    \ }}\n assert(TernaryExpansionWord(\"A\").at(UINT64_MAX,UINT64_MAX)=='B');\n for(auto&w:words(3,\"\
    ab\"))if(!w.empty()){\n   std::set<S>seen{\"\"};std::queue<S>todo;todo.push(\"\
    \");while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()+w.size()>8)continue;for(Z\
    \ i=0;i<=s.size();++i){auto t=s.substr(0,i)+w+s.substr(i);if(seen.insert(t).second)todo.push(t);}}\n\
    \   for(auto&s:words(8,\"ab\")){assert(nested_literal_insertions(s,w)==bool(seen.count(s)));++checks;}\n\
    \ }\n bool fail=false;try{(void)abbreviated_words_intersect(\"1111\",\"a\");}catch(const\
    \ std::invalid_argument&){fail=true;}assert(fail);\n fail=false;try{(void)nested_literal_insertions(\"\
    abab\",\"ab\",2);}catch(const std::length_error&){fail=true;}assert(fail);\n assert(!two_finger_spelling(\"\
    abc\"));assert(!ring_dial_spelling(\"\",\"a\"));assert(ring_dial_spelling(\"abc\"\
    ,\"\")==0);\n std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/KeyboardSpellingOperations.hpp
  - daily/string/LiteralExpansionOperations.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_04.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_04.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_04.cpp
- /library/tests/fixed_string_operations_04.cpp.html
title: tests/fixed_string_operations_04.cpp
---
