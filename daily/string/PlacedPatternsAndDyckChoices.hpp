#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PlacedPatternsAndDyckChoices.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PlacedPatternsAndDyckChoices.hpp.html
#include "AhoCorasick.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct RequiredWordPlacement {std::size_t position,word_id;};
inline std::optional<std::string> least_word_with_placed_patterns(std::size_t n,const std::vector<std::string>& words,
                                                                   std::vector<RequiredWordPlacement> places){
    AhoCorasick ac(words);std::vector<int> terminal;for(auto& w:words){int v=0;for(char c:w)v=ac.advance(v,c);terminal.push_back(v);}
    for(auto [p,id]:places)if(id>=words.size()||p>n||words[id].size()>n-p)throw std::out_of_range("word placement");
    std::sort(places.begin(),places.end(),[](auto a,auto b){return a.position<b.position;});
    std::string out(n,'a');std::size_t fixed=0;
    for(auto [p,id]:places){auto& w=words[id];auto r=p+w.size();for(auto i=std::max(p,fixed);i<r;++i)out[i]=w[i-p];fixed=std::max(fixed,r);}
    std::vector<std::vector<int>> child(ac.states());for(int i=1;i<ac.states();++i)child[ac.failure(i)].push_back(i);
    std::vector<int> in(ac.states()),end(ac.states());int time=0;std::vector<std::pair<int,bool>> stack{ {0,false} };
    while(!stack.empty()){auto [v,close]=stack.back();stack.pop_back();if(close)end[v]=time;
        else{in[v]=time++;stack.emplace_back(v,true);for(int t:child[v])stack.emplace_back(t,false);}}
    std::vector<int> state(n+1);for(std::size_t i=0;i<n;++i)state[i+1]=ac.advance(state[i],out[i]);
    for(auto [p,id]:places){int t=terminal[id],v=state[p+words[id].size()];if(in[v]<in[t]||in[v]>=end[t])return {};}
    return out;
}
inline std::vector<std::uint32_t> balanced_word_placements_by_start(std::size_t n,std::string_view block,
                                                                    std::uint32_t mod=1'000'000'007,std::size_t cell_cap=10'000'000){
    if(!mod||block.find_first_not_of("()")!=block.npos)throw std::invalid_argument("bracket block and positive modulus required");
    if(block.size()>n)return {};
    std::size_t gap=n-block.size();if(gap==std::numeric_limits<std::size_t>::max()||gap+1>cell_cap/(gap+1))throw std::length_error("walk table capacity");
    std::size_t need=0,open=0;for(char c:block){if(c=='(')++open;else if(open)--open;else ++need;}
    auto width=gap+1;std::vector<std::uint32_t> walk(width*width),out(width);walk[0]=1%mod;
    for(std::size_t t=1;t<=gap;++t)for(std::size_t h=0;h<=t;++h){
        std::uint64_t x=h?walk[(t-1)*width+h-1]:0;if(h<gap)x+=walk[(t-1)*width+h+1];walk[t*width+h]=static_cast<std::uint32_t>(x%mod);}
    for(std::size_t l=0;l<=gap;++l)for(std::size_t h=need;h<=l;++h){
        auto r=gap-l;if(open>r||h-need>r-open)continue;auto end=h-need+open;
        out[l]=static_cast<std::uint32_t>((std::uint64_t(walk[l*width+h])*walk[r*width+end]+out[l])%mod);}
    return out;
}
inline std::vector<std::string> possible_unequal_suffix_chunks(std::string_view s,std::size_t skip=5){
    auto n=s.size();if(skip>n)return {};std::vector<std::array<bool,2>> good(n+1);std::set<std::string> ans;
    for(auto i=n;i-- >skip;)for(std::size_t v=0;v<2;++v){auto w=v+2;if(w>n-i)continue;auto j=i+w;
        bool ok=j==n;for(std::size_t u=0;u<2;++u)if(good[j][u]&&(u!=v||s.substr(i,w)!=s.substr(j,w)))ok=true;
        if(ok){good[i][v]=true;ans.emplace(s.substr(i,w));}}
    return {ans.begin(),ans.end()};
}
struct AppendTandem {std::size_t start,half;};
inline AppendTandem max_tandem_after_appending(std::string_view s,std::size_t k){
    if(k>std::numeric_limits<std::size_t>::max()-s.size())throw std::length_error("extension length");
    auto n=s.size()+k;if(n/2>=s.size())return {0,n/2};
    for(auto half=n/2;half;--half){std::size_t match=0;for(std::size_t i=0;i<n-half;++i){
        if(i+half>=s.size()||s[i]==s[i+half])++match;else match=0;
        if(match==half)return {i+1-half,half};
    }}return {0,0};
}
inline std::uint64_t maximum_prefix_diversity_in_binary_interval(std::string_view lo,std::string_view hi,std::uint64_t k){
    if(lo.size()!=hi.size()||lo>hi||lo.find_first_not_of("01")!=lo.npos||hi.find_first_not_of("01")!=hi.npos)throw std::invalid_argument("ordered equal-width binary bounds required");
    if(!k)return 0;
    using U=std::uint64_t;U ans=0,cnt=1;for(std::size_t i=0;i<lo.size();++i){
        // At depth i+1 there are 2*(cnt-1)+1+(hi_bit-lo_bit) prefixes.
        // Once the true count reaches k it cannot fall below k again.
        if(cnt<k){U d=cnt-1;U extra=1+U(hi[i]-'0')-U(lo[i]-'0');
            if(extra>=k||d>(k-extra)/2)cnt=k;else cnt=2*d+extra;
        }
        if(ans>std::numeric_limits<U>::max()-cnt)throw std::overflow_error("prefix diversity");
        ans+=cnt;
    }return ans;
}
struct PatternErasureOptimum {std::size_t minimum;std::uint32_t ways;};
inline PatternErasureOptimum erase_all_occurrences_by_disjoint_marks(std::string_view s,std::string_view p,std::uint32_t mod=1'000'000'007){
    if(p.empty()||!mod)throw std::invalid_argument("nonempty pattern and positive modulus required");
    auto a=kmp_occurrences(s,p);auto n=a.size();if(!n)return {0,1%mod};
    using Node=PatternErasureOptimum;Node none{n+1,0};auto merge=[&](Node x,Node y){if(x.minimum!=y.minimum)return x.minimum<y.minimum?x:y;
        return Node{x.minimum,static_cast<std::uint32_t>((std::uint64_t(x.ways)+y.ways)%mod)};};
    std::size_t sz=1;while(sz<n)sz*=2;std::vector<Node> tree(2*sz,none),dp(n+1,none);dp[n]={0,1%mod};
    auto set=[&](std::size_t i,Node x){tree[i+=sz]=x;while(i>1){i/=2;tree[i]=merge(tree[2*i],tree[2*i+1]);}};
    auto get=[&](std::size_t l,std::size_t r){Node best=none;for(l+=sz,r+=sz;l<r;l/=2,r/=2){if(l%2)best=merge(best,tree[l++]);if(r%2)best=merge(best,tree[--r]);}return best;};
    for(std::size_t i=n;i-- >0;){auto j=static_cast<std::size_t>(std::lower_bound(a.begin()+i,a.end(),a[i]+p.size())-a.begin());
        set(i,dp[j]);dp[i]=get(i,j);++dp[i].minimum;}
    return dp.front();
}
struct BracketChoiceExamples {std::optional<std::string> first,second;};
inline BracketChoiceExamples distinguish_balanced_wildcard_completions(std::string s){
    if(s.find_first_not_of("()?")!=s.npos)throw std::invalid_argument("bracket wildcard word required");
    auto n=s.size();if(n%2)return {};auto opens=std::size_t(std::count(s.begin(),s.end(),'('));
    if(opens>n/2||std::size_t(std::count(s.begin(),s.end(),')'))>n/2)return {};
    auto need=n/2-opens;std::size_t l=n,r=n;for(std::size_t i=0;i<n;++i)if(s[i]=='?'){if(need){s[i]='(';l=i;--need;}else{s[i]=')';if(r==n)r=i;}}
    auto ok=[](const std::string& w){std::size_t h=0;for(char c:w){if(c=='(')++h;else if(!h)return false;else --h;}return !h;};
    if(!ok(s))return {};
    BracketChoiceExamples out{s,{}};if(l<n&&r<n){std::swap(s[l],s[r]);if(ok(s))out.second=std::move(s);}
    return out;
}
inline std::string maximum_after_one_decimal_neighbor_sum(std::string_view s){
    if(s.size()<2||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("at least two decimal digits required");
    std::size_t j=0;for(std::size_t i=1;i<s.size();++i)if((s[i]-'0')+(s[i-1]-'0')>=10)j=i-1;
    std::string out(s.substr(0,j));out+=std::to_string((s[j]-'0')+(s[j+1]-'0'));out+=s.substr(j+2);return out;
}
inline std::string least_prefix_and_its_mirror(std::string_view s){
    if(s.empty())throw std::invalid_argument("nonempty word required");
    std::size_t n=1;if(s.size()>1&&static_cast<unsigned char>(s[1])<static_cast<unsigned char>(s[0])){
        while(n<s.size()&&static_cast<unsigned char>(s[n])<=static_cast<unsigned char>(s[n-1]))++n;}
    std::string out(s.substr(0,n));if(n>out.max_size()/2)throw std::length_error("prefix reflection length");
    for(std::size_t i=n;i-- >0;)out+=s[i];
    return out;
}
struct PredecessorErasure {std::size_t rounds;std::string remaining;};
inline PredecessorErasure parallel_erase_before_special(std::string_view s,char special){
    // A special with a special to its right may itself disappear, but its left-going wave continues.
    auto n=s.size();std::size_t gap=0,last=0;bool seen=false;for(std::size_t i=0;i<n;++i)if(s[i]==special){
        gap=std::max(gap,seen?i-last:i);last=i;seen=true;}
    return {gap,std::string(s.substr(seen?last:0))};
}
}
