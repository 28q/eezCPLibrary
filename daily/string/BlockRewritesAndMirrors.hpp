#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BlockRewritesAndMirrors.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BlockRewritesAndMirrors.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Return the largest special (1=open, 0=close) word under adjacent Dyck-block exchanges.
inline std::string maximize_sibling_dyck_blocks(std::string_view bits) {
    std::vector<std::vector<std::string>> frames(1);
    auto flatten=[](std::vector<std::string>& w, bool surround) {
        std::sort(w.begin(),w.end(),std::greater<>());
        std::string s; if(surround)s.push_back('1');
        for(const auto& p:w)s+=p;
        if(surround)s.push_back('0');
        return s;
    };
    for(char c:bits) {
        if(c=='1') frames.emplace_back();
        else if(c=='0' && frames.size()>1) {
            auto w=flatten(frames.back(),true); frames.pop_back(); frames.back().push_back(std::move(w));
        } else throw std::invalid_argument("not a special binary word");
    }
    if(frames.size()!=1)throw std::invalid_argument("not a special binary word");
    return flatten(frames.front(),false);
}

// Reverse the text inside each matched parenthesis, inner groups first.
inline std::string nested_parenthesis_reverse(std::string_view s) {
    std::vector<std::size_t> open,mate(s.size());
    for(std::size_t i=0;i<s.size();++i) {
        if(s[i]=='(')open.push_back(i);
        else if(s[i]==')') {
            if(open.empty())throw std::invalid_argument("unbalanced parentheses");
            mate[i]=open.back(); mate[open.back()]=i; open.pop_back();
        }
    }
    if(!open.empty())throw std::invalid_argument("unbalanced parentheses");
    std::size_t i=0; bool forward=true; std::string out;
    while(i<s.size()) {
        if(s[i]=='('||s[i]==')') { i=mate[i]; forward=!forward; }
        else out+=s[i];
        if(forward)++i;
        else { if(i==0)break; --i; }
    }
    return out;
}

struct CrossPalindromeCut {bool exchange_sources; std::size_t prefix_length;};
inline std::optional<CrossPalindromeCut> cross_palindrome_cut(std::string_view a,std::string_view b) {
    if(a.size()!=b.size())throw std::invalid_argument("equal lengths required");
    for(bool exchanged:{false,true}) {
        std::size_t i=0,j=a.size();
        while(j-i>=2 && a[i]==b[j-1]) {++i;--j;}
        auto pal=[&](std::string_view s) {
            auto l=i,r=j;
            while(r-l>=2){ if(s[l++]!=s[--r])return false; }
            return true;
        };
        if(pal(a))return CrossPalindromeCut{exchanged,j};
        if(pal(b))return CrossPalindromeCut{exchanged,i};
        std::swap(a,b);
    }
    return {};
}

// Maximum number of disjoint nonempty intervals closed under all occurrences
// of every byte they contain; among optima minimize the sum of lengths.
inline std::vector<std::pair<std::size_t,std::size_t>> closed_letter_blocks(std::string_view s) {
    using Iv=std::pair<std::size_t,std::size_t>;
    std::array<std::size_t,256> first,last{}; first.fill(s.size());
    for(std::size_t i=0;i<s.size();++i) {
        auto c=static_cast<unsigned char>(s[i]); first[c]=std::min(first[c],i); last[c]=i;
    }
    std::vector<Iv> candidates;
    for(std::size_t c=0;c<256;++c) if(first[c]!=s.size()) {
        auto l=first[c],r=last[c]; bool good=true;
        for(std::size_t i=l;i<=r;++i) {
            auto v=static_cast<unsigned char>(s[i]);
            if(first[v]<l){good=false;break;}
            r=std::max(r,last[v]);
        }
        if(good)candidates.emplace_back(l,r+1);
    }
    std::sort(candidates.begin(),candidates.end(),[](Iv x,Iv y){
        return x.second!=y.second ? x.second<y.second : x.first>y.first;
    });
    std::vector<Iv> chosen;
    for(auto p:candidates) if(chosen.empty() || p.first>=chosen.back().second)chosen.push_back(p);
    return chosen;
}

// One representative start per distinct output after deleting exactly k consecutive bytes.
inline std::vector<std::size_t> fixed_erase_representatives(std::string_view s,std::size_t k) {
    if(k>s.size())return {};
    std::vector<std::size_t> out{0};
    for(std::size_t i=0;i<s.size()-k;++i)if(s[i]!=s[i+k])out.push_back(i+1);
    return out;
}

// Replace exactly one symbol of a lowercase palindrome to get the smallest non-palindrome.
inline std::optional<std::string> break_palindrome_once(std::string_view s) {
    if(!std::all_of(s.begin(),s.end(),[](char c){return 'a'<=c&&c<='z';})||
       !std::equal(s.begin(),s.begin()+s.size()/2,s.rbegin()))throw std::invalid_argument("lowercase palindrome required");
    if(s.size()<2)return {};
    std::string ans(s);
    for(std::size_t i=0;i<s.size()/2;++i) if(s[i]!='a'){ans[i]='a';return ans;}
    ans.back()='b';return ans;
}

