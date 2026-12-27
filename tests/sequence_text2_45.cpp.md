---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BracketWalksAndLiteralAssembly.hpp
    title: "\u62EC\u5F27\u4E0A\u306E\u6B69\u884C\u30FB\u56DE\u8EE2\u4FEE\u5FA9\u3068\
      \u8907\u6570\u8A9E\u304B\u3089\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BracketWalksAndLiteralAssembly.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BracketWalksAndLiteralAssembly.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\nclass DynamicDyckWalkOnWord{\n    std::string\
    \ s_;std::set<std::size_t> same_;\n    void refresh(std::size_t i){if(i>=s_.size()||i+1==s_.size())return;if(s_[i]==s_[i+1])same_.insert(i);else\
    \ same_.erase(i);}\npublic:\n    explicit DynamicDyckWalkOnWord(std::string s):s_(std::move(s)){for(std::size_t\
    \ i=0;i<s_.size();++i){if(s_[i]!='('&&s_[i]!=')')throw std::invalid_argument(\"\
    expected brackets\");refresh(i);}}\n    bool possible()const{return !s_.empty()&&s_.size()%2==0&&s_.front()=='('&&s_.back()==')'&&(same_.empty()||(s_[*same_.begin()]=='('&&s_[*same_.rbegin()]==')'));}\n\
    \    bool flip(std::size_t i){if(i>=s_.size())throw std::out_of_range(\"bracket\"\
    );s_[i]=s_[i]=='('?')':'(';if(i)refresh(i-1);refresh(i);return possible();}\n\
    };\ninline std::int64_t sum_balancing_costs_by_rotations_or_insertions(std::string_view\
    \ s){\n    if(s.size()>1000000)throw std::length_error(\"exact sum length limit\"\
    );\n    int n=int(s.size()),h=0;std::vector<std::int64_t> freq(2*n+1);std::vector<std::pair<int,int>>\
    \ stack;\n    std::int64_t mins=0,tail=0;auto accept=[&](int v){++freq[v+n];int\
    \ count=1;while(!stack.empty()&&stack.back().first>=v){auto [u,k]=stack.back();stack.pop_back();tail-=std::int64_t(u)*k;count+=k;}stack.emplace_back(v,count);tail+=std::int64_t(v)*count;mins+=tail-v;};\n\
    \    accept(0);for(char c:s){if(c!='('&&c!=')')throw std::invalid_argument(\"\
    expected brackets\");h+=c=='('?1:-1;accept(h);}\n    std::int64_t maxima=0,less=0;for(int\
    \ v=-n;v<=n;++v){auto f=freq[v+n];maxima+=v*(less*f+f*(f-1)/2);less+=f;}return\
    \ maxima-mins;\n}\nstruct SourceWordPiece{std::size_t row,start,length;};\ninline\
    \ std::optional<std::vector<SourceWordPiece>> spell_by_multiword_factors_of_length_at_least_two(std::span<const\
    \ std::string> words,std::string_view target){\n    std::map<std::string_view,SourceWordPiece>\
    \ dict;for(std::size_t row=0;row<words.size();++row){std::string_view w=words[row];for(std::size_t\
    \ i=0;i<w.size();++i)for(unsigned k:{2,3})if(w.size()-i>=k)dict.try_emplace(w.substr(i,k),row,i,k);}\n\
    \    std::vector<std::optional<SourceWordPiece>> prev(target.size()+1);prev[0]=SourceWordPiece{};for(std::size_t\
    \ i=0;i<target.size();++i)if(prev[i]){\n        for(unsigned k:{2,3})if(target.size()-i>=k){auto\
    \ it=dict.find(target.substr(i,k));if(it!=dict.end())prev[i+k]=it->second;}\n\
    \    }\n    if(!prev.back())return {};\n    std::vector<SourceWordPiece> out;for(auto\
    \ i=target.size();i;){auto v=*prev[i];out.push_back(v);i-=v.length;}std::reverse(out.begin(),out.end());return\
    \ out;\n}\ninline std::optional<std::string> relabel_word_into_lexicographic_interval(std::string_view\
    \ s,std::string_view lo,std::string_view hi,int alphabet){\n    if(s.size()!=lo.size()||lo.size()!=hi.size()||alphabet<0||alphabet>26)throw\
    \ std::invalid_argument(\"invalid bounds\");\n    for(auto w:{s,lo,hi})for(char\
    \ c:w)if(c<'a'||c>='a'+alphabet)throw std::invalid_argument(\"letter outside alphabet\"\
    );\n    if(lo>hi)return {};\n    using A=std::array<int,26>;A map;map.fill(-1);std::array<bool,26>\
    \ used{};std::optional<A> pivot;bool exact=true;\n    for(std::size_t i=0;i<s.size();++i){int\
    \ c=s[i]-'a',v=lo[i]-'a';if(map[c]>=0){if(map[c]==v)continue;if(map[c]>v)pivot=map;exact=false;break;}\n\
    \        for(int d=v+1;d<alphabet;++d)if(!used[d]){pivot=map;(*pivot)[c]=d;break;}\n\
    \        if(used[v]){exact=false;break;}used[v]=true;map[c]=v;\n    }\n    if(!exact){if(!pivot)return\
    \ {};map=*pivot;}used.fill(false);for(auto v:map)if(v>=0)used[v]=true;int next=0;\n\
    \    auto fill=[&](int c){if(map[c]<0){while(used[next])++next;map[c]=next;used[next]=true;}};\n\
    \    std::string image;image.reserve(s.size());for(char c:s){fill(c-'a');image+=char('a'+map[c-'a']);}\n\
    \    if(image>hi)return {};\n    std::string key(alphabet,'a');for(int j=0;j<alphabet;++j){fill(j);key[j]=char('a'+map[j]);}return\
    \ key;\n}\nstruct EqualPairRepaintPlan{std::size_t length;std::vector<std::pair<std::size_t,char>>\
    \ steps;};\ninline EqualPairRepaintPlan shortest_by_equal_pair_repaint_merge(std::string_view\
    \ s,char final_letter='a'){\n    auto eq=std::adjacent_find(s.begin(),s.end());if(eq==s.end())return\
    \ {s.size(),{}};\n    auto i=std::size_t(eq-s.begin()),right=i+2;EqualPairRepaintPlan\
    \ out{1,{}};out.steps.reserve(s.size()-1);\n    for(;;){char c=i?s[i-1]:(right<s.size()?s[right]:final_letter);out.steps.emplace_back(i,c);if(i)--i;else\
    \ if(right<s.size())++right;else break;}return out;\n}\ninline std::string least_word_after_exact_reversals_or_mirror_appends(std::string_view\
    \ w,std::uint64_t moves){\n    if(!moves)return std::string(w);\n    std::string\
    \ s(w),r(w.rbegin(),w.rend());auto& base=moves%2?r:s;auto& other=moves%2?s:r;\n\
    \    auto candidate=other+base;return std::min(base,candidate);\n}\nstruct TypingInsertion{std::size_t\
    \ index;char letter;std::uint64_t score;};\ninline std::optional<TypingInsertion>\
    \ maximize_typing_transitions_by_one_insertion(std::string_view s,std::string_view\
    \ allowed=\"abcdefghijklmnopqrstuvwxyz\"){\n    if(allowed.empty())return {};\n\
    \    std::uint64_t base=s.empty()?0:2;for(std::size_t i=1;i<s.size();++i)base+=1+(s[i]!=s[i-1]);std::optional<TypingInsertion>\
    \ best;\n    for(std::size_t i=0;i<=s.size();++i){for(char c:allowed){int add;if(s.empty())add=2;else\
    \ if(i==0)add=1+(c!=s[0]);else if(i==s.size())add=1+(c!=s.back());else add=1+(c!=s[i-1])+(c!=s[i])-(s[i-1]!=s[i]);\n\
    \        auto val=base+std::uint64_t(add);if(!best||val>best->score)best=TypingInsertion{i,c,val};\n\
    \    }}\n    return best;\n}\nstruct NestedWordLevel{std::size_t words=0,longest=0;};\n\
    inline std::vector<NestedWordLevel> word_runs_by_parenthesis_depth(std::string_view\
    \ s){\n    std::vector<NestedWordLevel> prof(1);std::size_t d=0;auto letter=[](char\
    \ c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z');};for(std::size_t i=0;i<s.size();){\n\
    \        if(letter(s[i])){auto j=i+1;while(j<s.size()&&letter(s[j]))++j;++prof[d].words;prof[d].longest=std::max(prof[d].longest,j-i);i=j;continue;}\n\
    \        auto c=s[i++];if(c=='('){if(++d==prof.size())prof.emplace_back();}else\
    \ if(c==')'){if(!d)throw std::invalid_argument(\"extra closing parenthesis\");--d;}else\
    \ if(c!='_')throw std::invalid_argument(\"invalid separator\");\n    }if(d)throw\
    \ std::invalid_argument(\"unclosed parenthesis\");return prof;\n}\ninline std::int64_t\
    \ even_odd_factor_take_game_margin(std::string_view s){\n    auto value=[](char\
    \ c){if(c<'a'||c>'z')throw std::invalid_argument(\"expected lowercase\");return\
    \ c-'a'+1;};if(s.size()>std::uint64_t(std::numeric_limits<std::int64_t>::max())/26)throw\
    \ std::length_error(\"game score\");\n    std::int64_t total=0;for(auto c:s)total+=value(c);return\
    \ s.size()%2?total-2*std::min(value(s.front()),value(s.back())):total;\n}\ninline\
    \ std::optional<std::vector<std::size_t>> erase_chosen_letters_first_occurrences(std::string_view\
    \ s,std::string_view target){\n    std::array<std::size_t,256> left{},need{};for(unsigned\
    \ char c:s)++left[c];for(unsigned char c:target)++need[c];for(int c=0;c<256;++c){if(need[c]>left[c])return\
    \ {};left[c]-=need[c];}\n    std::vector<std::size_t> removed;std::size_t j=0;for(std::size_t\
    \ i=0;i<s.size();++i){auto c=static_cast<unsigned char>(s[i]);if(left[c]){--left[c];removed.push_back(i);}else\
    \ if(j==target.size()||s[i]!=target[j++])return {};}return removed;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"tests/sequence_text2_45.cpp\"\n#include <queue>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\nusing namespace eez::daily;using\
    \ Z=std::size_t;using S=std::string;static Z checks;\ntemplate<class F>static\
    \ void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static bool dyck(const S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return\
    \ false;}return !h;}\nstatic void brackets(){auto bfs_walk=[](const S&s){if(s.empty()||s.front()==')')return\
    \ false;int n=int(s.size()),cap=5*n+8;std::vector<std::vector<bool>>seen(n,std::vector<bool>(cap+1));std::queue<std::pair<int,int>>\
    \ q;q.emplace(0,1);seen[0][1]=true;while(!q.empty()){auto [i,h]=q.front();q.pop();if(i==n-1&&!h)return\
    \ true;for(int k:{i-1,i+1}){if(k<0||k>=n)continue;int nh=h+(s[k]=='('?1:-1);if(nh>=0&&nh<=cap&&!seen[k][nh]){seen[k][nh]=true;q.emplace(k,nh);}}}return\
    \ false;};\n    words(\"()\",9,[&](S s){DynamicDyckWalkOnWord ix(s);assert(ix.possible()==bfs_walk(s));++checks;for(Z\
    \ i=0;i<s.size();++i){s[i]=s[i]=='('?')':'(';assert(ix.flip(i)==bfs_walk(s));++checks;}});\n\
    \    std::map<S,int> cost;words(\"()\",6,[&](S s){std::set<S> seen{s};std::vector<S>\
    \ layer{s};int d=0;for(;;++d){if(std::any_of(layer.begin(),layer.end(),[](const\
    \ S& w){return dyck(w);}))break;std::vector<S> next;auto visit=[&](S x){if(seen.insert(x).second)next.push_back(x);};\n\
    \        for(auto& w:layer){for(Z i=0;i<=w.size();++i){for(char c:S(\"()\")){auto\
    \ x=w;x.insert(i,1,c);visit(x);}for(auto j=i+2;j<=w.size();++j){auto x=w;std::rotate(x.begin()+i,x.begin()+j-1,x.begin()+j);visit(x);}}}layer.swap(next);}\n\
    \        cost[s]=d;\n    });words(\"()\",6,[&](S s){int sum=0;for(Z l=0;l<s.size();++l)for(auto\
    \ r=l+1;r<=s.size();++r)sum+=cost[s.substr(l,r-l)];assert(sum_balancing_costs_by_rotations_or_insertions(s)==sum);++checks;});\n\
    }\nstatic void assembly(){std::mt19937 g(4545);for(int z=0;z<4100;++z){auto gen=[&](int\
    \ n,int a){S w;while(n--)w+=char('a'+g()%a);return w;};std::vector<S> ws(g()%6);for(auto&\
    \ w:ws)w=gen(g()%8,3);auto t=gen(g()%10,3);std::vector<bool> ok(t.size()+1);ok[0]=true;for(Z\
    \ i=0;i<t.size();++i)if(ok[i])for(auto& w:ws)for(Z l=0;l<w.size();++l)for(Z k=2;l+k<=w.size();++k)if(t.compare(i,k,w,l,k)==0)ok[i+k]=true;\n\
    \        auto plan=spell_by_multiword_factors_of_length_at_least_two(ws,t);assert(bool(plan)==ok.back());if(plan){S\
    \ out;for(auto [i,l,k]:*plan){assert(i<ws.size()&&l+k<=ws[i].size()&&k>=2);out+=ws[i].substr(l,k);}assert(out==t);}++checks;\n\
    \        int alphabet=int(g()%6)+1,n=g()%11;auto s=gen(n,alphabet),a=gen(n,alphabet),b=gen(n,alphabet),key=S{};for(int\
    \ j=0;j<alphabet;++j)key+=char('a'+j);auto apply=[&](const S& code){S w;for(char\
    \ c:s)w+=code[c-'a'];return w;};std::optional<S> best;do{auto w=apply(key);if(a<=w&&w<=b&&(!best||w<*best))best=w;}while(std::next_permutation(key.begin(),key.end()));\n\
    \        auto p=relabel_word_into_lexicographic_interval(s,a,b,alphabet);assert(bool(p)==bool(best));if(p){assert(apply(*p)==*best);auto\
    \ x=*p;std::sort(x.begin(),x.end());assert(x==key);}++checks;\n    }}\nstatic\
    \ void local(){words(\"ab\",6,[](S s){std::set<S> seen{s};std::vector<S> todo{s};Z\
    \ best=s.size();for(Z i=0;i<todo.size();++i){auto w=todo[i];best=std::min(best,w.size());for(Z\
    \ j=0;j+1<w.size();++j)if(w[j]==w[j+1])for(char c:S(\"abc\")){auto x=w;x.erase(j,1);x[j]=c;if(seen.insert(x).second)todo.push_back(x);}}\n\
    \    auto p=shortest_by_equal_pair_repaint_merge(s,'c');auto got=s;for(auto [i,c]:p.steps){assert(i+1<got.size()&&got[i]==got[i+1]);got.erase(i,1);got[i]=c;}assert(got.size()==best&&p.length==best);if(!p.steps.empty())assert(got==\"\
    c\");++checks;\n    seen={s};for(int n=0;n<=5;++n){assert(*seen.begin()==least_word_after_exact_reversals_or_mirror_appends(s,n));++checks;std::set<S>\
    \ next;for(auto& w:seen){S rev(w.rbegin(),w.rend());next.insert(rev);next.insert(w+rev);}seen.swap(next);}\n\
    \    auto score=[](const S& w){int x=w.empty()?0:2;for(Z i=1;i<w.size();++i)x+=1+(w[i]!=w[i-1]);return\
    \ x;};for(auto a:{\"a\",\"b\",\"ac\",\"abc\"}){int high=0;for(Z i=0;i<=s.size();++i)for(char\
    \ c:S(a)){auto w=s;w.insert(i,1,c);high=std::max(high,score(w));}auto v=*maximize_typing_transitions_by_one_insertion(s,a);auto\
    \ w=s;w.insert(v.index,1,v.letter);assert(v.score==std::uint64_t(high)&&score(w)==high);++checks;}\n\
    \    std::set<S> reach{s};todo={s};for(Z i=0;i<todo.size();++i){auto w=todo[i];for(char\
    \ c:S(\"ab\")){auto j=w.find(c);if(j!=w.npos){auto x=w;x.erase(j,1);if(reach.insert(x).second)todo.push_back(x);}}}words(\"\
    ab\",5,[&](S t){auto a=erase_chosen_letters_first_occurrences(s,t);assert(bool(a)==reach.contains(t));if(a){auto\
    \ w=s;for(Z j=0;j<a->size();++j){auto i=(*a)[j]-j;assert(w.find(w[i])==i);w.erase(i,1);}assert(w==t);}++checks;});\n\
    });}\nstatic void scores(){std::map<std::pair<S,bool>,long long> cache;auto score=[&](auto&&\
    \ self,S w,bool first)->long long{if(w.empty())return 0;auto key=std::pair{w,first};if(cache.contains(key))return\
    \ cache[key];long long v=first?-10000:10000;if(first)v=self(self,w,false);\n \
    \   for(Z l=0;l<w.size();++l){int sum=0;for(auto r=l+1;r<=w.size();++r){sum+=w[r-1]-'a'+1;if((r-l)%2==(first?0:1)){auto\
    \ t=w;t.erase(l,r-l);auto got=self(self,t,!first)+(first?sum:-sum);v=first?std::max(v,got):std::min(v,got);}}}return\
    \ cache[key]=v;};words(\"abc\",6,[&](S s){assert(even_odd_factor_take_game_margin(s)==score(score,s,true));++checks;});\n\
    \    std::mt19937 g(54);for(int z=0;z<1400;++z){int d=0,max=0;S s;std::map<int,std::vector<S>>\
    \ want;for(int i=0;i<30;++i){int k=g()%4;if(k==0&&d){s+=')';--d;}else if(k==1){s+='(';++d;max=std::max(max,d);}else{if(!s.empty()&&s.back()=='x')s+='_';S\
    \ w(g()%5+1,'x');s+=w;want[d].push_back(w);}}s+=S(d,')');auto levels=word_runs_by_parenthesis_depth(s);assert(levels.size()==Z(max+1));for(int\
    \ i=0;i<=max;++i){Z best=0;for(auto& w:want[i])best=std::max(best,w.size());assert(levels[i].words==want[i].size()&&levels[i].longest==best);}++checks;}}\n\
    int main(){brackets();assembly();local();scores();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/BracketWalksAndLiteralAssembly.hpp\"\n#include\
    \ <queue>\n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using Z=std::size_t;using S=std::string;static Z checks;\ntemplate<class\
    \ F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static bool dyck(const S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return\
    \ false;}return !h;}\nstatic void brackets(){auto bfs_walk=[](const S&s){if(s.empty()||s.front()==')')return\
    \ false;int n=int(s.size()),cap=5*n+8;std::vector<std::vector<bool>>seen(n,std::vector<bool>(cap+1));std::queue<std::pair<int,int>>\
    \ q;q.emplace(0,1);seen[0][1]=true;while(!q.empty()){auto [i,h]=q.front();q.pop();if(i==n-1&&!h)return\
    \ true;for(int k:{i-1,i+1}){if(k<0||k>=n)continue;int nh=h+(s[k]=='('?1:-1);if(nh>=0&&nh<=cap&&!seen[k][nh]){seen[k][nh]=true;q.emplace(k,nh);}}}return\
    \ false;};\n    words(\"()\",9,[&](S s){DynamicDyckWalkOnWord ix(s);assert(ix.possible()==bfs_walk(s));++checks;for(Z\
    \ i=0;i<s.size();++i){s[i]=s[i]=='('?')':'(';assert(ix.flip(i)==bfs_walk(s));++checks;}});\n\
    \    std::map<S,int> cost;words(\"()\",6,[&](S s){std::set<S> seen{s};std::vector<S>\
    \ layer{s};int d=0;for(;;++d){if(std::any_of(layer.begin(),layer.end(),[](const\
    \ S& w){return dyck(w);}))break;std::vector<S> next;auto visit=[&](S x){if(seen.insert(x).second)next.push_back(x);};\n\
    \        for(auto& w:layer){for(Z i=0;i<=w.size();++i){for(char c:S(\"()\")){auto\
    \ x=w;x.insert(i,1,c);visit(x);}for(auto j=i+2;j<=w.size();++j){auto x=w;std::rotate(x.begin()+i,x.begin()+j-1,x.begin()+j);visit(x);}}}layer.swap(next);}\n\
    \        cost[s]=d;\n    });words(\"()\",6,[&](S s){int sum=0;for(Z l=0;l<s.size();++l)for(auto\
    \ r=l+1;r<=s.size();++r)sum+=cost[s.substr(l,r-l)];assert(sum_balancing_costs_by_rotations_or_insertions(s)==sum);++checks;});\n\
    }\nstatic void assembly(){std::mt19937 g(4545);for(int z=0;z<4100;++z){auto gen=[&](int\
    \ n,int a){S w;while(n--)w+=char('a'+g()%a);return w;};std::vector<S> ws(g()%6);for(auto&\
    \ w:ws)w=gen(g()%8,3);auto t=gen(g()%10,3);std::vector<bool> ok(t.size()+1);ok[0]=true;for(Z\
    \ i=0;i<t.size();++i)if(ok[i])for(auto& w:ws)for(Z l=0;l<w.size();++l)for(Z k=2;l+k<=w.size();++k)if(t.compare(i,k,w,l,k)==0)ok[i+k]=true;\n\
    \        auto plan=spell_by_multiword_factors_of_length_at_least_two(ws,t);assert(bool(plan)==ok.back());if(plan){S\
    \ out;for(auto [i,l,k]:*plan){assert(i<ws.size()&&l+k<=ws[i].size()&&k>=2);out+=ws[i].substr(l,k);}assert(out==t);}++checks;\n\
    \        int alphabet=int(g()%6)+1,n=g()%11;auto s=gen(n,alphabet),a=gen(n,alphabet),b=gen(n,alphabet),key=S{};for(int\
    \ j=0;j<alphabet;++j)key+=char('a'+j);auto apply=[&](const S& code){S w;for(char\
    \ c:s)w+=code[c-'a'];return w;};std::optional<S> best;do{auto w=apply(key);if(a<=w&&w<=b&&(!best||w<*best))best=w;}while(std::next_permutation(key.begin(),key.end()));\n\
    \        auto p=relabel_word_into_lexicographic_interval(s,a,b,alphabet);assert(bool(p)==bool(best));if(p){assert(apply(*p)==*best);auto\
    \ x=*p;std::sort(x.begin(),x.end());assert(x==key);}++checks;\n    }}\nstatic\
    \ void local(){words(\"ab\",6,[](S s){std::set<S> seen{s};std::vector<S> todo{s};Z\
    \ best=s.size();for(Z i=0;i<todo.size();++i){auto w=todo[i];best=std::min(best,w.size());for(Z\
    \ j=0;j+1<w.size();++j)if(w[j]==w[j+1])for(char c:S(\"abc\")){auto x=w;x.erase(j,1);x[j]=c;if(seen.insert(x).second)todo.push_back(x);}}\n\
    \    auto p=shortest_by_equal_pair_repaint_merge(s,'c');auto got=s;for(auto [i,c]:p.steps){assert(i+1<got.size()&&got[i]==got[i+1]);got.erase(i,1);got[i]=c;}assert(got.size()==best&&p.length==best);if(!p.steps.empty())assert(got==\"\
    c\");++checks;\n    seen={s};for(int n=0;n<=5;++n){assert(*seen.begin()==least_word_after_exact_reversals_or_mirror_appends(s,n));++checks;std::set<S>\
    \ next;for(auto& w:seen){S rev(w.rbegin(),w.rend());next.insert(rev);next.insert(w+rev);}seen.swap(next);}\n\
    \    auto score=[](const S& w){int x=w.empty()?0:2;for(Z i=1;i<w.size();++i)x+=1+(w[i]!=w[i-1]);return\
    \ x;};for(auto a:{\"a\",\"b\",\"ac\",\"abc\"}){int high=0;for(Z i=0;i<=s.size();++i)for(char\
    \ c:S(a)){auto w=s;w.insert(i,1,c);high=std::max(high,score(w));}auto v=*maximize_typing_transitions_by_one_insertion(s,a);auto\
    \ w=s;w.insert(v.index,1,v.letter);assert(v.score==std::uint64_t(high)&&score(w)==high);++checks;}\n\
    \    std::set<S> reach{s};todo={s};for(Z i=0;i<todo.size();++i){auto w=todo[i];for(char\
    \ c:S(\"ab\")){auto j=w.find(c);if(j!=w.npos){auto x=w;x.erase(j,1);if(reach.insert(x).second)todo.push_back(x);}}}words(\"\
    ab\",5,[&](S t){auto a=erase_chosen_letters_first_occurrences(s,t);assert(bool(a)==reach.contains(t));if(a){auto\
    \ w=s;for(Z j=0;j<a->size();++j){auto i=(*a)[j]-j;assert(w.find(w[i])==i);w.erase(i,1);}assert(w==t);}++checks;});\n\
    });}\nstatic void scores(){std::map<std::pair<S,bool>,long long> cache;auto score=[&](auto&&\
    \ self,S w,bool first)->long long{if(w.empty())return 0;auto key=std::pair{w,first};if(cache.contains(key))return\
    \ cache[key];long long v=first?-10000:10000;if(first)v=self(self,w,false);\n \
    \   for(Z l=0;l<w.size();++l){int sum=0;for(auto r=l+1;r<=w.size();++r){sum+=w[r-1]-'a'+1;if((r-l)%2==(first?0:1)){auto\
    \ t=w;t.erase(l,r-l);auto got=self(self,t,!first)+(first?sum:-sum);v=first?std::max(v,got):std::min(v,got);}}}return\
    \ cache[key]=v;};words(\"abc\",6,[&](S s){assert(even_odd_factor_take_game_margin(s)==score(score,s,true));++checks;});\n\
    \    std::mt19937 g(54);for(int z=0;z<1400;++z){int d=0,max=0;S s;std::map<int,std::vector<S>>\
    \ want;for(int i=0;i<30;++i){int k=g()%4;if(k==0&&d){s+=')';--d;}else if(k==1){s+='(';++d;max=std::max(max,d);}else{if(!s.empty()&&s.back()=='x')s+='_';S\
    \ w(g()%5+1,'x');s+=w;want[d].push_back(w);}}s+=S(d,')');auto levels=word_runs_by_parenthesis_depth(s);assert(levels.size()==Z(max+1));for(int\
    \ i=0;i<=max;++i){Z best=0;for(auto& w:want[i])best=std::max(best,w.size());assert(levels[i].words==want[i].size()&&levels[i].longest==best);}++checks;}}\n\
    int main(){brackets();assembly();local();scores();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/BracketWalksAndLiteralAssembly.hpp
  isVerificationFile: false
  path: tests/sequence_text2_45.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_45.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_45.cpp
- /library/tests/sequence_text2_45.cpp.html
title: tests/sequence_text2_45.cpp
---
