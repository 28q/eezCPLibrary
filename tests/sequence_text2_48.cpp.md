---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DocumentIndexesAndLiteralRecords.hpp
    title: "\u6587\u30FB\u66F8\u8A8C\u30FB\u8A18\u9332\u306E\u7D22\u5F15\u3068\u56FA\
      \u5B9A\u5F62\u5F0F\u306E\u5224\u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DocumentIndexesAndLiteralRecords.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/DocumentIndexesAndLiteralRecords.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <tuple>\n#include\
    \ <vector>\nnamespace eez::daily {\ninline std::string inflect_deli_plural(std::string\
    \ s,const std::map<std::string,std::string>& irregular){\n    if(s.empty()||s.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"lowercase\
    \ word\");\n    if(auto it=irregular.find(s);it!=irregular.end())return it->second;\n\
    \    if(s.size()>=2&&s.back()=='y'&&std::string_view(\"aeiou\").find(s[s.size()-2])==s.npos){s.pop_back();return\
    \ s+\"ies\";}\n    for(auto ending:{\"o\",\"s\",\"ch\",\"sh\",\"x\"})if(s.ends_with(ending))return\
    \ s+\"es\";\n    return s+\"s\";\n}\ninline std::optional<std::size_t> invalid_capacity_nesting_position(const\
    \ std::vector<std::int64_t>& tokens){\n    using U=std::uint64_t;std::vector<std::pair<U,U>>\
    \ open;for(std::size_t i=0;i<tokens.size();++i){auto x=tokens[i];if(!x)return\
    \ i;\n        if(x<0){U mag=U(0)-static_cast<U>(x);if(!open.empty()){auto&[size,remaining]=open.back();(void)size;if(mag>=remaining)return\
    \ i;remaining-=mag;}open.emplace_back(mag,mag);}\n        else{if(open.empty()||open.back().first!=U(x))return\
    \ i;open.pop_back();}}\n    if(tokens.empty()||!open.empty())return tokens.size();\n\
    \    return std::nullopt;\n}\nstruct ShelfPlacement { std::string title;std::optional<std::string>\
    \ after; };\nclass BatchedBookReshelving {\n    std::vector<std::string>title_;std::map<std::string,std::size_t>id_;std::vector<unsigned\
    \ char>state_;std::set<std::size_t> shelf_,pending_;\npublic:\n    explicit BatchedBookReshelving(std::vector<std::pair<std::string,std::string>>\
    \ author_title){std::sort(author_title.begin(),author_title.end());for(auto&[a,t]:author_title){(void)a;auto\
    \ i=title_.size();if(!id_.emplace(t,i).second)throw std::invalid_argument(\"duplicate\
    \ title\");title_.push_back(t);state_.push_back(0);shelf_.insert(i);}}\n    void\
    \ borrow(const std::string&t){auto i=id_.at(t);if(state_[i]!=0)throw std::invalid_argument(\"\
    not shelved\");shelf_.erase(i);state_[i]=1;}\n    void return_book(const std::string&t){auto\
    \ i=id_.at(t);if(state_[i]!=1)throw std::invalid_argument(\"not borrowed\");pending_.insert(i);state_[i]=2;}\n\
    \    std::vector<ShelfPlacement> shelve(){std::vector<ShelfPlacement> out;for(auto\
    \ i:pending_){auto it=shelf_.insert(i).first;std::optional<std::string> prev;if(it!=shelf_.begin())prev=title_[*std::prev(it)];out.push_back({title_[i],prev});state_[i]=0;}pending_.clear();return\
    \ out;}\n};\nenum class TermDocumentQuery { contains,both,either,excludes };\n\
    class TermDocumentLines {\n    using Z=std::size_t;using Posting=std::map<Z,std::vector<Z>>;\n\
    \    std::map<std::string,Posting> postings_;std::vector<Z> counts_;\n    static\
    \ char letter(char c){if(c>='A'&&c<='Z')return char(c-'A'+'a');if(c>='a'&&c<='z')return\
    \ c;return 0;}\npublic:\n    explicit TermDocumentLines(const std::vector<std::vector<std::string>>&\
    \ docs){for(Z i=0;i<docs.size();++i){counts_.push_back(docs[i].size());for(Z j=0;j<docs[i].size();++j){std::string\
    \ w;auto commit=[&]{if(w.empty())return;auto&v=postings_[w][i];if(v.empty()||v.back()!=j)v.push_back(j);w.clear();};for(char\
    \ c:docs[i][j]){char l=letter(c);if(l)w+=l;else commit();}commit();}}}\n    Posting\
    \ query(TermDocumentQuery op,std::string a,std::string b=\"\")const{\n       \
    \ const Posting empty;auto find=[&](std::string w)->const Posting&{if(w.empty())throw\
    \ std::invalid_argument(\"term\");for(char&c:w){c=letter(c);if(!c)throw std::invalid_argument(\"\
    nonletter term\");}auto it=postings_.find(w);return it==postings_.end()?empty:it->second;};auto&A=find(std::move(a));if(op==TermDocumentQuery::contains)return\
    \ A;Posting out;\n        if(op==TermDocumentQuery::excludes){for(Z i=0;i<counts_.size();++i)if(!A.contains(i)){auto&v=out[i];for(Z\
    \ j=0;j<counts_[i];++j)v.push_back(j);}return out;}\n        auto&B=find(std::move(b));if(op==TermDocumentQuery::either)out=B;\n\
    \        for(const auto&[i,v]:A){auto it=B.find(i);if(it==B.end()){if(op==TermDocumentQuery::either)out[i]=v;}else{std::vector<Z>\
    \ merged;std::set_union(v.begin(),v.end(),it->second.begin(),it->second.end(),std::back_inserter(merged));out[i]=std::move(merged);}}return\
    \ out;\n    }\n};\ninline std::map<std::size_t,std::size_t> joined_word_length_histogram(const\
    \ std::vector<std::string>& lines){\n    std::map<std::size_t,std::size_t> out;std::size_t\
    \ n=0;auto finish=[&]{if(n){++out[n];n=0;}};for(const auto&s:lines){for(char c:s){if((c>='a'&&c<='z')||(c>='A'&&c<='Z'))++n;else\
    \ if(c!='-'&&c!='\\'')finish();}if(s.empty()||s.back()!='-')finish();}finish();return\
    \ out;\n}\ninline std::string least_alternating_name_by_letter_values(std::size_t\
    \ n,std::size_t vowel_limit=21,std::size_t consonant_limit=5){\n    if(n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"name length\");\n    auto choose=[](std::string_view allowed,std::size_t\
    \ needed,std::size_t cap){std::string chars(allowed),out;std::sort(chars.begin(),chars.end(),[](char\
    \ a,char b){return std::pair((a-'A')%9,a)<std::pair((b-'A')%9,b);});for(char c:chars){auto\
    \ k=std::min(needed,cap);out.append(k,c);needed-=k;}if(needed)throw std::invalid_argument(\"\
    insufficient letter capacity\");std::sort(out.begin(),out.end());return out;};\n\
    \    auto v=choose(\"AEIOU\",(n+1)/2,vowel_limit),c=choose(\"BCDFGHJKLMNPQRSTVWXYZ\"\
    ,n/2,consonant_limit);std::string out;for(std::size_t i=0;i<n;++i)out+=i%2?c[i/2]:v[i/2];return\
    \ out;\n}\nenum class LiteralGuessResult { complete, exhausted, unfinished };\n\
    struct LiteralGuessReplay { LiteralGuessResult result;std::size_t processed,misses;\
    \ };\ninline LiteralGuessReplay replay_literal_letter_guesses(std::string_view\
    \ word,std::string_view guesses,std::size_t limit=7){\n    if(!limit){throw std::invalid_argument(\"\
    positive miss limit\");}std::array<bool,256>need{},tried{};std::size_t left=0,miss=0;\n\
    \    for(unsigned char c:word){if(!need[c]){need[c]=true;++left;}}\n    if(!left)return\
    \ {LiteralGuessResult::complete,0,0};\n    for(std::size_t i=0;i<guesses.size();++i){auto\
    \ c=static_cast<unsigned char>(guesses[i]);if(tried[c])continue;tried[c]=true;if(need[c]){if(!--left)return\
    \ {LiteralGuessResult::complete,i+1,miss};}else if(++miss==limit)return {LiteralGuessResult::exhausted,i+1,miss};}return\
    \ {LiteralGuessResult::unfinished,guesses.size(),miss};\n}\nstruct ContextKeywordHit\
    \ { std::size_t title,begin,end;std::string line; };\ninline std::vector<ContextKeywordHit>\
    \ keyword_in_context_title_index(const std::vector<std::string>& titles,const\
    \ std::set<std::string>& lowercase_stop){\n    using Z=std::size_t;std::vector<std::tuple<std::string,Z,Z,Z>>\
    \ hits;auto lower=[](char c){return c>='A'&&c<='Z'?char(c-'A'+'a'):c;};std::vector<std::string>\
    \ plain=titles;for(Z j=0;j<plain.size();++j){auto&s=plain[j];std::transform(s.begin(),s.end(),s.begin(),lower);for(Z\
    \ i=0;i<s.size();){if(s[i]<'a'||s[i]>'z'){++i;continue;}Z e=i+1;while(e<s.size()&&s[e]>='a'&&s[e]<='z')++e;auto\
    \ w=s.substr(i,e-i);if(!lowercase_stop.contains(w))hits.emplace_back(std::move(w),j,i,e);i=e;}}\n\
    \    std::sort(hits.begin(),hits.end());std::vector<ContextKeywordHit> out;for(auto&[w,j,l,r]:hits){(void)w;auto\
    \ s=plain[j];for(Z i=l;i<r;++i)s[i]=char(s[i]-'a'+'A');out.push_back({j,l,r,std::move(s)});}return\
    \ out;\n}\nstruct RepeatedFieldPair { std::size_t row1,row2,col1,col2; };\ninline\
    \ std::optional<RepeatedFieldPair> find_repeated_pair_of_table_fields(const std::vector<std::vector<std::string>>&\
    \ t){\n    if(t.empty()){return std::nullopt;}std::size_t m=t[0].size();std::map<std::string,std::size_t>id;std::vector<std::vector<std::size_t>>\
    \ v;for(const auto&row:t){if(row.size()!=m)throw std::invalid_argument(\"ragged\
    \ records\");v.emplace_back();for(auto&x:row){auto it=id.emplace(x,id.size()).first;v.back().push_back(it->second);}}\n\
    \    for(std::size_t i=0;i<m;++i){for(std::size_t j=i+1;j<m;++j){std::map<std::pair<std::size_t,std::size_t>,std::size_t>\
    \ seen;for(std::size_t r=0;r<t.size();++r){auto [it,ok]=seen.emplace(std::pair(v[r][i],v[r][j]),r);if(!ok)return\
    \ RepeatedFieldPair{it->second,r,i,j};}}}return std::nullopt;\n}\nstruct TeethStripFit\
    \ { std::int64_t shift;std::size_t width; };\ninline TeethStripFit minimum_width_of_sliding_tooth_strips(std::string_view\
    \ a,std::string_view b){\n    if(a.size()>std::size_t(std::numeric_limits<int>::max())||b.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"strip\");\n    if(a.find_first_not_of(\"12\")!=a.npos||b.find_first_not_of(\"\
    12\")!=b.npos)throw std::invalid_argument(\"height 1 or 2\");\n    std::int64_t\
    \ n=a.size(),m=b.size();TeethStripFit best{n,std::size_t(n+m)};for(std::int64_t\
    \ d=-m;d<=n;++d){bool valid=true;for(auto i=std::max<std::int64_t>(0,d);i<std::min(n,d+m);++i)if(a[std::size_t(i)]=='2'&&b[std::size_t(i-d)]=='2'){valid=false;break;}auto\
    \ width=std::size_t(std::max(n,d+m)-std::min<std::int64_t>(0,d));if(valid&&width<best.width)best={d,width};}return\
    \ best;\n}\n}\n#line 2 \"tests/sequence_text2_48.cpp\"\n#include <functional>\n\
    #include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;using S=std::string;using V=std::vector<S>;using Z=std::size_t;static\
    \ Z checks;\nint main(){std::mt19937 gen(1021);\nV starts={\"\",\"ae\",\"ch\"\
    ,\"y\",\"s\",\"o\",\"by\"},ends={\"a\",\"ay\",\"xy\",\"s\",\"h\",\"ch\",\"sh\"\
    ,\"o\",\"x\",\"y\"};for(auto&a:starts)for(auto&b:ends){auto s=a+b;for(bool ir:{false,true}){std::map<S,S>d;if(ir)d[s]=\"\
    irregular\";S exp;if(ir)exp=\"irregular\";else{S tail=s.size()<2?\"\":s.substr(s.size()-2);bool\
    \ special=false;for(char c:S(\"bcdfghjklmnpqrstvwxyz\"))if(tail==S(1,c)+\"y\"\
    )special=true;if(special)exp=s.substr(0,s.size()-1)+\"ies\";else if(tail==\"ch\"\
    ||tail==\"sh\"||S(\"xso\").find(s.back())!=S::npos)exp=s+\"es\";else exp=s+\"\
    s\";}assert(inflect_deli_plural(s,d)==exp);++checks;}}\nfor(int u=0;u<15000;++u){std::vector<std::int64_t>a(2*(gen()%5));for(auto&x:a)x=(gen()%2?1:-1)*int(1+gen()%3);std::function<bool(Z,Z)>\
    \ parse=[&](Z l,Z r){if(l==r)return true;if(r-l<2||a[l]>=0)return false;for(Z\
    \ j=l+1;j<r;j+=2){if(a[j]!=-a[l])continue;auto child=[&](auto self,Z x,std::int64_t\
    \ room)->bool{if(x==j)return true;if(a[x]>=0||-a[x]>=room)return false;for(Z h=x+1;h<j;h+=2){if(parse(x,h+1)&&self(self,h+1,room+a[x]))return\
    \ true;}return false;};if(child(child,l+1,-a[l])&&parse(j+1,r))return true;}return\
    \ false;};bool valid=!a.empty()&&parse(0,a.size());assert(!invalid_capacity_nesting_position(a)==valid);++checks;}\n\
    std::vector<std::pair<S,S>>books;for(int i=0;i<12;++i)books.emplace_back(S(1,\"\
    abc\"[i%3]),S(1,char('A'+i)));std::sort(books.begin(),books.end());BatchedBookReshelving\
    \ shelf(books);std::vector<int> states(12);for(int t=0;t<3000;++t){auto j=gen()%12;if(gen()%4==0){auto\
    \ out=shelf.shelve();Z idx=0;for(Z i=0;i<books.size();++i){if(states[i]!=2)continue;int\
    \ p=int(i)-1;while(p>=0&&states[p]!=0)--p;assert(idx<out.size()&&out[idx].title==books[i].second);if(p==-1)assert(!out[idx].after);else\
    \ assert(out[idx].after==books[p].second);states[i]=0;++idx;}assert(idx==out.size());}else\
    \ if(states[j]==0){shelf.borrow(books[j].second);states[j]=1;}else if(states[j]==1){shelf.return_book(books[j].second);states[j]=2;}++checks;}\n\
    for(int t=0;t<180;++t){std::vector<V> docs(1+gen()%6);std::vector<std::vector<std::array<bool,2>>>\
    \ flags(docs.size());for(Z i=0;i<docs.size();++i){for(int j=0,n=gen()%6;j<n;++j){bool\
    \ a=gen()%2,b=gen()%2;docs[i].push_back((a?S(\"CAT!\"):S(\"catX!\"))+(b?\"bAt.\"\
    :\"batcat\"));flags[i].push_back({a,b});}}TermDocumentLines ix(docs);for(auto\
    \ op:{TermDocumentQuery::contains,TermDocumentQuery::both,TermDocumentQuery::either,TermDocumentQuery::excludes}){auto\
    \ out=ix.query(op,\"cat\",\"bat\");for(Z i=0;i<docs.size();++i){bool A=false,B=false;for(auto\
    \ f:flags[i]){A|=f[0];B|=f[1];}bool wanted=op==TermDocumentQuery::contains?A:op==TermDocumentQuery::both?(A&&B):op==TermDocumentQuery::either?(A||B):!A;assert(wanted==out.contains(i));if(wanted){std::vector<Z>x;for(Z\
    \ j=0;j<flags[i].size();++j)if(op==TermDocumentQuery::excludes||flags[i][j][0]||(op!=TermDocumentQuery::contains&&flags[i][j][1]))x.push_back(j);assert(x==out[i]);}++checks;}}}\n\
    for(int it=0;it<800;++it){V lines={\"\"};std::map<Z,Z> h;for(int j=0;j<8;++j){int\
    \ len=1+gen()%12;++h[len];for(int k=0;k<len;++k){lines.back()+='a';if(k+1<len){if(gen()%3==0){lines.back()+='-';lines.emplace_back();}else\
    \ if(gen()%4==0)lines.back()+=char(39);}}lines.back()+=\"! \";}assert(joined_word_length_histogram(lines)==h);++checks;}\n\
    for(int vc=1;vc<=2;++vc)for(int cc=1;cc<=2;++cc){for(int n=0;n<=5;++n){S best;int\
    \ val=1000;std::array<int,26> f{};auto rec=[&](auto self,S s,int v)->void{if(int(s.size())==n){if(v<val||(v==val&&s<best)){best=s;val=v;}return;}bool\
    \ vowel=s.size()%2==0;for(char c='A';c<='Z';++c){if((S(\"AEIOU\").find(c)!=S::npos)!=vowel||f[c-'A']==(vowel?vc:cc))continue;++f[c-'A'];self(self,s+c,v+1+(c-'A')%9);--f[c-'A'];}};rec(rec,\"\
    \",0);assert(least_alternating_name_by_letter_values(n,vc,cc)==best);++checks;}}\n\
    for(int t=0;t<1200;++t){S word=\"abc\",g;for(int j=0;j<9;++j)g+=\"abcdf\"[gen()%5];int\
    \ limit=1+gen()%3;auto out=replay_literal_letter_guesses(word,g,limit);for(Z i=0;i<=g.size();++i){auto\
    \ sub=g.substr(0,i);bool all=true;for(char c:word)all&=sub.find(c)!=S::npos;int\
    \ missed=0;for(char c:S(\"df\"))missed+=sub.find(c)!=S::npos;if(!all&&missed<limit&&i<g.size())continue;assert(out.processed==i&&out.misses==unsigned(missed)&&out.result==(all?LiteralGuessResult::complete:missed>=limit?LiteralGuessResult::exhausted:LiteralGuessResult::unfinished));break;}++checks;}\n\
    for(int t=0;t<200;++t){V w;std::vector<std::tuple<char,Z,Z>>idx;for(int i=0;i<4;++i){w.emplace_back();for(int\
    \ j=0;j<5;++j){char c=\"abc\"[gen()%3];if(j)w.back()+=' ';w.back()+=c;if(c!='b')idx.emplace_back(c,i,2*j);}}std::sort(idx.begin(),idx.end());auto\
    \ out=keyword_in_context_title_index(w,{\"b\"});assert(out.size()==idx.size());for(Z\
    \ j=0;j<idx.size();++j){auto[c,i,p]=idx[j];S expected=w[i];expected[p]=char(c-32);assert(out[j].title==i&&out[j].begin==p&&out[j].end==p+1&&out[j].line==expected);++checks;}}\n\
    for(int z=0;z<1000;++z){std::vector<V>t(1+gen()%8,V(1+gen()%5));for(auto&r:t)for(auto&v:r)v=std::to_string(gen()%7);bool\
    \ b=false;for(Z i=0;i<t.size();++i)for(Z j=i+1;j<t.size();++j){int matches=0;for(Z\
    \ k=0;k<t[i].size();++k)matches+=t[i][k]==t[j][k];if(matches>=2)b=true;}auto r=find_repeated_pair_of_table_fields(t);assert(bool(r)==b);if(r){auto[a,c,i,j]=*r;assert(a<c&&i<j&&t[a][i]==t[c][i]&&t[a][j]==t[c][j]);}++checks;}\n\
    for(int t=0;t<1800;++t){S a,b;for(int i=0,n=gen()%9;i<n;++i)a+=\"12\"[gen()%2];for(int\
    \ i=0,n=gen()%9;i<n;++i)b+=\"12\"[gen()%2];Z best=0;for(;;++best){bool ok=false;for(Z\
    \ x=0;x+a.size()<=best;++x){for(Z y=0;y+b.size()<=best;++y){std::vector<int>h(best);for(Z\
    \ i=0;i<a.size();++i)h[i+x]+=a[i]-'0';for(Z i=0;i<b.size();++i)h[i+y]+=b[i]-'0';if(std::none_of(h.begin(),h.end(),[](int\
    \ n){return n>3;}))ok=true;}}if(ok)break;}assert(minimum_width_of_sliding_tooth_strips(a,b).width==best);++checks;}\n\
    std::cout<<checks<<\" independent checks\\n\";}\n"
  code: '#include "../daily/string/DocumentIndexesAndLiteralRecords.hpp"

    #include <functional>

    #include <cassert>

    #include <iostream>

    #include <numeric>

    #include <random>

    using namespace eez::daily;using S=std::string;using V=std::vector<S>;using Z=std::size_t;static
    Z checks;

    int main(){std::mt19937 gen(1021);

    V starts={"","ae","ch","y","s","o","by"},ends={"a","ay","xy","s","h","ch","sh","o","x","y"};for(auto&a:starts)for(auto&b:ends){auto
    s=a+b;for(bool ir:{false,true}){std::map<S,S>d;if(ir)d[s]="irregular";S exp;if(ir)exp="irregular";else{S
    tail=s.size()<2?"":s.substr(s.size()-2);bool special=false;for(char c:S("bcdfghjklmnpqrstvwxyz"))if(tail==S(1,c)+"y")special=true;if(special)exp=s.substr(0,s.size()-1)+"ies";else
    if(tail=="ch"||tail=="sh"||S("xso").find(s.back())!=S::npos)exp=s+"es";else exp=s+"s";}assert(inflect_deli_plural(s,d)==exp);++checks;}}

    for(int u=0;u<15000;++u){std::vector<std::int64_t>a(2*(gen()%5));for(auto&x:a)x=(gen()%2?1:-1)*int(1+gen()%3);std::function<bool(Z,Z)>
    parse=[&](Z l,Z r){if(l==r)return true;if(r-l<2||a[l]>=0)return false;for(Z j=l+1;j<r;j+=2){if(a[j]!=-a[l])continue;auto
    child=[&](auto self,Z x,std::int64_t room)->bool{if(x==j)return true;if(a[x]>=0||-a[x]>=room)return
    false;for(Z h=x+1;h<j;h+=2){if(parse(x,h+1)&&self(self,h+1,room+a[x]))return true;}return
    false;};if(child(child,l+1,-a[l])&&parse(j+1,r))return true;}return false;};bool
    valid=!a.empty()&&parse(0,a.size());assert(!invalid_capacity_nesting_position(a)==valid);++checks;}

    std::vector<std::pair<S,S>>books;for(int i=0;i<12;++i)books.emplace_back(S(1,"abc"[i%3]),S(1,char(''A''+i)));std::sort(books.begin(),books.end());BatchedBookReshelving
    shelf(books);std::vector<int> states(12);for(int t=0;t<3000;++t){auto j=gen()%12;if(gen()%4==0){auto
    out=shelf.shelve();Z idx=0;for(Z i=0;i<books.size();++i){if(states[i]!=2)continue;int
    p=int(i)-1;while(p>=0&&states[p]!=0)--p;assert(idx<out.size()&&out[idx].title==books[i].second);if(p==-1)assert(!out[idx].after);else
    assert(out[idx].after==books[p].second);states[i]=0;++idx;}assert(idx==out.size());}else
    if(states[j]==0){shelf.borrow(books[j].second);states[j]=1;}else if(states[j]==1){shelf.return_book(books[j].second);states[j]=2;}++checks;}

    for(int t=0;t<180;++t){std::vector<V> docs(1+gen()%6);std::vector<std::vector<std::array<bool,2>>>
    flags(docs.size());for(Z i=0;i<docs.size();++i){for(int j=0,n=gen()%6;j<n;++j){bool
    a=gen()%2,b=gen()%2;docs[i].push_back((a?S("CAT!"):S("catX!"))+(b?"bAt.":"batcat"));flags[i].push_back({a,b});}}TermDocumentLines
    ix(docs);for(auto op:{TermDocumentQuery::contains,TermDocumentQuery::both,TermDocumentQuery::either,TermDocumentQuery::excludes}){auto
    out=ix.query(op,"cat","bat");for(Z i=0;i<docs.size();++i){bool A=false,B=false;for(auto
    f:flags[i]){A|=f[0];B|=f[1];}bool wanted=op==TermDocumentQuery::contains?A:op==TermDocumentQuery::both?(A&&B):op==TermDocumentQuery::either?(A||B):!A;assert(wanted==out.contains(i));if(wanted){std::vector<Z>x;for(Z
    j=0;j<flags[i].size();++j)if(op==TermDocumentQuery::excludes||flags[i][j][0]||(op!=TermDocumentQuery::contains&&flags[i][j][1]))x.push_back(j);assert(x==out[i]);}++checks;}}}

    for(int it=0;it<800;++it){V lines={""};std::map<Z,Z> h;for(int j=0;j<8;++j){int
    len=1+gen()%12;++h[len];for(int k=0;k<len;++k){lines.back()+=''a'';if(k+1<len){if(gen()%3==0){lines.back()+=''-'';lines.emplace_back();}else
    if(gen()%4==0)lines.back()+=char(39);}}lines.back()+="! ";}assert(joined_word_length_histogram(lines)==h);++checks;}

    for(int vc=1;vc<=2;++vc)for(int cc=1;cc<=2;++cc){for(int n=0;n<=5;++n){S best;int
    val=1000;std::array<int,26> f{};auto rec=[&](auto self,S s,int v)->void{if(int(s.size())==n){if(v<val||(v==val&&s<best)){best=s;val=v;}return;}bool
    vowel=s.size()%2==0;for(char c=''A'';c<=''Z'';++c){if((S("AEIOU").find(c)!=S::npos)!=vowel||f[c-''A'']==(vowel?vc:cc))continue;++f[c-''A''];self(self,s+c,v+1+(c-''A'')%9);--f[c-''A''];}};rec(rec,"",0);assert(least_alternating_name_by_letter_values(n,vc,cc)==best);++checks;}}

    for(int t=0;t<1200;++t){S word="abc",g;for(int j=0;j<9;++j)g+="abcdf"[gen()%5];int
    limit=1+gen()%3;auto out=replay_literal_letter_guesses(word,g,limit);for(Z i=0;i<=g.size();++i){auto
    sub=g.substr(0,i);bool all=true;for(char c:word)all&=sub.find(c)!=S::npos;int
    missed=0;for(char c:S("df"))missed+=sub.find(c)!=S::npos;if(!all&&missed<limit&&i<g.size())continue;assert(out.processed==i&&out.misses==unsigned(missed)&&out.result==(all?LiteralGuessResult::complete:missed>=limit?LiteralGuessResult::exhausted:LiteralGuessResult::unfinished));break;}++checks;}

    for(int t=0;t<200;++t){V w;std::vector<std::tuple<char,Z,Z>>idx;for(int i=0;i<4;++i){w.emplace_back();for(int
    j=0;j<5;++j){char c="abc"[gen()%3];if(j)w.back()+='' '';w.back()+=c;if(c!=''b'')idx.emplace_back(c,i,2*j);}}std::sort(idx.begin(),idx.end());auto
    out=keyword_in_context_title_index(w,{"b"});assert(out.size()==idx.size());for(Z
    j=0;j<idx.size();++j){auto[c,i,p]=idx[j];S expected=w[i];expected[p]=char(c-32);assert(out[j].title==i&&out[j].begin==p&&out[j].end==p+1&&out[j].line==expected);++checks;}}

    for(int z=0;z<1000;++z){std::vector<V>t(1+gen()%8,V(1+gen()%5));for(auto&r:t)for(auto&v:r)v=std::to_string(gen()%7);bool
    b=false;for(Z i=0;i<t.size();++i)for(Z j=i+1;j<t.size();++j){int matches=0;for(Z
    k=0;k<t[i].size();++k)matches+=t[i][k]==t[j][k];if(matches>=2)b=true;}auto r=find_repeated_pair_of_table_fields(t);assert(bool(r)==b);if(r){auto[a,c,i,j]=*r;assert(a<c&&i<j&&t[a][i]==t[c][i]&&t[a][j]==t[c][j]);}++checks;}

    for(int t=0;t<1800;++t){S a,b;for(int i=0,n=gen()%9;i<n;++i)a+="12"[gen()%2];for(int
    i=0,n=gen()%9;i<n;++i)b+="12"[gen()%2];Z best=0;for(;;++best){bool ok=false;for(Z
    x=0;x+a.size()<=best;++x){for(Z y=0;y+b.size()<=best;++y){std::vector<int>h(best);for(Z
    i=0;i<a.size();++i)h[i+x]+=a[i]-''0'';for(Z i=0;i<b.size();++i)h[i+y]+=b[i]-''0'';if(std::none_of(h.begin(),h.end(),[](int
    n){return n>3;}))ok=true;}}if(ok)break;}assert(minimum_width_of_sliding_tooth_strips(a,b).width==best);++checks;}

    std::cout<<checks<<" independent checks\n";}

    '
  dependsOn:
  - daily/string/DocumentIndexesAndLiteralRecords.hpp
  isVerificationFile: false
  path: tests/sequence_text2_48.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_48.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_48.cpp
- /library/tests/sequence_text2_48.cpp.html
title: tests/sequence_text2_48.cpp
---
