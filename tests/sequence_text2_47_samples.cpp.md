---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/string/WordCorpusCountsAndLayouts.hpp
    title: "\u6587\u5B57\u5217\u96C6\u5408\u306E\u5206\u5272\u30FB\u6587\u5B57\u5236\
      \u7D04\u306E\u6570\u3048\u4E0A\u3052\u30FB\u6574\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordCorpusCountsAndLayouts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordCorpusCountsAndLayouts.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"\
    daily/string/WordCorpusCountsAndLayouts.hpp\"\n#include <array>\n#include <bit>\n\
    #include <cstdint>\n#line 9 \"daily/string/WordCorpusCountsAndLayouts.hpp\"\n\
    #include <map>\n#include <optional>\n#line 12 \"daily/string/WordCorpusCountsAndLayouts.hpp\"\
    \n#include <set>\n#include <sstream>\n#line 15 \"daily/string/WordCorpusCountsAndLayouts.hpp\"\
    \n#include <string>\n#include <string_view>\n#line 18 \"daily/string/WordCorpusCountsAndLayouts.hpp\"\
    \nnamespace eez::daily {\ninline std::vector<unsigned> sum_letter_monomials_over_dictionary_phrases(const\
    \ std::vector<std::string>& dict,const std::vector<std::string>& terms,unsigned\
    \ k){\n    constexpr unsigned mod=10009;std::vector<std::array<unsigned,26>>freq(dict.size());for(std::size_t\
    \ i=0;i<dict.size();++i)for(char c:dict[i]){if(c<'a'||c>'z')throw std::invalid_argument(\"\
    dictionary letter\");auto& v=freq[i][c-'a'];v=(v+1)%mod;}\n    std::vector<unsigned>\
    \ out(k);for(const auto&t:terms){if(t.size()>10||t.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=std::string::npos)throw std::invalid_argument(\"monomial\");\n        unsigned\
    \ top=1u<<t.size();std::vector<unsigned> sums(top),dp(top),next(top),one(top);dp[0]=1;\n\
    \        for(const auto&f:freq){one[0]=1;for(unsigned s=1;s<top;++s){auto l=std::countr_zero(s);one[s]=one[s&(s-1)]*f[t[l]-'a']%mod;}for(unsigned\
    \ s=0;s<top;++s)sums[s]=(sums[s]+one[s])%mod;}\n        for(unsigned j=0;j<k;++j){for(unsigned\
    \ s=0;s<top;++s){unsigned val=0;for(unsigned x=s;;x=(x-1)&s){val=(val+dp[s^x]*sums[x])%mod;if(!x)break;}next[s]=val;}dp.swap(next);out[j]=(out[j]+dp.back())%mod;}\n\
    \    }return out;\n}\ninline std::size_t minimum_shared_bilingual_vocabulary(const\
    \ std::vector<std::vector<std::string>>& sentences){\n    if(sentences.size()<2)throw\
    \ std::invalid_argument(\"two anchor sentences required\");\n    std::map<std::string,std::size_t>\
    \ ids;for(const auto&s:sentences)for(const auto&w:s)ids.emplace(w,ids.size());\n\
    \    auto v=ids.size(),n=sentences.size();if(n>std::size_t(std::numeric_limits<int>::max())||v>(std::size_t(std::numeric_limits<int>::max())-n)/2)throw\
    \ std::length_error(\"flow size\");\n    MaxFlow flow(int(n+2*v));auto inf=static_cast<long\
    \ long>(v+1);\n    for(std::size_t j=0;j<v;++j)flow.add_edge(int(n+2*j),int(n+2*j+1),1);\n\
    \    for(std::size_t i=0;i<n;++i){for(const auto&w:sentences[i]){auto j=ids.at(w);flow.add_edge(int(i),int(n+2*j),inf);flow.add_edge(int(n+2*j+1),int(i),inf);}}\n\
    \    return std::size_t(flow.flow(0,1));\n}\ninline std::vector<bool> dictionary_hits_with_scrambled_interiors(std::string_view\
    \ s,const std::vector<std::string>& words){\n    auto valid=[](std::string_view\
    \ a){return a.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")==a.npos;};\n \
    \   if(!valid(s))throw std::invalid_argument(\"text alphabet\");\n    using Key=std::array<std::size_t,28>;using\
    \ Bucket=std::map<Key,std::vector<std::size_t>>;\n    std::map<std::size_t,Bucket>\
    \ by;std::vector<bool> out(words.size());\n    for(std::size_t i=0;i<words.size();++i){const\
    \ auto&w=words[i];if(!valid(w)||w.empty())throw std::invalid_argument(\"dictionary\
    \ entry\");if(w.size()>s.size())continue;Key key{};for(char c:w)++key[c-'a'];key[26]=w.front()-'a';key[27]=w.back()-'a';by[w.size()][key].push_back(i);}\n\
    \    for(auto&[n,bucket]:by){Key key{};for(std::size_t j=0;j<s.size();++j){++key[s[j]-'a'];if(j>=n)--key[s[j-n]-'a'];if(j+1<n)continue;key[26]=s[j+1-n]-'a';key[27]=s[j]-'a';auto\
    \ it=bucket.find(key);if(it!=bucket.end()){for(auto i:it->second)out[i]=true;bucket.erase(it);if(bucket.empty())break;}}}return\
    \ out;\n}\nstruct ShortRangeBitCount { std::size_t l,r;unsigned ones; };\ninline\
    \ std::optional<std::string> unrank_bit_word_with_short_range_counts(std::size_t\
    \ n,const std::vector<ShortRangeBitCount>& rules,std::uint64_t rank){\n    if(!rank)throw\
    \ std::invalid_argument(\"rank starts at one\");\n    unsigned w=1;std::vector<std::vector<std::pair<unsigned,unsigned>>>\
    \ ends(n+1);\n    for(auto [l,r,c]:rules){if(l>=r||r>n||r-l>16)throw std::invalid_argument(\"\
    range must have 1..16 bits\");if(c>r-l)return std::nullopt;w=std::max(w,unsigned(r-l));ends[r].emplace_back((1u<<(r-l))-1,c);}\n\
    \    unsigned states=1u<<(w-1),mask=states-1;std::vector<std::vector<std::uint64_t>>dp(n+1,std::vector<std::uint64_t>(states));std::fill(dp.back().begin(),dp.back().end(),1);\n\
    \    auto get=[&](std::size_t i,unsigned old,unsigned b){auto ns=(old<<1)|b;for(auto\
    \ [m,c]:ends[i+1])if(unsigned(std::popcount(ns&m))!=c)return std::uint64_t(0);return\
    \ dp[i+1][ns&mask];};\n    for(std::size_t i=n;i-->0;){for(unsigned h=0;h<states;++h){auto\
    \ a=get(i,h,0),b=get(i,h,1);dp[i][h]=a>=rank-b?rank:a+b;}}\n    if(dp[0][0]<rank)return\
    \ std::nullopt;\n    unsigned h=0;std::string out;for(std::size_t i=0;i<n;++i){auto\
    \ a=get(i,h,0);unsigned b=rank>a;if(b)rank-=a;out+=char('0'+b);h=(2*h+b)&mask;}return\
    \ out;\n}\ninline unsigned expected_palindromes_after_random_erasures(std::string_view\
    \ s){\n    constexpr std::int64_t mod=1000000007;std::size_t n=s.size();if(n==0)return\
    \ 0;if(n>=std::size_t(mod)||n>2500)throw std::length_error(\"cubic DP limit 2500\"\
    );\n    std::vector<std::int64_t>fac(n+1,1);for(std::size_t i=1;i<=n;++i)fac[i]=fac[i-1]*std::int64_t(i)%mod;\n\
    \    auto pow=[](std::int64_t x,std::int64_t e){std::int64_t r=1;while(e){if(e&1)r=r*x%mod;x=x*x%mod;e>>=1;}return\
    \ r;};\n    auto invf=pow(fac[n],mod-2);std::int64_t ans=1;\n    using V=std::vector<int>;std::size_t\
    \ sz=n+1;std::vector<V> prev2(sz,V(sz,1)),prev1(sz,V(sz)),cur(sz,V(sz));\n   \
    \ for(std::size_t l=0;l<n;++l)for(std::size_t r=l+1;r<=n;++r)prev1[l][r]=int(r-l);\n\
    \    if(n>1)++ans;\n    for(std::size_t k=2;k<n;++k){for(std::size_t l=n;l-->0;){for(std::size_t\
    \ r=l;r<=n;++r){if(r-l<k){cur[l][r]=0;continue;}auto count=std::int64_t(cur[l+1][r])+cur[l][r-1]-cur[l+1][r-1]+(s[l]==s[r-1]?prev2[l+1][r-1]:0);cur[l][r]=int((count+mod)%mod);}}ans=(ans+cur[0][n]*fac[k]%mod*fac[n-k]%mod*invf)%mod;prev2.swap(prev1);prev1.swap(cur);}return\
    \ unsigned(ans);\n}\ntemplate<class Emit> inline void enumerate_word_stack_transcriptions(std::string_view\
    \ source,std::string_view target,Emit emit){\n    if(source.size()!=target.size())return;\n\
    \    struct Frame { std::size_t i,j;unsigned phase;char restore; };\n    std::vector<Frame>\
    \ f{{0,0,0,0}};std::string st,steps;while(!f.empty()){auto&v=f.back();if(v.j==target.size()){emit(std::string_view(steps));v.phase=2;}\n\
    \        if(v.phase==0){++v.phase;if(v.i<source.size()){auto i=v.i,j=v.j;st+=source[i];steps+='i';f.push_back({i+1,j,0,0});continue;}}\n\
    \        if(v.phase==1){++v.phase;if(!st.empty()&&st.back()==target[v.j]){auto\
    \ i=v.i,j=v.j;char c=st.back();st.pop_back();steps+='o';f.push_back({i,j+1,0,c});continue;}}\n\
    \        auto c=v.restore;f.pop_back();if(!steps.empty()){if(steps.back()=='i')st.pop_back();else\
    \ st+=c;steps.pop_back();}\n    }\n}\ninline std::vector<std::string> align_ragged_word_columns(const\
    \ std::vector<std::string>& lines){\n    std::vector<std::size_t> widths;std::vector<std::vector<std::string>>\
    \ rows;for(auto&s:lines){std::istringstream in(s);rows.emplace_back();std::string\
    \ word;while(in>>word){auto j=rows.back().size();if(j==widths.size())widths.push_back(0);widths[j]=std::max(widths[j],word.size());rows.back().push_back(std::move(word));}}\n\
    \    std::vector<std::string> out;for(const auto&r:rows){std::string line;for(std::size_t\
    \ i=0;i<r.size();++i){line+=r[i];if(i+1<r.size())line.append(widths[i]+1-r[i].size(),'\
    \ ');}out.push_back(std::move(line));}return out;\n}\ninline std::string reverse_level_order_of_postfix_tree(std::string_view\
    \ s){\n    std::vector<std::pair<int,int>> child;std::vector<int>stack;if(s.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"tree\");\n    for(char c:s){std::pair<int,int> v{-1,-1};if(c>='A'&&c<='Z'){if(stack.size()<2)throw\
    \ std::invalid_argument(\"postfix tree\");v.second=stack.back();stack.pop_back();v.first=stack.back();stack.pop_back();}else\
    \ if(c<'a'||c>'z')throw std::invalid_argument(\"tree symbol\");stack.push_back(int(child.size()));child.push_back(v);}\n\
    \    if(stack.size()!=1)throw std::invalid_argument(\"incomplete tree\");\n  \
    \  std::queue<int> q;q.push(stack.back());std::string r;while(!q.empty()){auto\
    \ u=q.front();q.pop();r+=s[u];if(child[u].first>=0){q.push(child[u].first);q.push(child[u].second);}}std::reverse(r.begin(),r.end());return\
    \ r;\n}\ninline std::vector<std::size_t> most_keyword_rich_lines(const std::vector<std::string>&\
    \ keywords,const std::vector<std::string>& lines){\n    auto lower=[](char c){if(c>='A'&&c<='Z')return\
    \ char(c-'A'+'a');return c;};std::set<std::string> keys;for(auto w:keywords){for(char&c:w){c=lower(c);if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"keyword\");}if(w.empty())throw std::invalid_argument(\"\
    empty keyword\");keys.insert(std::move(w));}\n    std::size_t best=0;std::vector<std::size_t>\
    \ ids;for(std::size_t i=0;i<lines.size();++i){std::size_t score=0;std::string\
    \ w;auto commit=[&]{if(!w.empty()){score+=keys.contains(w);w.clear();}};for(char\
    \ c:lines[i]){c=lower(c);if(c>='a'&&c<='z')w+=c;else commit();}commit();if(score>best){best=score;ids.clear();}if(score==best)ids.push_back(i);}return\
    \ ids;\n}\ninline std::vector<std::string> sorted_column_major_directory(std::vector<std::string>\
    \ names,std::size_t width=60,std::size_t gap=2){\n    if(names.empty())return\
    \ {};\n    std::size_t w=0;for(auto&s:names){if(s.empty()||s.size()>width)throw\
    \ std::invalid_argument(\"name width\");w=std::max(w,s.size());}if(gap>std::numeric_limits<std::size_t>::max()-w)throw\
    \ std::length_error(\"gap\");std::sort(names.begin(),names.end());auto cols=std::min(names.size(),1+(width-w)/(w+gap));auto\
    \ rows=1+(names.size()-1)/cols;std::vector<std::string> out(rows);\n    for(std::size_t\
    \ i=0;i<names.size();++i){auto&r=out[i%rows];if(!r.empty())r.resize((i/rows)*(w+gap),'\
    \ ');r+=names[i];}return out;\n}\n}\n#line 2 \"tests/sequence_text2_47_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;using S=std::string;using V=std::vector<S>;\n\
    int main(int argc,char**argv){if(argc!=2)return 1;S id=argv[1],s,t;int n,k,m;auto\
    \ words=[](S a){std::istringstream q(a);V b;while(q>>a)b.push_back(a);return b;};\n\
    if(id==\"UVa732\"){while(std::cin>>s>>t){std::cout<<\"[\\n\";enumerate_word_stack_transcriptions(s,t,[](std::string_view\
    \ op){for(char c:op)std::cout<<c<<' ';std::cout<<'\\n';});std::cout<<\"]\\n\"\
    ;}return 0;}\nif(id==\"UVa1593\"){V w;while(std::getline(std::cin,s))w.push_back(s);for(auto&x:align_ragged_word_columns(w))std::cout<<x<<'\\\
    n';return 0;}\nif(id==\"UVa11234\"){std::cin>>n;while(n--){std::cin>>s;std::cout<<reverse_level_order_of_postfix_tree(s)<<'\\\
    n';}return 0;}\nif(id==\"UVa409\"){int i=0;while(std::cin>>n>>k){V keys(n),lines(k);for(auto&v:keys)std::cin>>v;std::getline(std::cin,s);for(auto&v:lines)std::getline(std::cin,v);std::cout<<\"\
    Excuse Set #\"<<++i<<'\\n';for(auto j:most_keyword_rich_lines(keys,lines))std::cout<<lines[j]<<'\\\
    n';std::cout<<'\\n';}return 0;}\nif(id==\"UVa400\"){while(std::cin>>n){V w(n);for(auto&x:w)std::cin>>x;std::cout<<S(60,'-')<<'\\\
    n';for(auto&x:sorted_column_major_directory(w))std::cout<<x<<'\\n';}return 0;}\n\
    int T;std::cin>>T;for(int i=1;i<=T;++i){std::cout<<\"Case #\"<<i<<\": \";\nif(id==\"\
    alphabetomials\"){std::cin>>s>>k>>n;V dict(n),terms;for(auto&x:dict)std::cin>>x;std::replace(s.begin(),s.end(),'+','\
    \ ');auto rs=sum_letter_monomials_over_dictionary_phrases(dict,words(s),k);for(auto\
    \ a:rs)std::cout<<a<<' ';}\nelse if(id==\"bilingual\"){std::cin>>n;std::getline(std::cin,s);std::vector<V>phrases;while(n--){std::getline(std::cin,s);phrases.push_back(words(s));}std::cout<<minimum_shared_bilingual_vocabulary(phrases);}\n\
    else if(id==\"scrambled_words\"){std::cin>>n;V items(n);for(auto&x:items)std::cin>>x;char\
    \ c,d;std::uint64_t a,b,h,mod;std::cin>>c>>d>>m>>a>>b>>h>>mod;std::uint64_t u=c,v=d;s=S(1,c)+d;for(int\
    \ j=2;j<m;++j){auto z=(a*v+b*u+h)%mod;u=v;v=z;s+=char('a'+z%26);}auto hit=dictionary_hits_with_scrambled_interiors(s,items);std::cout<<std::count(hit.begin(),hit.end(),true);}\n\
    else if(id==\"sherlock_and_the_bit_strings\"){std::uint64_t rank;std::cin>>n>>k>>rank;std::vector<ShortRangeBitCount>\
    \ cs(k);for(auto&r:cs){std::cin>>r.l>>r.r>>r.ones;--r.l;}std::cout<<unrank_bit_word_with_short_range_counts(n,cs,rank).value();}\n\
    else if(id==\"palindromic_deletions\"){std::cin>>n>>s;std::cout<<expected_palindromes_after_random_erasures(s);}\n\
    else {return 1;}std::cout<<'\\n';}}\n"
  code: '#include "../daily/string/WordCorpusCountsAndLayouts.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;using V=std::vector<S>;

    int main(int argc,char**argv){if(argc!=2)return 1;S id=argv[1],s,t;int n,k,m;auto
    words=[](S a){std::istringstream q(a);V b;while(q>>a)b.push_back(a);return b;};

    if(id=="UVa732"){while(std::cin>>s>>t){std::cout<<"[\n";enumerate_word_stack_transcriptions(s,t,[](std::string_view
    op){for(char c:op)std::cout<<c<<'' '';std::cout<<''\n'';});std::cout<<"]\n";}return
    0;}

    if(id=="UVa1593"){V w;while(std::getline(std::cin,s))w.push_back(s);for(auto&x:align_ragged_word_columns(w))std::cout<<x<<''\n'';return
    0;}

    if(id=="UVa11234"){std::cin>>n;while(n--){std::cin>>s;std::cout<<reverse_level_order_of_postfix_tree(s)<<''\n'';}return
    0;}

    if(id=="UVa409"){int i=0;while(std::cin>>n>>k){V keys(n),lines(k);for(auto&v:keys)std::cin>>v;std::getline(std::cin,s);for(auto&v:lines)std::getline(std::cin,v);std::cout<<"Excuse
    Set #"<<++i<<''\n'';for(auto j:most_keyword_rich_lines(keys,lines))std::cout<<lines[j]<<''\n'';std::cout<<''\n'';}return
    0;}

    if(id=="UVa400"){while(std::cin>>n){V w(n);for(auto&x:w)std::cin>>x;std::cout<<S(60,''-'')<<''\n'';for(auto&x:sorted_column_major_directory(w))std::cout<<x<<''\n'';}return
    0;}

    int T;std::cin>>T;for(int i=1;i<=T;++i){std::cout<<"Case #"<<i<<": ";

    if(id=="alphabetomials"){std::cin>>s>>k>>n;V dict(n),terms;for(auto&x:dict)std::cin>>x;std::replace(s.begin(),s.end(),''+'',''
    '');auto rs=sum_letter_monomials_over_dictionary_phrases(dict,words(s),k);for(auto
    a:rs)std::cout<<a<<'' '';}

    else if(id=="bilingual"){std::cin>>n;std::getline(std::cin,s);std::vector<V>phrases;while(n--){std::getline(std::cin,s);phrases.push_back(words(s));}std::cout<<minimum_shared_bilingual_vocabulary(phrases);}

    else if(id=="scrambled_words"){std::cin>>n;V items(n);for(auto&x:items)std::cin>>x;char
    c,d;std::uint64_t a,b,h,mod;std::cin>>c>>d>>m>>a>>b>>h>>mod;std::uint64_t u=c,v=d;s=S(1,c)+d;for(int
    j=2;j<m;++j){auto z=(a*v+b*u+h)%mod;u=v;v=z;s+=char(''a''+z%26);}auto hit=dictionary_hits_with_scrambled_interiors(s,items);std::cout<<std::count(hit.begin(),hit.end(),true);}

    else if(id=="sherlock_and_the_bit_strings"){std::uint64_t rank;std::cin>>n>>k>>rank;std::vector<ShortRangeBitCount>
    cs(k);for(auto&r:cs){std::cin>>r.l>>r.r>>r.ones;--r.l;}std::cout<<unrank_bit_word_with_short_range_counts(n,cs,rank).value();}

    else if(id=="palindromic_deletions"){std::cin>>n>>s;std::cout<<expected_palindromes_after_random_erasures(s);}

    else {return 1;}std::cout<<''\n'';}}

    '
  dependsOn:
  - daily/string/WordCorpusCountsAndLayouts.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/sequence_text2_47_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_47_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_47_samples.cpp
- /library/tests/sequence_text2_47_samples.cpp.html
title: tests/sequence_text2_47_samples.cpp
---
