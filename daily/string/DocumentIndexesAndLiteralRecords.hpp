#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentIndexesAndLiteralRecords.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DocumentIndexesAndLiteralRecords.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>
namespace eez::daily {
inline std::string inflect_deli_plural(std::string s,const std::map<std::string,std::string>& irregular){
    if(s.empty()||s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase word");
    if(auto it=irregular.find(s);it!=irregular.end())return it->second;
    if(s.size()>=2&&s.back()=='y'&&std::string_view("aeiou").find(s[s.size()-2])==s.npos){s.pop_back();return s+"ies";}
    for(auto ending:{"o","s","ch","sh","x"})if(s.ends_with(ending))return s+"es";
    return s+"s";
}
inline std::optional<std::size_t> invalid_capacity_nesting_position(const std::vector<std::int64_t>& tokens){
    using U=std::uint64_t;std::vector<std::pair<U,U>> open;for(std::size_t i=0;i<tokens.size();++i){auto x=tokens[i];if(!x)return i;
        if(x<0){U mag=U(0)-static_cast<U>(x);if(!open.empty()){auto&[size,remaining]=open.back();(void)size;if(mag>=remaining)return i;remaining-=mag;}open.emplace_back(mag,mag);}
        else{if(open.empty()||open.back().first!=U(x))return i;open.pop_back();}}
    if(tokens.empty()||!open.empty())return tokens.size();
    return std::nullopt;
}
struct ShelfPlacement { std::string title;std::optional<std::string> after; };
class BatchedBookReshelving {
    std::vector<std::string>title_;std::map<std::string,std::size_t>id_;std::vector<unsigned char>state_;std::set<std::size_t> shelf_,pending_;
public:
    explicit BatchedBookReshelving(std::vector<std::pair<std::string,std::string>> author_title){std::sort(author_title.begin(),author_title.end());for(auto&[a,t]:author_title){(void)a;auto i=title_.size();if(!id_.emplace(t,i).second)throw std::invalid_argument("duplicate title");title_.push_back(t);state_.push_back(0);shelf_.insert(i);}}
    void borrow(const std::string&t){auto i=id_.at(t);if(state_[i]!=0)throw std::invalid_argument("not shelved");shelf_.erase(i);state_[i]=1;}
    void return_book(const std::string&t){auto i=id_.at(t);if(state_[i]!=1)throw std::invalid_argument("not borrowed");pending_.insert(i);state_[i]=2;}
    std::vector<ShelfPlacement> shelve(){std::vector<ShelfPlacement> out;for(auto i:pending_){auto it=shelf_.insert(i).first;std::optional<std::string> prev;if(it!=shelf_.begin())prev=title_[*std::prev(it)];out.push_back({title_[i],prev});state_[i]=0;}pending_.clear();return out;}
};
enum class TermDocumentQuery { contains,both,either,excludes };
class TermDocumentLines {
    using Z=std::size_t;using Posting=std::map<Z,std::vector<Z>>;
    std::map<std::string,Posting> postings_;std::vector<Z> counts_;
    static char letter(char c){if(c>='A'&&c<='Z')return char(c-'A'+'a');if(c>='a'&&c<='z')return c;return 0;}
public:
    explicit TermDocumentLines(const std::vector<std::vector<std::string>>& docs){for(Z i=0;i<docs.size();++i){counts_.push_back(docs[i].size());for(Z j=0;j<docs[i].size();++j){std::string w;auto commit=[&]{if(w.empty())return;auto&v=postings_[w][i];if(v.empty()||v.back()!=j)v.push_back(j);w.clear();};for(char c:docs[i][j]){char l=letter(c);if(l)w+=l;else commit();}commit();}}}
    Posting query(TermDocumentQuery op,std::string a,std::string b="")const{
        const Posting empty;auto find=[&](std::string w)->const Posting&{if(w.empty())throw std::invalid_argument("term");for(char&c:w){c=letter(c);if(!c)throw std::invalid_argument("nonletter term");}auto it=postings_.find(w);return it==postings_.end()?empty:it->second;};auto&A=find(std::move(a));if(op==TermDocumentQuery::contains)return A;Posting out;
        if(op==TermDocumentQuery::excludes){for(Z i=0;i<counts_.size();++i)if(!A.contains(i)){auto&v=out[i];for(Z j=0;j<counts_[i];++j)v.push_back(j);}return out;}
        auto&B=find(std::move(b));if(op==TermDocumentQuery::either)out=B;
        for(const auto&[i,v]:A){auto it=B.find(i);if(it==B.end()){if(op==TermDocumentQuery::either)out[i]=v;}else{std::vector<Z> merged;std::set_union(v.begin(),v.end(),it->second.begin(),it->second.end(),std::back_inserter(merged));out[i]=std::move(merged);}}return out;
    }
};
inline std::map<std::size_t,std::size_t> joined_word_length_histogram(const std::vector<std::string>& lines){
    std::map<std::size_t,std::size_t> out;std::size_t n=0;auto finish=[&]{if(n){++out[n];n=0;}};for(const auto&s:lines){for(char c:s){if((c>='a'&&c<='z')||(c>='A'&&c<='Z'))++n;else if(c!='-'&&c!='\'')finish();}if(s.empty()||s.back()!='-')finish();}finish();return out;
}
inline std::string least_alternating_name_by_letter_values(std::size_t n,std::size_t vowel_limit=21,std::size_t consonant_limit=5){
    if(n==std::numeric_limits<std::size_t>::max())throw std::length_error("name length");
    auto choose=[](std::string_view allowed,std::size_t needed,std::size_t cap){std::string chars(allowed),out;std::sort(chars.begin(),chars.end(),[](char a,char b){return std::pair((a-'A')%9,a)<std::pair((b-'A')%9,b);});for(char c:chars){auto k=std::min(needed,cap);out.append(k,c);needed-=k;}if(needed)throw std::invalid_argument("insufficient letter capacity");std::sort(out.begin(),out.end());return out;};
    auto v=choose("AEIOU",(n+1)/2,vowel_limit),c=choose("BCDFGHJKLMNPQRSTVWXYZ",n/2,consonant_limit);std::string out;for(std::size_t i=0;i<n;++i)out+=i%2?c[i/2]:v[i/2];return out;
}
enum class LiteralGuessResult { complete, exhausted, unfinished };
struct LiteralGuessReplay { LiteralGuessResult result;std::size_t processed,misses; };
inline LiteralGuessReplay replay_literal_letter_guesses(std::string_view word,std::string_view guesses,std::size_t limit=7){
    if(!limit){throw std::invalid_argument("positive miss limit");}std::array<bool,256>need{},tried{};std::size_t left=0,miss=0;
    for(unsigned char c:word){if(!need[c]){need[c]=true;++left;}}
    if(!left)return {LiteralGuessResult::complete,0,0};
    for(std::size_t i=0;i<guesses.size();++i){auto c=static_cast<unsigned char>(guesses[i]);if(tried[c])continue;tried[c]=true;if(need[c]){if(!--left)return {LiteralGuessResult::complete,i+1,miss};}else if(++miss==limit)return {LiteralGuessResult::exhausted,i+1,miss};}return {LiteralGuessResult::unfinished,guesses.size(),miss};
}
struct ContextKeywordHit { std::size_t title,begin,end;std::string line; };
inline std::vector<ContextKeywordHit> keyword_in_context_title_index(const std::vector<std::string>& titles,const std::set<std::string>& lowercase_stop){
    using Z=std::size_t;std::vector<std::tuple<std::string,Z,Z,Z>> hits;auto lower=[](char c){return c>='A'&&c<='Z'?char(c-'A'+'a'):c;};std::vector<std::string> plain=titles;for(Z j=0;j<plain.size();++j){auto&s=plain[j];std::transform(s.begin(),s.end(),s.begin(),lower);for(Z i=0;i<s.size();){if(s[i]<'a'||s[i]>'z'){++i;continue;}Z e=i+1;while(e<s.size()&&s[e]>='a'&&s[e]<='z')++e;auto w=s.substr(i,e-i);if(!lowercase_stop.contains(w))hits.emplace_back(std::move(w),j,i,e);i=e;}}
    std::sort(hits.begin(),hits.end());std::vector<ContextKeywordHit> out;for(auto&[w,j,l,r]:hits){(void)w;auto s=plain[j];for(Z i=l;i<r;++i)s[i]=char(s[i]-'a'+'A');out.push_back({j,l,r,std::move(s)});}return out;
}
struct RepeatedFieldPair { std::size_t row1,row2,col1,col2; };
inline std::optional<RepeatedFieldPair> find_repeated_pair_of_table_fields(const std::vector<std::vector<std::string>>& t){
    if(t.empty()){return std::nullopt;}std::size_t m=t[0].size();std::map<std::string,std::size_t>id;std::vector<std::vector<std::size_t>> v;for(const auto&row:t){if(row.size()!=m)throw std::invalid_argument("ragged records");v.emplace_back();for(auto&x:row){auto it=id.emplace(x,id.size()).first;v.back().push_back(it->second);}}
    for(std::size_t i=0;i<m;++i){for(std::size_t j=i+1;j<m;++j){std::map<std::pair<std::size_t,std::size_t>,std::size_t> seen;for(std::size_t r=0;r<t.size();++r){auto [it,ok]=seen.emplace(std::pair(v[r][i],v[r][j]),r);if(!ok)return RepeatedFieldPair{it->second,r,i,j};}}}return std::nullopt;
}
struct TeethStripFit { std::int64_t shift;std::size_t width; };
inline TeethStripFit minimum_width_of_sliding_tooth_strips(std::string_view a,std::string_view b){
    if(a.size()>std::size_t(std::numeric_limits<int>::max())||b.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("strip");
    if(a.find_first_not_of("12")!=a.npos||b.find_first_not_of("12")!=b.npos)throw std::invalid_argument("height 1 or 2");
    std::int64_t n=a.size(),m=b.size();TeethStripFit best{n,std::size_t(n+m)};for(std::int64_t d=-m;d<=n;++d){bool valid=true;for(auto i=std::max<std::int64_t>(0,d);i<std::min(n,d+m);++i)if(a[std::size_t(i)]=='2'&&b[std::size_t(i-d)]=='2'){valid=false;break;}auto width=std::size_t(std::max(n,d+m)-std::min<std::int64_t>(0,d));if(valid&&width<best.width)best={d,width};}return best;
}
}
