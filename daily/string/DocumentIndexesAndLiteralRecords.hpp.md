---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_48.cpp
    title: tests/sequence_text2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_48_samples.cpp
    title: tests/sequence_text2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DocumentIndexesAndLiteralRecords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentIndexesAndLiteralRecords.hpp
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
    \ best;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentIndexesAndLiteralRecords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DocumentIndexesAndLiteralRecords.hpp.html\n\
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
    \ best;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DocumentIndexesAndLiteralRecords.hpp
  requiredBy:
  - tests/sequence_text2_48.cpp
  - tests/sequence_text2_48_samples.cpp
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DocumentIndexesAndLiteralRecords.hpp
layout: document
title: "\u6587\u30FB\u66F8\u8A8C\u30FB\u8A18\u9332\u306E\u7D22\u5F15\u3068\u56FA\u5B9A\
  \u5F62\u5F0F\u306E\u5224\u5B9A"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-inflect-literal-dictionary-plurals-with-exceptions"></a>

## 例外辞書と優先順位付きの語尾規則で複数形を作る

英小文字の単語と例外の単複対応を与える。例外、子音+y、指定の語尾、その他の優先順で固定規則の複数形を返す。

- **API:** `inflect_deli_plural(s,irregular)`。英語一般を推定せず、末尾o/s/ch/sh/xにはesを付ける問題の限定規則。
- **根拠:** 例外の一致で終了し、それ以外の語では最後の一字か二字が決める互いに優先順のある分岐をそのまま適用すればよい。
- **計算量:** 語長N、例外数E、結果長Rで $O(N\log(E+2)+R)$ 時間、出力 $O(R)$ 空間。

<a id="text-validate-nested-capacity-token-records"></a>

## 符号付き入れ子表記の対応と直接子の重み和制約の検査

負整数をその絶対値を重みとする節点の開始、同じ正整数を終了とする非空列が与えられる。入れ子の対応が正しく、各節点の直接の子の重み和が自身の重みより小さいか判定する。

- **API:** `invalid_capacity_nesting_position(tokens)`。一つ閉じた後に次の外側容器を置ける。0は不可。
- **根拠:** 現在の親に子を入れる時にその容量だけ余裕を減らし、厳密不等式を壊せばその場で却下。閉じる時は直近の開きだけに対応する。残量で比較し子の合計のオーバーフローを避ける。
- **計算量:** $O(N)$ 時間、最大深さDで $O(D)$ 空間。

<a id="text-batch-reshelve-returned-titles-by-current-predecessor"></a>

## 返却された本を著者順で戻すための直前の本を順に求める

著者・書名で並ぶ蔵書と、貸出・返却・再配置の記録を与える。再配置のたび、返却置場の各本を正しく置くための直前の本を求める。

- **API:** `BatchedBookReshelving(author_title); borrow(t); return_book(t); shelve()`。書名は一意。貸出中・返却待ち・棚上の三状態を区別する。
- **根拠:** 固定の全順序に番号を付けて棚上と返却待ちを順序集合に分ける。小さい番号から挿入すれば、新しく戻した本も前方候補に含む正しい直前本が得られる。
- **計算量:** 蔵書N冊、返却待ちR冊で構築 $O(N\log N)$、貸出・返却 $O(\log N)$、再配置 $O(R\log N)$ の比較と文字列コピー費用。

<a id="text-index-document-lines-for-fixed-boolean-word-queries"></a>

## 単語照会の文書条件と表示行を分けて索引する

文書ごとの行列に対し、指定単語・両方・いずれか・不含を照会する。条件を満たす文書の該当行を、否定なら文書全行を求める。

- **API:** `TermDocumentLines(docs); query(op,a,b)`。英字を小文字化。ANDは同じ行でなく同じ文書に両方あればよい。指定の4形式のみ。
- **根拠:** 単語ごとの文書別行リストを作る。ANDは文書集合の積を先に取り、その各文書内では二つの語のいずれかを含む行を表示する。ORは文書ごと和、NOTは文書単位の補集合。
- **計算量:** 構築は総文字数L・文書数D・異語数Vで $O(L\log(V+D+1))$、照会は参照した投稿数Pと出力長Tに対して $O((D+P)\log(D+1)+T)$ に語検索を加える。

<a id="text-histogram-word-lengths-with-line-break-hyphenation"></a>

## 行末ハイフンでつながる語を含め英字数の分布を求める

複数行の文章で、語中のハイフンとアポストロフィを数えず、行末ハイフンは次行に繋ぐ。各語長が何回現れるかを求める。

