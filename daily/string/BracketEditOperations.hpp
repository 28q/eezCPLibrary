#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BracketEditOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BracketEditOperations.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct BracketSlides {std::size_t swaps=0; std::vector<std::pair<std::size_t,std::size_t>> left_moves;};
// Pull '(' at from to position to via consecutive adjacent swaps. Indices are current.
inline std::optional<BracketSlides> balance_bracket_slides(std::string_view s) {
    BracketSlides out;std::size_t opens=0;
    for(std::size_t i=0;i<s.size();++i) {
        if(s[i]==')')continue;
        if(s[i]!='(')return std::nullopt;
        if(opens<s.size()/2 && i>2*opens){
            auto to=2*opens,d=i-to;
            if(d>std::numeric_limits<std::size_t>::max()-out.swaps)throw std::overflow_error("bracket swaps");
            out.swaps+=d;out.left_moves.emplace_back(i,to);
        }
        ++opens;
    }
    if(s.size()%2||opens!=s.size()/2)return std::nullopt;
    return out;
}
// Complete a word on (),[],{} with the fewest insertions; original bytes remain a subsequence.
inline std::optional<std::string> typed_bracket_insertions(std::string_view s,std::size_t max_n=300) {
    auto open=[](char c){return c=='('||c=='['||c=='{';};
    auto mate=[](char c){switch(c){case '(':return ')';case '[':return ']';case '{':return '}';case ')':return '(';case ']':return '[';default:return '{';}};
    for(auto c:s)if(!open(c)&&c!=')'&&c!=']'&&c!='}')return std::nullopt;
    auto n=s.size();if(n>max_n || n==std::numeric_limits<std::size_t>::max())throw std::length_error("typed bracket limit");
    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(n+1)),k=d;
    for(std::size_t l=n;l--;)for(auto r=l+1;r<=n;++r){
        d[l][r]=1+d[l+1][r];k[l][r]=r;
        if(open(s[l]))for(auto j=l+1;j<r;++j)if(s[j]==mate(s[l])&&d[l+1][j]+d[j+1][r]<d[l][r]){
            d[l][r]=d[l+1][j]+d[j+1][r];k[l][r]=j;
        }
    }
    std::string out;
    auto emit=[&](auto&& self,std::size_t l,std::size_t r)->void{
        if(l==r)return;
        auto j=k[l][r];if(j==r){if(open(s[l])){out+=s[l];out+=mate(s[l]);}else{out+=mate(s[l]);out+=s[l];}self(self,l+1,r);}
        else{out+=s[l];self(self,l+1,j);out+=s[j];self(self,j+1,r);}
    };emit(emit,0,n);return out;
}
// '*' may vanish or become either one bracket. Return actions per original byte;
// '.' denotes an unused wildcard. Minimize the number of nonempty wildcard choices.
inline std::optional<std::string> nullable_bracket_stars(std::string_view s) {
    std::vector<std::size_t> opens,stars;std::string out(s);
    for(std::size_t i=0;i<s.size();++i) {
        if(s[i]=='(')opens.push_back(i);
        else if(s[i]=='*'){stars.push_back(i);out[i]='.';}
        else if(s[i]==')'){
            if(!opens.empty())opens.pop_back();
            else if(!stars.empty()){out[stars.back()]='(';stars.pop_back();}
            else return std::nullopt;
        } else return std::nullopt;
    }
    while(!opens.empty()){if(stars.empty()||stars.back()<opens.back())return std::nullopt;
        out[stars.back()]=')';opens.pop_back();stars.pop_back();}
    return out;
}
// Repeatedly erase an ADJACENT "()" from P until reaching Q (which need not be balanced).
// Returns disjoint originally balanced blocks. Postorder erasure of each realizes the plan.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> adjacent_bracket_pair_erases(
        std::string_view p,std::string_view q,std::size_t cell_limit=20'000'000) {
    if(p.find_first_not_of("()")!=p.npos || q.find_first_not_of("()")!=q.npos || q.size()>p.size()||(p.size()-q.size())%2)return std::nullopt;
    if(p==q)return std::vector<std::pair<std::size_t,std::size_t>>{};
    const auto n=p.size(),m=q.size();
    if(n==std::numeric_limits<std::size_t>::max() || (n+1)>cell_limit/(m+1))throw std::length_error("bracket erase cell limit");
    std::vector<std::size_t> st,after(n);
    for(std::size_t i=0;i<n;++i)if(p[i]=='(')st.push_back(i);else if(!st.empty()){after[st.back()]=i+1;st.pop_back();}
    std::vector<char> go((n+1)*(m+1));go[n*(m+1)+m]='.';
    for(auto i=n;i--;)for(std::size_t j=0;j<=m;++j){
        if(j<m&&p[i]==q[j]&&go[(i+1)*(m+1)+j+1])go[i*(m+1)+j]='k';
        else if(after[i]&&go[after[i]*(m+1)+j])go[i*(m+1)+j]='e';
    }
    if(!go[0])return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> out;
    for(std::size_t i=0,j=0;i<n;)if(go[i*(m+1)+j]=='k'){++i;++j;}else{out.emplace_back(i,after[i]);i=after[i];}
    return out;
}
struct BracketInsertion {std::size_t before; char byte; std::size_t count;};
// Each '(' owns a CONSECUTIVE group of k ')' bytes. Insertions restore nesting.
// Runs are inserted before the indicated ORIGINAL index (n means append).
inline std::optional<std::vector<BracketInsertion>> closing_group_insertions(std::string_view s,std::size_t k) {
    if(!k || s.find_first_not_of("()")!=s.npos)return std::nullopt;
    std::vector<BracketInsertion> out;std::size_t depth=0,partial=0;
    for(std::size_t i=0;i<s.size();++i) {
        if(s[i]=='(') {
            if(partial){out.push_back({i,')',k-partial});partial=0;--depth;}
            ++depth;
        }else{
            if(!depth){out.push_back({i,'(',1});depth=1;}
            if(++partial==k){partial=0;--depth;}
        }
    }
    if(partial){out.push_back({s.size(),')',k-partial});--depth;}
    // Split extremely long tails into chunks whose counts fit size_t.
    const auto groups=std::numeric_limits<std::size_t>::max()/k;
    while(depth){auto t=std::min(depth,groups);out.push_back({s.size(),')',t*k});depth-=t;}
    return out;
}
} // namespace eez::daily
