#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndFactors.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndFactors.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace eez::daily {

// Recover a word A whose reverse was inserted at cut p of A. Source has length 2|A|.
struct ReverseInsertionSource { std::string word; std::size_t cut; };
inline std::optional<ReverseInsertionSource> undo_reverse_word_insert(std::string_view s) {
    if (s.size()%2) return {};
    auto n=s.size()/2;
    std::string rev(s.substr(n)); std::reverse(rev.begin(),rev.end());
    auto at=kmp_occurrences(rev+rev,s.substr(0,n));
    if(at.empty())return {};
    auto p=n-at.front(); // first occurrence starts in [0,n]
    return ReverseInsertionSource{std::string(s.substr(0,p))+std::string(s.substr(p+n)),p};
}

// At cut i take i prefix bytes and |t|-i suffix bytes of s;
// a literal wildcard may stand for any one byte in either input.
inline std::vector<std::size_t> wildcard_end_splice_cuts(std::string_view s,std::string_view t,char wild='?') {
    const auto n=s.size(),m=t.size();
    if(n<m)return {};
    auto same=[&](char a,char b){return a==b||a==wild||b==wild;};
    std::size_t l=0,r=m;
    while(l<m&&same(s[l],t[l]))++l;
    while(r&&same(s[n-m+r-1],t[r-1]))--r;
    std::vector<std::size_t> ans;
    if(r<=l){ans.resize(l-r+1);std::iota(ans.begin(),ans.end(),r);}
    return ans;
}

// Count ordered pairs of supplied words (same index allowed) whose concatenation
// contains all of target as a subsequence. Equal words still have distinct indices.
inline std::uint64_t ordered_join_subsequence_pairs(std::span<const std::string> words,std::string_view target) {
    const auto m=target.size();
    std::vector<std::size_t> left(m+1),right(m+1);
    for(const auto& w:words) {
        std::size_t j=0;for(char c:w)if(j<m&&c==target[j])++j; ++left[j];
        j=m;for(auto i=w.size();i--;)if(j&&w[i]==target[j-1])--j;
        ++right[m-j];
    }
    for(std::size_t i=m;i;--i)right[i-1]+=right[i];
    std::uint64_t out=0;
    for(std::size_t i=0;i<=m;++i) {
        const auto a=left[i],b=right[m-i];
        if(a&&b>(std::numeric_limits<std::uint64_t>::max()-out)/a)throw std::overflow_error("ordered pair count");
        out+=std::uint64_t(a)*b;
    }
    return out;
}

// Number of DISTINCT words obtained by inserting k letters from a fixed
// alphabet into one length-n source, modulo the specified contest prime.
inline std::uint32_t distinct_insertion_superwords(std::size_t n,std::size_t k,std::uint32_t alphabet) {
    constexpr std::uint64_t mod=1000000007;
    if(!alphabet)throw std::invalid_argument("positive alphabet required");
    if(n>=mod||k>=mod-n)throw std::length_error("n+k must be below 1000000007");
    const std::uint64_t a=alphabet%mod,b=(alphabet-1)%mod;
    std::vector<std::uint64_t> power(k+1,1),inv(k+1,1);
    for(std::size_t i=1;i<=k;++i) {
        power[i]=power[i-1]*a%mod;
        if(i>1)inv[i]=mod-(mod/i)*inv[mod%i]%mod;
    }
    if(!n)return static_cast<std::uint32_t>(power[k]);
    std::uint64_t comb=1,unmatched=1,ans=0;
    for(std::size_t i=0;i<=k;++i){
        ans=(ans+comb*unmatched%mod*power[k-i])%mod;
        if(i!=k){comb=comb*(n+i)%mod*inv[i+1]%mod;unmatched=unmatched*b%mod;}
    }
    return static_cast<std::uint32_t>(ans);
}

// Erase all intervals enclosed by matched parentheses. Unmatched delimiters remain.
inline std::string erase_matched_parenthetical_blocks(std::string_view s) {
    std::string out; std::vector<std::size_t> positions;
    for(char c:s) {
        if(c==')'&&!positions.empty()) {out.resize(positions.back());positions.pop_back();}
        else {if(c=='(')positions.push_back(out.size());out.push_back(c);}
    }
    return out;
}

