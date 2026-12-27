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
    \ best;\n}\n}\n#line 2 \"tests/sequence_text2_48_samples.cpp\"\n#include <iostream>\n\
    #include <sstream>\nusing namespace eez::daily;using S=std::string;using V=std::vector<S>;\n\
    int main(int narg,char**v){if(narg!=2)return 1;S id=v[1],s,t;int n,k;\nif(id==\"\
    UVa11233\"){std::cin>>n>>k;std::map<S,S>ir;while(n--){std::cin>>s>>t;ir[s]=t;}while(k--){std::cin>>s;std::cout<<inflect_deli_plural(s,ir)<<'\\\
    n';}}\nelse if(id==\"UVa11111\"){while(std::getline(std::cin,s)){std::istringstream\
    \ in(s);std::int64_t x;std::vector<std::int64_t> a;while(in>>x)a.push_back(x);std::cout<<(invalid_capacity_nesting_position(a)?\"\
    :-( Try again.\":\":-) Matrioshka!\")<<'\\n';}}\nelse if(id==\"UVa230\"){std::vector<std::pair<S,S>>\
    \ b;while(std::getline(std::cin,s)&&s!=\"END\"){auto at=s.find(\"\\\" by \");b.emplace_back(s.substr(at+5),s.substr(0,at+1));}BatchedBookReshelving\
    \ shelf(b);while(std::getline(std::cin,s)&&s!=\"END\"){if(s.starts_with(\"BORROW\
    \ \"))shelf.borrow(s.substr(7));else if(s.starts_with(\"RETURN \"))shelf.return_book(s.substr(7));else{for(auto&p:shelf.shelve())std::cout<<\"\
    Put \"<<p.title<<(p.after?\" after \"+*p.after:\" first\")<<'\\n';std::cout<<\"\
    END\\n\";}}}\nelse if(id==\"UVa1597\"){std::cin>>n;std::getline(std::cin,s);std::vector<V>docs(n);for(auto&doc:docs)while(std::getline(std::cin,s)&&s!=\"\
    **********\")doc.push_back(s);TermDocumentLines idx(docs);std::cin>>k;std::getline(std::cin,s);while(k--){std::getline(std::cin,s);std::istringstream\
    \ is(s);S a,b,c;is>>a>>b>>c;auto mode=TermDocumentQuery::contains;if(a==\"NOT\"\
    ){a=b;mode=TermDocumentQuery::excludes;}else if(b==\"AND\")mode=TermDocumentQuery::both;else\
    \ if(b==\"OR\")mode=TermDocumentQuery::either;auto res=idx.query(mode,a,c);if(res.empty())std::cout<<\"\
    Sorry, I found nothing.\\n\";bool start=true;for(auto&[j,ls]:res){if(!start)std::cout<<\"\
    ----------\\n\";start=false;for(auto l:ls)std::cout<<docs[j][l]<<'\\n';}std::cout<<\"\
    ==========\\n\";}}\nelse if(id==\"UVa10293\"){V w;while(std::getline(std::cin,s)){if(s==\"\
    #\"){for(auto&[l,c]:joined_word_length_histogram(w))std::cout<<l<<' '<<c<<'\\\
    n';w.clear();std::cout<<'\\n';}else w.push_back(s);}}\nelse if(id==\"UVa10785\"\
    ){std::cin>>n;for(int j=1;j<=n;++j){std::cin>>k;std::cout<<\"Case \"<<j<<\": \"\
    <<least_alternating_name_by_letter_values(k)<<'\\n';}}\nelse if(id==\"UVa489\"\
    ){while(std::cin>>n&&n>=0){std::cin>>s>>t;auto r=replay_literal_letter_guesses(s,t);std::cout<<\"\
    Round \"<<n<<'\\n'<<(r.result==LiteralGuessResult::complete?\"You win.\":r.result==LiteralGuessResult::exhausted?\"\
    You lose.\":\"You chickened out.\")<<'\\n';}}\nelse if(id==\"UVa123\"){std::set<S>ignore;while(std::getline(std::cin,s)&&s!=\"\
    ::\")ignore.insert(s);V titles;while(std::getline(std::cin,s))titles.push_back(s);for(auto&r:keyword_in_context_title_index(titles,ignore))std::cout<<r.line<<'\\\
    n';}\nelse if(id==\"UVa1592\"){while(std::cin>>n>>k){std::getline(std::cin,s);std::vector<V>\
    \ rows(n);for(auto&r:rows){std::getline(std::cin,s);std::istringstream ss(s);while(std::getline(ss,t,','))r.push_back(t);if(!s.empty()&&s.back()==',')r.emplace_back();}auto\
    \ c=find_repeated_pair_of_table_fields(rows);if(!c)std::cout<<\"YES\\n\";else\
    \ std::cout<<\"NO\\n\"<<c->row1+1<<' '<<c->row2+1<<'\\n'<<c->col1+1<<' '<<c->col2+1<<'\\\
    n';}}\nelse if(id==\"UVa1588\"){while(std::cin>>s>>t)std::cout<<minimum_width_of_sliding_tooth_strips(s,t).width<<'\\\
    n';}\nelse {return 1;}}\n"
  code: '#include "../daily/string/DocumentIndexesAndLiteralRecords.hpp"

    #include <iostream>

    #include <sstream>

    using namespace eez::daily;using S=std::string;using V=std::vector<S>;

    int main(int narg,char**v){if(narg!=2)return 1;S id=v[1],s,t;int n,k;

    if(id=="UVa11233"){std::cin>>n>>k;std::map<S,S>ir;while(n--){std::cin>>s>>t;ir[s]=t;}while(k--){std::cin>>s;std::cout<<inflect_deli_plural(s,ir)<<''\n'';}}

    else if(id=="UVa11111"){while(std::getline(std::cin,s)){std::istringstream in(s);std::int64_t
    x;std::vector<std::int64_t> a;while(in>>x)a.push_back(x);std::cout<<(invalid_capacity_nesting_position(a)?":-(
    Try again.":":-) Matrioshka!")<<''\n'';}}

    else if(id=="UVa230"){std::vector<std::pair<S,S>> b;while(std::getline(std::cin,s)&&s!="END"){auto
    at=s.find("\" by ");b.emplace_back(s.substr(at+5),s.substr(0,at+1));}BatchedBookReshelving
    shelf(b);while(std::getline(std::cin,s)&&s!="END"){if(s.starts_with("BORROW "))shelf.borrow(s.substr(7));else
    if(s.starts_with("RETURN "))shelf.return_book(s.substr(7));else{for(auto&p:shelf.shelve())std::cout<<"Put
    "<<p.title<<(p.after?" after "+*p.after:" first")<<''\n'';std::cout<<"END\n";}}}

    else if(id=="UVa1597"){std::cin>>n;std::getline(std::cin,s);std::vector<V>docs(n);for(auto&doc:docs)while(std::getline(std::cin,s)&&s!="**********")doc.push_back(s);TermDocumentLines
    idx(docs);std::cin>>k;std::getline(std::cin,s);while(k--){std::getline(std::cin,s);std::istringstream
    is(s);S a,b,c;is>>a>>b>>c;auto mode=TermDocumentQuery::contains;if(a=="NOT"){a=b;mode=TermDocumentQuery::excludes;}else
    if(b=="AND")mode=TermDocumentQuery::both;else if(b=="OR")mode=TermDocumentQuery::either;auto
    res=idx.query(mode,a,c);if(res.empty())std::cout<<"Sorry, I found nothing.\n";bool
    start=true;for(auto&[j,ls]:res){if(!start)std::cout<<"----------\n";start=false;for(auto
    l:ls)std::cout<<docs[j][l]<<''\n'';}std::cout<<"==========\n";}}

    else if(id=="UVa10293"){V w;while(std::getline(std::cin,s)){if(s=="#"){for(auto&[l,c]:joined_word_length_histogram(w))std::cout<<l<<''
    ''<<c<<''\n'';w.clear();std::cout<<''\n'';}else w.push_back(s);}}

    else if(id=="UVa10785"){std::cin>>n;for(int j=1;j<=n;++j){std::cin>>k;std::cout<<"Case
    "<<j<<": "<<least_alternating_name_by_letter_values(k)<<''\n'';}}

    else if(id=="UVa489"){while(std::cin>>n&&n>=0){std::cin>>s>>t;auto r=replay_literal_letter_guesses(s,t);std::cout<<"Round
    "<<n<<''\n''<<(r.result==LiteralGuessResult::complete?"You win.":r.result==LiteralGuessResult::exhausted?"You
    lose.":"You chickened out.")<<''\n'';}}

    else if(id=="UVa123"){std::set<S>ignore;while(std::getline(std::cin,s)&&s!="::")ignore.insert(s);V
    titles;while(std::getline(std::cin,s))titles.push_back(s);for(auto&r:keyword_in_context_title_index(titles,ignore))std::cout<<r.line<<''\n'';}

    else if(id=="UVa1592"){while(std::cin>>n>>k){std::getline(std::cin,s);std::vector<V>
    rows(n);for(auto&r:rows){std::getline(std::cin,s);std::istringstream ss(s);while(std::getline(ss,t,'',''))r.push_back(t);if(!s.empty()&&s.back()=='','')r.emplace_back();}auto
    c=find_repeated_pair_of_table_fields(rows);if(!c)std::cout<<"YES\n";else std::cout<<"NO\n"<<c->row1+1<<''
    ''<<c->row2+1<<''\n''<<c->col1+1<<'' ''<<c->col2+1<<''\n'';}}

    else if(id=="UVa1588"){while(std::cin>>s>>t)std::cout<<minimum_width_of_sliding_tooth_strips(s,t).width<<''\n'';}

    else {return 1;}}

    '
  dependsOn:
  - daily/string/DocumentIndexesAndLiteralRecords.hpp
  isVerificationFile: false
  path: tests/sequence_text2_48_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_48_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_48_samples.cpp
- /library/tests/sequence_text2_48_samples.cpp.html
title: tests/sequence_text2_48_samples.cpp
---
