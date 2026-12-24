#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeEditOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeEditOperations.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "Manacher.hpp"

namespace eez::daily {

struct MonoPalindromeErase { unsigned char byte=0;std::vector<std::size_t> erased; };
// Choose ONE literal byte; only occurrences of that byte may be deleted.
inline std::optional<MonoPalindromeErase> mono_palindrome_erase(std::string_view s) {
    auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;
    if(h==n/2)return MonoPalindromeErase{};
    std::optional<MonoPalindromeErase> best;
    for(unsigned char c:{static_cast<unsigned char>(s[h]),static_cast<unsigned char>(s[n-1-h])}){
        MonoPalindromeErase out{c,{}};std::size_t l=0,r=n;
        while(r-l>1) {
            if(s[l]==s[r-1]){++l;--r;}
            else if(static_cast<unsigned char>(s[l])==c)out.erased.push_back(l++);
            else if(static_cast<unsigned char>(s[r-1])==c)out.erased.push_back(--r);
            else break;
        }
        if(r-l<=1 && (!best||out.erased.size()<best->erased.size()))best=std::move(out);
    }
    return best;
}
// Erase any nonempty contiguous palindrome; count the fewest erasures to empty.
inline std::size_t palindrome_block_erases(std::string_view s,std::size_t max_n=400){
    auto n=s.size();if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error("palindrome erase limit");
    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(n+1));
    for(auto l=n;l--;)for(auto r=l+1;r<=n;++r){d[l][r]=1+d[l+1][r];
        for(auto j=l+1;j<r;++j)if(s[l]==s[j])d[l][r]=std::min(d[l][r],std::max<std::size_t>(1,d[l+1][j])+d[j+1][r]);
    }
    return d[0][n];
}
struct PalindromeParts {std::size_t changes;std::string word;std::vector<std::size_t> ends;};
// Fewest byte substitutions producing EXACTLY k nonempty palindromic pieces.
inline std::optional<PalindromeParts> substitute_palindrome_parts(std::string_view s,std::size_t k,std::size_t max_n=360) {
    const auto n=s.size();if(!k||k>n){if(!n&&!k)return PalindromeParts{};return std::nullopt;}
    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error("palindrome partition limit");
    std::vector<std::vector<std::size_t>> change(n+1,std::vector<std::size_t>(n+1));
    for(std::size_t l=n;l--;)for(auto r=l+2;r<=n;++r)change[l][r]=change[l+1][r-1]+(s[l]!=s[r-1]);
    std::vector<std::vector<std::size_t>> prev(k+1,std::vector<std::size_t>(n+1));
    std::vector<std::size_t> d(n+1,n);d[0]=0;
    for(std::size_t t=1;t<=k;t++){std::vector<std::size_t> nd(n+1,n);
        for(auto r=t;r<=n;++r)for(auto l=t-1;l<r;++l)if(d[l]<n&&d[l]+change[l][r]<nd[r]){nd[r]=d[l]+change[l][r];prev[t][r]=l;}
        d.swap(nd);
    }
    PalindromeParts out{d[n],std::string(s),std::vector<std::size_t>(k)};
    for(auto r=n,t=k;t;--t){const auto l=prev[t][r];out.ends[t-1]=r;
        for(std::size_t j=0;j<(r-l)/2;j++)out.word[r-1-j]=out.word[l+j];
        r=l;
    }return out;
}
// Delete one shortest [l,r) so the others, WITHOUT reordering, read as a palindrome.
inline std::pair<std::size_t,std::size_t> palindrome_gap_erase(std::string_view s) {
    const auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;
    if(h==n/2)return {0,0};
    Manacher pal(s);std::pair<std::size_t,std::size_t> best{0,n};
    auto take=[&](std::size_t l,std::size_t r){if(r-l<best.second-best.first)best={l,r};};
    auto check=[&](std::size_t a,std::size_t b){
        // The untouched inner palindrome is [a,b); compare its center against the original center.
        if(a<=n-b && a<=h)take(b,n-a);
        if(n-b<=a && n-b<=h)take(n-b,a);
    };
    for(std::size_t i=0;i<n;i++){auto u=pal.odd()[i],v=pal.even()[i];check(i-(u-1),i+u);check(i-v,i+v);}
    return best;
}
// Merge all occurrences of x into y in one move; goal is ANY palindrome.
inline std::vector<std::pair<unsigned char,unsigned char>> palindrome_letter_merges(std::string_view s){
    std::array<unsigned,256> par;std::iota(par.begin(),par.end(),0u);
    auto root=[&](unsigned c){while(par[c]!=c){par[c]=par[par[c]];c=par[c];}return c;};
    std::vector<std::pair<unsigned char,unsigned char>> out;
    for(std::size_t i=0;i<s.size()/2;i++){
        auto a=root(static_cast<unsigned char>(s[i])),b=root(static_cast<unsigned char>(s[s.size()-1-i]));
        if(a!=b){auto hi=std::max(a,b),lo=std::min(a,b);par[hi]=lo;
            out.emplace_back(static_cast<unsigned char>(hi),static_cast<unsigned char>(lo));}
    }return out;
}
} // namespace eez::daily
