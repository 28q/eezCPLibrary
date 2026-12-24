#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalWordAssembly.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DecimalWordAssembly.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "LexicographicSubsequence.hpp"
#include "../math/SignedDecimalInteger.hpp"

namespace eez::daily {

// Split a digit word into positive canonical decimal integers in nondecreasing order.
inline std::uint64_t nondecreasing_decimal_splits(std::string_view p,std::uint64_t mod,std::size_t max_n=1400){
    if(!mod||p.find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("digits or modulus");
    const auto n=p.size(),lim=std::numeric_limits<std::size_t>::max();if(!n)return 1%mod;
    if(n>max_n||n==lim||n+1>lim/(n+1))throw std::length_error("partition table cap");
    const auto w=n+1;std::vector<std::size_t>lcp(w*w);std::vector<std::uint64_t> pref(w*w);
    for(auto i=n;i--;)for(auto j=n;j--;)if(p[i]==p[j])lcp[i*w+j]=1+lcp[(i+1)*w+j+1];
    for(std::size_t r=1;r<=n;r++)for(std::size_t len=1;len<=r;len++){
        std::size_t l=r-len;std::uint64_t v=0;
        if(p[l]!='0'){if(!l)v=1%mod;else{std::size_t cap=std::min(l,len-1);
            if(l>=len){auto same=std::min(len,lcp[(l-len)*w+l]);if(same==len||p[l-len+same]<p[l+same])cap=len;}
            v=pref[l*w+cap];}}
        auto prev=pref[r*w+len-1];pref[r*w+len]=prev>=mod-v?prev-(mod-v):prev+v;
    }
    return pref[n*w+n];
}
// Extend each positive canonical decimal by appending digits so the list is strictly increasing.
inline std::vector<std::string> increasing_append_sort(const std::vector<std::string_view>& words){
    std::vector<std::string> out;
    for(auto p:words){
        if(p.empty()||p[0]=='0'||p.find_first_not_of("0123456789")!=p.npos)throw std::invalid_argument("non-positive or padded input");
        std::string s(p);
        if(!out.empty()&&s.size()<=out.back().size()){
            const auto& prev=out.back();auto n=prev.size();const auto cmp=s.compare(0,s.size(),prev,0,s.size());
            if(cmp>0)s.append(n-s.size(),'0');
            else if(cmp<0)s.append(n-s.size()+1,'0');
            else {auto j=n;while(j>p.size()&&prev[j-1]=='9')--j;
                if(j==p.size())s.append(n-p.size()+1,'0');
                else {s=prev;++s[j-1];std::fill(s.begin()+j,s.end(),'0');}}
        }
        out.push_back(std::move(s));
    }return out;
}
// Pick a total of k digits from P and Q, preserving each order, then stably interleave.
inline std::optional<std::string> maximum_two_source_number(std::string_view p,std::string_view q,std::size_t k){
    if(p.find_first_not_of("0123456789")!=p.npos||q.find_first_not_of("0123456789")!=q.npos)throw std::invalid_argument("not digits");
    const auto low=k>q.size()?k-q.size():0,high=std::min(k,p.size());if(low>high)return std::nullopt;
    auto take=[](std::string_view s,std::size_t n){auto ix=lexicographic_subsequence_indices(s,n,std::greater<char>());std::string t;for(auto i:*ix)t+=s[i];return t;};
    std::string best;
    for(auto n=low;;++n){auto a=take(p,n),b=take(q,k-n);std::string_view u=a,v=b;std::string merged;
        while(!u.empty()||!v.empty()){auto& w=(v.empty()||(!u.empty()&&u>v))?u:v;merged+=w.front();w.remove_prefix(1);}
        best=std::max(best,merged);if(n==high)break;
    }return best;
}
// Insert separators so every term after the first two is their sum. No padded terms.
inline std::optional<std::vector<std::size_t>> additive_decimal_split(std::string_view s,std::size_t max_n=400){
    if(s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("not digits");
    const auto n=s.size();if(n>max_n)throw std::length_error("additive split length limit");
    for(std::size_t l=1;l<n;++l){if(l>1&&s[0]=='0')break;
        for(std::size_t r=l+1;r<n;++r){if(r>l+1&&s[l]=='0')break;
            SignedDecimalInteger a(s.substr(0,l)),b(s.substr(l,r-l));std::vector<std::size_t> ends{l,r};auto pos=r;
            while(pos<n){auto c=a+b;auto term=c.str();if(!s.substr(pos).starts_with(term))break;pos+=term.size();ends.push_back(pos);a=std::move(b);b=std::move(c);}
            if(pos==n&&ends.size()>=3)return ends;
        }
    }return std::nullopt;
}
// Perform t rounds of simultaneous decimal adjacent addition; return the output digit at i.
class DecimalSumTriangle {
    std::string s_;
    static unsigned binom5(std::size_t n,std::size_t k){constexpr unsigned c[5][5]={{1,0,0,0,0},{1,1,0,0,0},{1,2,1,0,0},{1,3,3,1,0},{1,4,1,4,1}};
        unsigned a=1;while(n||k){auto l=n%5,r=k%5;if(l<r)return 0;a=a*c[l][r]%5;n/=5;k/=5;}return a;}
public:
    explicit DecimalSumTriangle(std::string_view s):s_(s){if(s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("not digits");}
    std::optional<unsigned> at(std::size_t rounds,std::size_t i)const{
        if(rounds>=s_.size()||i>=s_.size()-rounds)return std::nullopt;
        unsigned sum=0;for(std::size_t j=0;j<=rounds;++j){
            unsigned v=binom5(rounds,j),parity=(j&~rounds)==0;
            if((v&1)!=parity)v+=5;
            sum=(sum+v*unsigned(s_[i+j]-'0'))%10;
        }return sum;
    }
}
;
} // namespace eez::daily
