#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DivisibilityAndPeriodEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DivisibilityAndPeriodEdits.hpp.html
#include "../math/SignedDecimalInteger.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>> uniform_by_nondivisible_overwrites(std::string_view s,char target){
    std::size_t n=s.size();using V=std::vector<std::size_t>;
    if(s.find_first_not_of(target)==s.npos)return V{};
    for(auto j=n;j>n/2;--j)if(s[j-1]==target)return V{j};
    if(n<3)return {};
    return V{n,n-1};
}
inline std::optional<std::string> least_word_with_divisible_frequencies(std::string_view s,std::size_t k){
    if(!k)throw std::invalid_argument("positive multiplicity required");
    std::array<std::size_t,26> freq{};
    for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase only");++freq[c-'a'];}
    if(s.size()%k)return {};
    // Track the number of partially filled groups and their occupancy without summing 26*k.
    std::size_t partial=0,occupied=0;
    for(auto f:freq)if(auto r=f%k){++partial;occupied+=r;}
    auto update=[&](std::size_t idx,bool inc){
        auto old=freq[idx]%k;
        occupied-=old;partial-=old!=0;
        if(inc)++freq[idx];else --freq[idx];
        auto r=freq[idx]%k;
        occupied+=r;partial+=r!=0;};
    if(!partial)return std::string(s);
    for(std::size_t i=s.size();i-- >0;){
        std::size_t old=s[i]-'a';update(old,false);
        for(std::size_t d=old+1;d<26;++d){
            update(d,true);std::size_t left=s.size()-1-i;
            // left+occupied <= N: occupied is a subset of the fixed prefix's length.
            if(partial<=(left+occupied)/k){
                std::size_t more=(left+occupied)-partial*k;
                std::string out(s.substr(0,i));out+=char('a'+d);out.append(more,'a');
                for(std::size_t j=0;j<26;++j)if(auto r=freq[j]%k)out.append(k-r,char('a'+j));
                return out;
            }
            update(d,false);
        }
    }
    return {};
}
inline std::optional<std::string> complete_all_balanced_windows(std::string s,std::size_t k){
    if(!k)throw std::invalid_argument("positive width required");
    if(s.find_first_not_of("01?")!=s.npos)throw std::invalid_argument("binary wildcard word required");
    if(k>s.size()){std::replace(s.begin(),s.end(),'?','0');return s;}
    if(k%2)return {};
    std::string pattern(k,'?');for(std::size_t i=0;i<s.size();++i)if(s[i]!='?'){
        char& t=pattern[i%k];if(t!='?'&&t!=s[i])return {};t=s[i];}
    auto z=static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'0'));
    if(z>k/2||static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'1'))>k/2)return {};
    for(char& c:pattern)if(c=='?'){c=z<k/2?'0':'1';z+=c=='0';}
    for(std::size_t i=0;i<s.size();++i)s[i]=pattern[i%k];
    return s;
}
inline std::vector<std::string> words_with_consecutive_lcps(const std::vector<std::size_t>& lengths,std::size_t output_cap=10'000'000){
    std::size_t w=lengths.empty()?0:*std::max_element(lengths.begin(),lengths.end());
    if(w==std::numeric_limits<std::size_t>::max()||lengths.size()>=output_cap/(w+1))throw std::length_error("LCP witness output budget");
    ++w;std::vector<std::string> a{std::string(w,'a')};
    for(auto k:lengths){std::string s=a.back();s[k]=s[k]=='a'?'b':'a';a.push_back(std::move(s));}
    return a;
}
inline std::string shortest_then_least_after_ten_deletions(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word required");
    auto l=s.find('1'),r=s.rfind('0');if(l==s.npos||r==s.npos||l>r)return std::string(s);
    std::string out(s.substr(0,l));out+='0';out+=s.substr(r+1);return out;
}
inline std::vector<std::size_t> erase_next_to_alphabet_predecessor(std::string_view s){
    if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase only");
    auto n=s.size();std::vector<std::size_t> pre(n),nxt(n),erased;
    for(std::size_t i=0;i<n;++i){pre[i]=i?i-1:n;nxt[i]=i+1;}
    std::vector<unsigned char> gone(n);for(char c='z';c>'a';--c){
        std::vector<std::size_t> q;
        auto eligible=[&](std::size_t i){return i<n&&!gone[i]&&s[i]==c&&
            ((pre[i]<n&&s[pre[i]]==c-1)||(nxt[i]<n&&s[nxt[i]]==c-1));};
        for(std::size_t i=0;i<n;++i)if(eligible(i))q.push_back(i);
        while(!q.empty()){auto i=q.back();q.pop_back();if(!eligible(i))continue;
            gone[i]=1;erased.push_back(i);auto l=pre[i],r=nxt[i];if(l<n)nxt[l]=r;if(r<n)pre[r]=l;
            if(eligible(l))q.push_back(l);
            if(eligible(r))q.push_back(r);
        }
    }
    return erased;
}
struct InfinitePrefixCount {bool unbounded;std::size_t finite_count;};
inline InfinitePrefixCount count_repeated_word_prefix_balance(std::string_view s,std::int64_t x){
    if(s.empty()||s.size()>static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))throw std::invalid_argument("nonempty bounded period required");
    std::int64_t delta=0;for(char c:s){if(c!='0'&&c!='1')throw std::invalid_argument("binary word required");delta+=c=='0'?1:-1;}
    std::int64_t p=0;std::size_t count=0;
    for(char c:s){if(!delta&&x==p)return {true,0};
        using U=std::uint64_t;
        if(delta>0&&x>=p&&(U(x)-U(p))%U(delta)==0)++count;
        if(delta<0&&x<=p&&(U(p)-U(x))%U(-delta)==0)++count;
        p+=c=='0'?1:-1;
    }
    return {false,count};
}
inline std::string least_decimal_periodic_ceiling(std::string_view s,std::size_t k){
    if(!k||k>s.size()||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("nonempty decimal and valid period required");
    std::string p(s.substr(0,k)),out(s.size(),'0');
    auto extend=[&](){for(std::size_t i=0;i<s.size();++i)out[i]=p[i%k];};extend();
    if(out<s){std::size_t i=k;while(i&&p[i-1]=='9')p[--i]='0';++p[i-1];extend();}
    return out;
}
inline std::string word_with_1337_subsequence_count(std::uint64_t n,std::size_t output_cap=100'000){
    using U=std::uint64_t;std::vector<std::size_t> js;
    // Every emitted 7 contributes C(j,2) where j is the number of preceding threes.
    if(!n)return {};
    if(output_cap<4)throw std::length_error("1337 output budget");
    auto fits=[](U j,U x){U a=j,b=j-1;if(j%2)a=j,b/=2;else a/=2;return !b||a<=x/b;};
    auto tri=[](U j){return j%2?j*((j-1)/2):(j/2)*(j-1);};
    while(n){U l=2,r=std::min<U>(output_cap,7'000'000'000ULL);
        while(l<r){auto m=l+(r-l+1)/2;if(fits(m,n))l=m;else r=m-1;}
        if(l>=output_cap-1||js.size()>=output_cap-1-static_cast<std::size_t>(js.empty()?l:js.front()))throw std::length_error("1337 output budget");
        js.push_back(static_cast<std::size_t>(l));n-=tri(l);}
    std::string out="1";std::size_t j=0;for(auto it=js.rbegin();it!=js.rend();++it){out.append(*it-j,'3');j=*it;out+='7';}
    return out;
}
struct MinimumDecimalSplit {std::size_t cut;std::string sum;};
inline std::optional<MinimumDecimalSplit> minimum_positive_decimal_split(std::string_view s){
    if(s.empty()||s[0]=='0'||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("canonical positive decimal required");
    auto n=s.size(),best_width=n;
    for(std::size_t i=1;i<n;++i)if(s[i]!='0')best_width=std::min(best_width,std::max(i,n-i));
    std::optional<MinimumDecimalSplit> out;
    for(std::size_t i=1;i<n;++i)if(s[i]!='0'&&std::max(i,n-i)-best_width<=1){
        auto value=(SignedDecimalInteger(s.substr(0,i))+SignedDecimalInteger(s.substr(i))).str();
        if(!out||value.size()<out->sum.size()||(value.size()==out->sum.size()&&value<out->sum))out=MinimumDecimalSplit{i,std::move(value)};
    }
    return out;
}
}