// Append each word after eliminating its longest prefix matching the current suffix.
inline std::string greedy_overlap_append(std::span<const std::string> words) {
    std::string out;
    for(const auto& w:words) {
        if(w.empty())continue;
        std::vector<std::size_t> pi(w.size());
        for(std::size_t i=1,j=0;i<w.size();++i) {
            while(j&&w[i]!=w[j])j=pi[j-1];
            j+=w[i]==w[j]; pi[i]=j;
        }
        std::size_t j=0;
        for(std::size_t i=out.size()-std::min(w.size(),out.size());i<out.size();++i) {
            while(j&&out[i]!=w[j])j=pi[j-1];
            j+=out[i]==w[j];
        }
        out.append(w,j,std::string::npos);
    }
    return out;
}

// Rotate any subsequence clockwise by one. Return all optimal rotations using
// original 0-based positions; groups are disjoint and may be applied in any order.
inline std::optional<std::vector<std::vector<std::size_t>>> binary_subsequence_rotation_plan(
        std::string_view s,std::string_view t) {
    for(auto w:{s,t})for(char c:w)if(c!='0'&&c!='1')throw std::invalid_argument("binary word required");
    if(s.size()!=t.size())return {};
    // Levels above and below the origin are indexed by absolute distance
    // from zero. A crossing up and a crossing down of the same edge alternate.
    std::vector<std::vector<std::size_t>> pos,neg;
    std::size_t level=0; bool below=false;
    for(std::size_t i=0;i<s.size();++i) if(s[i]!=t[i]) {
        bool down=s[i]=='0';
        if(!level)below=down;
        auto& group=below?neg:pos;
        if(down==below) {
            if(group.size()==level)group.emplace_back();
            group[level++].push_back(i);
        } else group[--level].push_back(i);
    }
    if(level)return {};
    for(auto& v:neg)pos.push_back(std::move(v));
    return pos;
}

// Move exactly one nonempty prefix, reversed, to the end; obtain alternating
// uniform blocks of k bits. Return all feasible prefix lengths in increasing order.
inline std::vector<std::size_t> reverse_append_alternating_cuts(std::string_view s,std::size_t k) {
    if(!k || s.size()%k)throw std::invalid_argument("block length must divide word length");
    for(char c:s)if(c!='0'&&c!='1')throw std::invalid_argument("binary word required");
    const auto n=s.size(); std::vector<bool> valid(n+1);
    for(int start:{0,1}) {
        auto target=[&](std::size_t i){return char('0'+(start^int((i/k)&1u)));};
        // right[p]: the reversed prefix of length p matches the last p target bytes.
        std::vector<bool> right(n+1);right[0]=true;
        for(std::size_t p=1;p<=n;++p)right[p]=right[p-1]&&s[p-1]==target(n-p);
        std::size_t equal_steps=0;
        // A suffix matches target iff its first ≤ k symbols equal start and
        // all positions k apart inside the suffix differ. Track both lengths.
        std::size_t leading=0;
        for(std::size_t p=n;;) {
            if(p&&right[p] && leading>=std::min(k,n-p) && equal_steps>=n-p-std::min(k,n-p))
                valid[p]=true;
            if(!p)break;
            --p;
            leading=s[p]==char('0'+start)?leading+1:0;
            if(n-p>k)equal_steps=s[p]!=s[p+k]?equal_steps+1:0;
        }
    }
    std::vector<std::size_t> out;
    for(std::size_t i=1;i<=n;++i)if(valid[i])out.push_back(i);
    return out;
}

class TwoHalfPalindromeShuffle {
    using Counts=std::array<std::size_t,26>;
    std::vector<Counts> left_,right_;
    std::vector<std::size_t> bad_;
    std::size_t n_;
public:
    explicit TwoHalfPalindromeShuffle(std::string_view s):n_(s.size()) {
        if(n_%2)throw std::invalid_argument("even length required");
        for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument("lowercase required");
        const auto h=n_/2;
        left_.resize(h+1);right_.resize(h+1);bad_.resize(h+1);
        for(std::size_t i=0;i<h;++i) {
            left_[i+1]=left_[i];right_[i+1]=right_[i];
            ++left_[i+1][s[i]-'a'];++right_[i+1][s[n_-1-i]-'a'];
            bad_[i+1]=bad_[i]+(s[i]!=s[n_-1-i]);
        }
    }
    // Half-open intervals in ORIGINAL coordinates, one per half (possibly empty).
    bool possible(std::size_t a,std::size_t b,std::size_t c,std::size_t d)const {
        if(a>b||b>n_/2||c<n_/2||c>d||d>n_)throw std::out_of_range("one interval per half required");
        const auto l=n_-d,r=n_-c, il=std::max(a,l), ir=std::max(il,std::min(b,r));
        auto bad=[&](auto x,auto y){return bad_[y]-bad_[x];};
        if(bad(a,b)-bad(il,ir)+bad(l,r)!=bad_.back())return false;
        for(std::size_t x=0;x<26;++x) {
            auto L=[&](auto i,auto j){return left_[j][x]-left_[i][x];};
            auto R=[&](auto i,auto j){return right_[j][x]-right_[i][x];};
            const auto la=L(a,b),rb=R(l,r), needL=R(a,b)-R(il,ir),needR=L(l,r)-L(il,ir);
            if(la<needL||rb<needR||la-needL!=rb-needR)return false;
        }
        return true;
    }
};
} // namespace eez::daily
