#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LiteralExpansionOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LiteralExpansionOperations.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

// Delete at most k bytes; minimize decimal run-length encoding length, omitting a count of 1.
inline std::size_t shortest_rle_after_deletions(std::string_view s,std::size_t k,std::size_t max_n=400){
    const auto n=s.size();if(k>=n)return 0;
    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error("RLE length limit");
    std::vector<std::size_t> run(n+1);for(std::size_t i=1;i<=n;++i)run[i]=1+(i>1?std::to_string(i).size():0);
    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(k+1));
    for(auto i=n;i--;)for(std::size_t b=0;b<=k;++b){
        std::size_t best=b ? d[i+1][b-1] : n,count=0,removed=0;
        for(auto j=i;j<n;++j){if(s[j]==s[i])++count;else if(++removed>b)break;
            best=std::min(best,run[count]+d[j+1][b-removed]);}
        d[i][b]=best;
    }
    return d[0][k];
}
// Remove a block of c equal adjacent bytes for c*c points. Maximize total points.
inline std::size_t square_run_removal_score(std::string_view s,std::size_t max_n=90){
    const auto n=s.size();if(!n)return 0;auto lim=std::numeric_limits<std::size_t>::max();
    if(n>max_n||n>lim/n/n)throw std::length_error("remove boxes table limit");
    std::vector<std::size_t> memo(n*n*n);
    auto solve=[&](auto&& self,std::size_t l,std::size_t r,std::size_t carry)->std::size_t{
        if(l==r)return 0;
        while(r>l+1&&s[r-1]==s[r-2]){--r;++carry;}
        auto& v=memo[(l*n+(r-1))*n+carry];if(v)return v;
        auto group=carry+1;v=self(self,l,r-1,0)+group*group;
        for(auto j=l;j+1<r;++j)if(s[j]==s[r-1])v=std::max(v,self(self,j+1,r-1,0)+self(self,l,j+1,group));
        return v;
    };return solve(solve,0,n,0);
}
// Positive digit runs have length <=3 and may be split into several decimal lengths;
// each length represents that many arbitrary lowercase letters.
inline bool abbreviated_words_intersect(std::string_view p,std::string_view q,std::size_t visit_limit=2'000'000){
    auto digit=[](char c){return c>='1'&&c<='9';};
    auto validate=[&](std::string_view s){unsigned k=0;for(char c:s)if(digit(c)){if(++k>3)throw std::invalid_argument("digit run longer than three");}
        else{if(c<'a'||c>'z')throw std::invalid_argument("invalid abbreviation");k=0;}};
    validate(p);validate(q);const auto n=p.size(),m=q.size(),max=std::numeric_limits<std::size_t>::max();
    if(n==max||m==max||n+1>visit_limit/(m+1))throw std::length_error("abbreviation table limit");
    std::vector<std::set<int>> states((n+1)*(m+1));states[0].insert(0);std::size_t visits=1;
    auto add=[&](std::size_t i,std::size_t j,int d){if(states[i*(m+1)+j].insert(d).second && ++visits>visit_limit)throw std::length_error("abbreviation state limit");};
    for(std::size_t i=0;i<=n;++i)for(std::size_t j=0;j<=m;++j)for(auto d:states[i*(m+1)+j]){
        if(d<=0&&i<n&&digit(p[i])){int x=0;for(auto h=i;h<n&&digit(p[h]);++h){x=x*10+(p[h]-'0');add(h+1,j,d+x);}}
        if(d>=0&&j<m&&digit(q[j])){int x=0;for(auto h=j;h<m&&digit(q[h]);++h){x=x*10+(q[h]-'0');add(i,h+1,d-x);}}
        if(d<0&&i<n&&!digit(p[i]))add(i+1,j,d+1);
        if(d>0&&j<m&&!digit(q[j]))add(i,j+1,d-1);
        if(d==0&&i<n&&j<m&&!digit(p[i])&&p[i]==q[j])add(i+1,j+1,0);
    }
    return states.back().count(0)!=0;
}
// At every generation A->BC, B->CA, C->AB simultaneously. Query without expansion.
class TernaryExpansionWord {
    std::string base_;
public:
    explicit TernaryExpansionWord(std::string_view p):base_(p){
        if(p.find_first_not_of("ABC")!=p.npos)throw std::invalid_argument("not an ABC word");
    }
    std::optional<char> at(std::uint64_t t,std::uint64_t i) const {
        const auto parent=t>=64?0:i>>t;if(parent>=base_.size())return std::nullopt;
        auto bits=t>=64?i:i&((std::uint64_t(1)<<t)-1);
        unsigned delta=unsigned(t%3)+std::popcount(bits);
        return char('A'+(base_[std::size_t(parent)]-'A'+delta)%3);
    }
};
// Insert a full copy of literal W at any current boundary, starting from empty.
// Exact even when W overlaps with itself (a leftmost greedy erase is NOT assumed).
inline bool nested_literal_insertions(std::string_view s,std::string_view w,std::size_t max_n=150){
    if(w.empty())throw std::invalid_argument("empty inserted word");
    const auto n=s.size(),m=w.size();if(!n)return true;if(n%m)return false;
    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error("literal insertion length");
    if(m==1)return s.find_first_not_of(w)==s.npos;
    if((n+1)>std::numeric_limits<std::size_t>::max()/(n+1)/m)throw std::length_error("literal insertion table");
    const auto width=n+1;std::vector<char> t(m*width*width);
    auto id=[&](std::size_t j,std::size_t l,std::size_t r){return (j*width+l)*width+r;};
    auto g=[&](std::size_t l,std::size_t r){return l==r||t[id(0,l,r)];};
    for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){const auto r=l+len;
        const auto j=(m-(len%m))%m;
        if(s[l]!=w[j])continue;
        if(j+1==m){t[id(j,l,r)]=g(l+1,r);continue;}
        for(auto u=l+1;u<r;u+=m)if(g(l+1,u)&&t[id(j+1,u,r)]){t[id(j,l,r)]=true;break;}
    }
    return g(0,n);
}
} // namespace eez::daily
