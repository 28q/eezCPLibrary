#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalDigitEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DecimalDigitEdits.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "LexicographicSubsequence.hpp"

namespace eez::daily {

// Keep a canonical nonnegative decimal subsequence (zero must be just "0").
inline std::optional<std::size_t> erase_digits_to_multiple(std::string_view p,unsigned m,std::size_t work=50'000'000){
    if(!m||p.find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("digits or modulus");
    if(m>1'000'000||p.size()>work/m)throw std::length_error("remainder DP cap");
    std::vector<std::size_t>d(m);bool zero=false;
    for(char c:p){unsigned x=c-'0';auto nx=d;if(x)nx[x%m]=std::max<std::size_t>(1,nx[x%m]);else zero=true;
        for(unsigned r=0;r<m;r++){if(d[r]){auto t=(10*r+x)%m;nx[t]=std::max(nx[t],d[r]+1);}} d.swap(nx);}
    auto best=std::max(d[0],std::size_t(zero));if(!best)return std::nullopt;return p.size()-best;
}
// Apply the supplied single digit map to every byte of at most ONE contiguous interval.
struct DigitPatch {std::string value;std::size_t begin,end;};
inline DigitPatch maximize_digit_mapping_patch(std::string_view p,std::string_view map){
    if(map.size()!=10||map.find_first_not_of("0123456789")!=map.npos||p.find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("digit map");
    DigitPatch out{std::string(p),0,0};std::size_t i=0;while(i<p.size()&&map[p[i]-'0']<=p[i])++i;
    if(i==p.size())return out;
    out.begin=i;while(i<p.size()&&map[p[i]-'0']>=p[i]){out.value[i]=map[p[i]-'0'];++i;}out.end=i;return out;
}
// Insert one decimal digit into a canonical positive/negative text to maximize its numerical value.
// Zero padding is allowed in THE RESULT; sign is kept. Return the maximizing literal text.
inline std::string maximize_signed_digit_insert(std::string_view p,char digit){
    const bool neg=!p.empty()&&p[0]=='-';auto start=std::size_t(neg);
    if(digit<'0'||digit>'9'||p.size()==start||p.substr(start).find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("signed decimal text");
    std::size_t i=start;while(i<p.size()&&(neg?p[i]<=digit:p[i]>=digit))++i;
    std::string out(p);out.insert(i,1,digit);return out;
}
// Phases 0..9 cyclically, replace each adjacent d,(d+1)%10 by (d+2)%10,
// exhausting that digit before advancing. Stop when a whole cycle does nothing.
inline std::string silly_digit_substitutions(std::string_view p){
    if(p.find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("not digits");
    auto n=p.size();std::string s(p);std::vector<std::size_t> before(n),after(n);std::array<std::vector<std::size_t>,10>b;
    for(std::size_t i=0;i<n;++i){before[i]=i?i-1:n;after[i]=i+1;}
    auto notify=[&](std::size_t i){if(i<n&&s[i]!='#'&&after[i]<n){auto c=s[i]-'0';if(s[after[i]]-'0'==(c+1)%10)b[c].push_back(i);}};
    for(std::size_t i=0;i<n;i++)notify(i);
    bool changed=true;while(changed){changed=false;for(int c=0;c<10;c++)while(!b[c].empty()){
        auto i=b[c].back();b[c].pop_back();auto j=after[i];if(s[i]-'0'!=c||j==n||s[j]-'0'!=(c+1)%10)continue;
        s[i]=char('0'+(c+2)%10);s[j]='#';after[i]=after[j];if(after[i]<n)before[after[i]]=i;
        notify(before[i]);notify(i);changed=true;
    }}
    std::string ans;for(std::size_t i=0;i<n;i=after[i])ans+=s[i];return ans;
}
// Lexicographically smallest shortest allowed-digit suffix making the whole text divisible.
inline std::optional<std::string> append_digits_to_multiple(std::string_view p,unsigned m,std::string_view allowed){
    if(!m||p.empty()||p.find_first_not_of("0123456789")!=p.npos||allowed.find_first_not_of("0123456789")!=allowed.npos)throw std::invalid_argument("digits/modulus");
    if(m>1'000'000)throw std::length_error("remainder BFS cap");
    std::array<bool,10> has{};for(char c:allowed)has[c-'0']=true;unsigned start=0;for(char c:p)start=(10*start+unsigned(c-'0'))%m;
    std::vector<int> prev(m,-1);std::vector<char> by(m);std::queue<unsigned> work;prev[start]=int(start);work.push(start);
    while(prev[0]<0&&!work.empty()){auto r=work.front();work.pop();for(unsigned x=0;x<=9;x++)if(has[x]){auto t=(10*r+x)%m;
        if(prev[t]<0){prev[t]=int(r);by[t]=char('0'+x);work.push(t);}}}
    if(prev[0]<0)return std::nullopt;
    std::string suffix;for(auto r=0u;r!=start;r=unsigned(prev[r]))suffix.push_back(by[r]);std::reverse(suffix.begin(),suffix.end());return suffix;
}
} // namespace eez::daily