struct RepeatedPatternRun { bool unbounded; std::size_t copies, start; };
inline RepeatedPatternRun longest_periodic_word_run(std::string_view period,std::string_view pattern) {
    if(period.empty()||pattern.empty())throw std::invalid_argument("nonempty words required");
    const auto n=period.size(),m=pattern.size();
    if(n>std::numeric_limits<std::size_t>::max()-(m-1))throw std::length_error("virtual text length");
    std::vector<bool> match(n),seen(n);
    auto pi=prefix_function(pattern);
    for(std::size_t i=0,j=0,p=0;i<n+(m-1);++i) {
        char c=period[p]; if(++p==n)p=0;
        while(j&&c!=pattern[j])j=pi[j-1];
        j+=c==pattern[j];if(j==m){match[i+1-m]=true;j=pi[j-1];}
    }
    const auto step=m%n;
    auto next=[&](std::size_t i){return i>=n-step?i-(n-step):i+step;};
    RepeatedPatternRun best{false,0,0};
    for(std::size_t base=0;base<n;++base) if(!seen[base]) {
        auto j=base,miss=n;
        do {seen[j]=true;if(!match[j])miss=j;j=next(j);}while(j!=base);
        if(miss==n)return {true,0,base};
        std::size_t len=0,start=0;
        for(j=next(miss);j!=miss;j=next(j)) {
            if(!match[j]){len=0;continue;}
            if(!len)start=j;
            if(++len>best.copies)best={false,len,start};
        }
    }
    return best;
}

// Maximize number of chunks equal in symmetric pairs (one central chunk allowed).
inline std::vector<std::size_t> mirrored_chunk_partition(std::string_view s) {
    std::vector<std::size_t> ends,widths;
    std::size_t l=0,r=s.size();
    while(l<r) {
        std::size_t d=1;
        while(d<=(r-l)/2 && s.substr(l,d)!=s.substr(r-d,d)) ++d;
        if(d>(r-l)/2){ends.push_back(r);break;}
        l+=d;r-=d;ends.push_back(l);widths.push_back(d);
    }
    for(auto i=widths.size();i--;)ends.push_back(ends.back()+widths[i]);
    return ends;
}

// Partition into fewest nonempty factors with no repeated byte INSIDE any factor.
inline std::vector<std::size_t> unique_bytes_per_factor(std::string_view s) {
    std::array<std::size_t,256> last{}; std::vector<std::size_t> ends;
    std::size_t start=0;
    for(std::size_t i=0;i<s.size();++i) {
        auto& j=last[static_cast<unsigned char>(s[i])];
        if(j>start){ends.push_back(i);start=i;}
        j=i+1;
    }
    if(!s.empty())ends.push_back(s.size());
    return ends;
}

// Longest subsequence (leading zeroes allowed) with base-two value at most bound.
inline std::vector<std::size_t> bounded_binary_subsequence(std::string_view s,std::uint64_t bound) {
    std::vector<std::size_t> out;std::uint64_t value=0,place=1;
    for(auto i=s.size();i--;) {
        if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument("binary word required");
        if(s[i]=='1') {
            if(!place||place>bound-value)continue;
            value+=place;
        }
        out.push_back(i); place=place>bound/2?0:place*2;
    }
    std::reverse(out.begin(),out.end());return out;
}

// Minimum number of decimal summands containing only digits 0 and 1.
inline std::vector<std::string> decibinary_layers(std::string_view s) {
    if(s.empty())throw std::invalid_argument("decimal word required");
    int hi=0;
    for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument("decimal word required");hi=std::max(hi,c-'0');}
    std::vector<std::string> out(hi);
    for(int d=1;d<=hi;++d)for(char c:s){
        if(c-'0'>=d)out[d-1]+='1';
        else if(!out[d-1].empty())out[d-1]+='0';
    }
    return out;
}

// Keep the request name when available, otherwise append the least positive
// parenthesized integer suffix yielding an unused result. Existing suffixes are literal.
inline std::vector<std::string> unique_suffix_names(std::span<const std::string> requests) {
    std::unordered_map<std::string,std::size_t> next;std::vector<std::string> out;
    for(const auto& s:requests) {
        auto [it,fresh]=next.try_emplace(s,1);
        if(fresh){out.push_back(s);continue;}
        auto k=it->second; std::string name;
        do {name=s+"("+std::to_string(k++)+")";}while(next.contains(name));
        it->second=k;next.emplace(name,1);out.push_back(std::move(name));
    }
    return out;
}

// Longest subsequence of lowercase letters whose successive ranks differ by <= limit.
inline std::vector<std::size_t> bounded_letter_steps(std::string_view s,unsigned limit) {
    std::array<std::size_t,26> len{},end{};std::vector<std::size_t> prev(s.size(),s.size());
    limit=std::min(limit,25u);
    for(std::size_t i=0;i<s.size();++i) {
        if(s[i]<'a'||s[i]>'z')throw std::invalid_argument("lowercase required");
        const auto x=unsigned(s[i]-'a');std::size_t best=0,at=s.size();
        for(unsigned j=x>limit?x-limit:0;j<=std::min(25u,x+limit);++j)
            if(len[j]>best){best=len[j];at=end[j];}
        prev[i]=at;len[x]=best+1;end[x]=i;
    }
    auto best=std::max_element(len.begin(),len.end());std::vector<std::size_t> out;
    if(*best)for(auto i=end[best-len.begin()];i<s.size();i=prev[i])out.push_back(i);
    std::reverse(out.begin(),out.end());return out;
}
} // namespace eez::daily