- **API:** `joined_word_length_histogram(lines)`。英字以外は上記二記号を除き区切り。入力行そのものは改変しない。
- **根拠:** 進行中の語の英字数だけ保持する。行末でハイフンが残る場合以外は語を確定して頻度を増やすため、折り返した一語を二重に数えない。
- **計算量:** 総長L・異なる語長Hで $O(L\log(H+1))$ 時間、$O(H)$ 空間。

<a id="text-minimize-alternating-name-values-with-per-class-caps"></a>

## 母音・子音の交互列で評価値と辞書順を最小にする

英大文字の各値をAから周期9の1..9とし、母音・子音は別の使用上限を持つ。母音始まりの交互列で両群の総値を最小化し、同点で辞書最小にする。

- **API:** `least_alternating_name_by_letter_values(n,vowel_limit,consonant_limit)`。既定の一字当たりの上限は母音21回・子音5回。作れない長さは例外。
- **根拠:** スロット数は各群独立に固定され、より安い字に空きがあれば交換で改善する。同値は小さい字から詰めて採用し、選ばれた文字を群ごとに辞書順に並べる。
- **計算量:** 固定英字で $O(N\log(N+1))$ 時間、$O(N)$ 空間。

<a id="text-replay-fixed-target-letter-guess-record"></a>

## 文字の初出列における目標文字全充足・非目標文字数閾値の初到達判定

目標文字列の相異なる文字集合と入力文字列が与えられる。再出現した入力記号を無視し、目標文字が全て現れる時点と、目標外文字種数が上限に達する時点のどちらが先かを求める。

- **API:** `replay_literal_letter_guesses(word,guesses,limit)`。答え・履歴は両方明示される。推測の提案や未知語の復元はしない。
- **根拠:** 答えの異なる字と入力済みの字を別に記録し、新しい入力だけで残り種類数か外れ数を更新する。最初の終了条件成立時点で打ち切る。
- **計算量:** $O(N+G)$ 時間、バイト文字で $O(1)$ 補助空間。

<a id="text-create-keyword-in-context-title-index"></a>

## キーワードの出現ごとに前後の書名を示す索引を作る

書名一覧と除外語集合に対し、除外語でない各語の出現をキーワード順に並べ、その位置だけを大文字にした元書名を添える。

- **API:** `keyword_in_context_title_index(titles,lowercase_stop)`。同一キーワードでは書名の入力順、同じ書名内では出現順。バイト位置を返す。
- **根拠:** 各英字の連続区間は一つの候補。小文字化した語・書名番号・位置というキーで並べることで、同点条件を保ち、各出現を一度だけ強調できる。
- **計算量:** 出現数H・最大語長W・出力長T・入力長L・除外語数Dで $O(L\log(D+1)+WH\log(H+1)+T)$ 時間。

<a id="text-find-rows-agreeing-in-two-table-fields"></a>

## 表の異なる二行で一致する二列を証拠付きで検出する

文字列の長方形テーブルで、異なる二つの行と二つの列を取り、二行の値が両列でそれぞれ一致する例を求める。

- **API:** `find_repeated_pair_of_table_fields(table)`。空の値と同じ行内容も可。行全体の一致は必要としない。
- **根拠:** 各文字列を整数IDにし、列対を固定して行順に二つの値の組を記録する。同じ組が二度出ることと求める四箇所の一致は同値。
- **計算量:** 行R・列Cで $O(C^2 R\log(R+1))$ の整数比較に文字列辞書構築を加え、入力ID $O(RC)$ と各列対 $O(R)$ の作業領域。

<a id="text-minimize-width-of-overlapping-height-two-strips"></a>

## 二整数列の相対シフトで重なりの和を3以下とする最小外幅

各値が1または2の二整数列が与えられる。一方を整数だけ相対シフトし、重なる各位置の和が3以下になるようにする。両列の占める全幅の最小値を求める。

- **API:** `minimum_width_of_sliding_tooth_strips(a,b)`。反転不可。正のシフトは第2列を右へ動かす。
- **根拠:** 分離してただ接する配置より幅が長いシフトは不要。それらの間の各シフトで厚さ2同士の衝突がないことを検査し、外接区間長の最小を選ぶ。
- **計算量:** 長さN,Mで $O(NM+N+M)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/DocumentIndexesAndLiteralRecords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(inflect_deli_plural("city",{})=="cities");
    assert(!invalid_capacity_nesting_position({-7,-3,3,7}));
    assert(minimum_width_of_sliding_tooth_strips("212","121").width==3);
}
~~~
