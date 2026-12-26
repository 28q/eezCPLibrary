#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionAndBrackets.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionAndBrackets.hpp.html
#include "Manacher.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
// One fixed-length word at distance <=1 from every supplied byte word.
inline std::optional<std::string> one_mismatch_consensus(const std::vector<std::string>& a) {
    if(a.empty())return std::string();
    for(const auto& w:a)if(w.size()!=a[0].size())throw std::invalid_argument("unequal lengths");
    auto valid=[&](const std::string& x){for(const auto& w:a){
        int d=0;for(std::size_t i=0;i<x.size();++i)if(w[i]!=x[i]&&++d>1)return false;}return true;};
    for(const auto& w:a){std::vector<std::size_t> bad;
        for(std::size_t i=0;i<w.size();++i)if(w[i]!=a[0][i]){if(bad.size()==2)return {};bad.push_back(i);}
        if(bad.size()==2){for(auto p:bad){auto x=a[0];x[p]=w[p];if(valid(x))return x;}return {};}
    }
    return a[0];
}

// Shortest balanced parentheses word containing both inputs as subsequences.
// Compact predecessor flags make memory proportional to visited-state capacity.
inline std::string shortest_balanced_common_superword(std::string_view a,std::string_view b,
                                                       std::size_t state_cap=32000000) {
    auto check=[](std::string_view w){for(char c:w)if(c!='('&&c!=')')throw std::invalid_argument("parenthesis required");};
    check(a);check(b);
    auto max=std::numeric_limits<std::uint32_t>::max();
    if(a.size()>=max||b.size()>=max-a.size())throw std::length_error("state dimensions");
    auto height=a.size()+b.size()+1, cols=b.size()+1,rows=a.size()+1;
    state_cap=std::min<std::size_t>(state_cap,max);
    if(cols>state_cap/height||rows>state_cap/(cols*height))throw std::length_error("state budget exceeded");
    auto index=[&](auto i,auto j,auto h){return std::uint32_t((i*cols+j)*height+h);};
    auto src=index(0,0,0),end=index(a.size(),b.size(),0);
    std::vector<unsigned char> parent(rows*cols*height,255);parent[src]=0;
    std::vector<std::uint32_t> q{src};
    for(std::size_t it=0;parent[end]==255&&it<q.size();++it){
        auto at=q[it];std::size_t i=(at/height)/cols,j=(at/height)%cols,h=at%height;
        for(int open=0;open<=1;++open){
            if((open&&h+1==height)||(!open&&!h))continue;
            char c=open?'(':')';bool x=i<a.size()&&a[i]==c,y=j<b.size()&&b[j]==c;
            auto next=index(i+x,j+y,open?h+1:h-1);
            if(parent[next]!=255)continue;
            parent[next]=static_cast<unsigned char>(open+2*x+4*y);q.push_back(next);
        }
    }
    std::string out;std::size_t i=a.size(),j=b.size(),h=0;
    while(i||j||h){auto f=parent[index(i,j,h)];bool open=f&1;
        out+=open?'(':')';i-=bool(f&2);j-=bool(f&4);h=open?h-1:h+1;}
    std::reverse(out.begin(),out.end());return out;
}

// a^k b^m a^k subsequence, allowing either exponent to be zero.
inline std::size_t longest_three_block_mirror(std::string_view s) {
    std::array<std::vector<std::size_t>,256> pos;std::array<std::size_t,256> total{};
    for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned char>(s[i]);pos[c].push_back(i);++total[c];}
    auto best=*std::max_element(total.begin(),total.end());
    for(const auto& p:pos)if(p.size()>=2){
        auto count=total;std::size_t l=0,r=s.size();
        for(std::size_t k=1;k<=p.size()/2;++k){
            while(l<=p[k-1])--count[static_cast<unsigned char>(s[l++])];
            while(r>p[p.size()-k])--count[static_cast<unsigned char>(s[--r])];
            best=std::max(best,2*k+*std::max_element(count.begin(),count.end()));
        }
    }
    return best;
}

// Colour matched pairs so each colour is balanced and maximum depth is minimum.
inline std::vector<std::size_t> balanced_depth_groups(std::string_view s,std::size_t groups) {
    if(!groups)throw std::invalid_argument("zero groups");
    std::size_t depth=0;std::vector<std::size_t> ans;ans.reserve(s.size());
    for(char c:s){if(c=='('){ans.push_back(depth%groups);++depth;}
        else if(c==')'&&depth){--depth;ans.push_back(depth%groups);}
        else throw std::invalid_argument("not balanced");}
    if(depth)throw std::invalid_argument("unclosed parentheses");
    return ans;
}

// May exchange any two letters in the collection, including within a word.
inline std::size_t max_palindromes_after_word_swaps(const std::vector<std::string>& words) {
    std::array<bool,256> odd{};std::size_t pairs=0;std::vector<std::size_t> cost;
    for(const auto& w:words){cost.push_back(w.size()/2);for(unsigned char c:w){pairs+=odd[c];odd[c]=!odd[c];}}
    std::sort(cost.begin(),cost.end());std::size_t k=0;
    for(auto c:cost){if(c>pairs)break;pairs-=c;++k;}return k;
}

class CaseVowelDictionary {
    std::map<std::string,std::string> exact_,lower_,vowels_;
    static std::pair<std::string,std::string> keys(std::string_view w){
        std::string l(w);for(auto& c:l){if('A'<=c&&c<='Z')c=char(c-'A'+'a');
            else if(!(c>='a'&&c<='z'))throw std::invalid_argument("ASCII letters required");}
        auto v=l;for(auto& c:v)if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u')c='*';
        return {std::move(l),std::move(v)};
    }
public:
    explicit CaseVowelDictionary(const std::vector<std::string>& words) {
        for(auto& w:words){auto [l,v]=keys(w);exact_.try_emplace(w,w);lower_.try_emplace(l,w);vowels_.try_emplace(v,w);}
    }
    std::optional<std::string> lookup(std::string_view w) const {
        auto [l,v]=keys(w);
        if(auto it=exact_.find(std::string(w));it!=exact_.end())return it->second;
        if(auto it=lower_.find(l);it!=lower_.end())return it->second;
        if(auto it=vowels_.find(v);it!=vowels_.end())return it->second;
        return {};
    }
};

// Fixed contest grammar: // to the end of line; /* until */ ; no quoted strings,
// escaping, or nested block comments. Join across block comments, omit empty lines.
inline std::vector<std::string> erase_literal_comment_lines(const std::vector<std::string>& lines) {
    std::vector<std::string> out;std::string pending;bool block=false;
    for(const auto& s:lines){
        if(s.find('\n')!=s.npos)throw std::invalid_argument("one source line per element");
        for(std::size_t i=0;i<s.size();++i){char c=s[i],n=i+1<s.size()?s[i+1]:'\0';
            if(block){if(c=='*'&&n=='/'){block=false;++i;}}
            else if(c=='/'&&n=='/')break;
            else if(c=='/'&&n=='*'){block=true;++i;}
            else pending+=c;
        }
        if(!block&&!pending.empty()){out.push_back(std::move(pending));pending.clear();}
    }
    if(block)throw std::invalid_argument("unclosed block comment");
    return out;
}

inline std::vector<std::pair<std::size_t,std::size_t>>
pack_long_palindromic_spans(std::string_view s,std::size_t k) {
    if(!k)throw std::invalid_argument("positive minimum length required");
    if(k>s.size())return {};
    Manacher m(s);std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t start=0;
    for(std::size_t r=k;r<=s.size();++r){
        if(r-start>=k&&m.is_palindrome(r-k,r)){out.emplace_back(r-k,r);start=r;}
        else if(r-start>k&&m.is_palindrome(r-k-1,r)){out.emplace_back(r-k-1,r);start=r;}
    }
    return out;
}

inline std::size_t max_disjoint_letter_word_concat(const std::vector<std::string>& words,std::size_t cap=22) {
    std::vector<std::uint32_t> allowed;
    for(const auto& w:words){std::uint32_t mask=0;bool good=true;
        for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument("lowercase letters required");
            auto bit=std::uint32_t(1)<<(c-'a');good&=!(mask&bit);mask|=bit;}
        if(good&&mask)allowed.push_back(mask);}
    std::sort(allowed.begin(),allowed.end());allowed.erase(std::unique(allowed.begin(),allowed.end()),allowed.end());
    if(allowed.size()>cap)throw std::length_error("subset budget exceeded");
    auto solve=[&](auto&& self,std::size_t i,std::uint32_t mask)->int{
        int best=std::popcount(mask);
        // Any successful recursion takes at least one new letter: depth <= 26.
        for(;i<allowed.size();++i)if(!(mask&allowed[i]))best=std::max(best,self(self,i+1,mask|allowed[i]));
        return best;};
    return std::size_t(solve(solve,0,0));
}

// Minimum length-k word obtainable by repeatedly dropping the last character or
// doubling a nonempty word. Keep the extremal periodic prefix while scanning once.
inline std::string minimum_doubled_truncated_word(std::string_view s,std::size_t k) {
    if(!k)return {};
    if(s.empty())throw std::invalid_argument("nonempty seed required");
    std::size_t best=1;
    // Once [0,i) is fixed, a smaller next byte beats the incumbent periodic
    // extension; a larger one disqualifies ALL longer prefixes. An equal one
    // never makes this prefix better than the incumbent (whose primitive root
    // is lexicographically maximal among its own nontrivial rotations).
    for(std::size_t i=1;i<std::min(s.size(),k);++i){
        auto x=static_cast<unsigned char>(s[i]),y=static_cast<unsigned char>(s[i%best]);
        if(x<y)best=i+1;else if(x>y)break;
    }
    std::string out(k,' ');for(std::size_t i=0;i<k;++i)out[i]=s[i%best];return out;
}
} // namespace eez::daily
