#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordProgramEditPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordProgramEditPlans.hpp.html
#include "AhoCorasick.hpp"
#include <algorithm>
#include <array>
#include <bit>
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
inline std::vector<unsigned> binary_factor_universality_of_concats(const std::vector<std::string>& seeds,const std::vector<std::pair<std::size_t,std::size_t>>& joins,unsigned maximum_width=19){
    using U=std::uint64_t;if(maximum_width>23)throw std::invalid_argument("maximum index width 23");
    std::size_t T=0;for(auto& s:seeds){if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary words");
        if(s.size()>std::numeric_limits<std::size_t>::max()-T)throw std::length_error("seed length");
        T+=s.size();}
    unsigned k=0;while(true){auto width=k+1;std::size_t target=std::size_t{1}<<width;
        if(T<target&&(!k||joins.size()<=(target-1-T)/k))break;
        if(k==maximum_width)throw std::length_error("factor universality width bound exceeds cap");
        ++k;}
    struct Node{std::vector<U> mask;std::string head,tail;};std::vector<Node> nodes;auto mask_size=(std::size_t{1}<<(k+1))/64+1;
    auto mark=[&](Node& v,std::string_view s){for(std::size_t i=0;i<s.size();++i){std::size_t x=1;for(unsigned j=0;j<k&&j<s.size()-i;++j){
            x=x*2+(s[i+j]-'0');v.mask[x/64]|=U{1}<<(x%64);}}};
    auto ends=[&](Node& v,const std::string& first,const std::string& last){v.head=first.substr(0,k);v.tail=last.substr(last.size()>k?last.size()-k:0);};
    for(auto& s:seeds){Node v;v.mask.resize(mask_size);mark(v,s);ends(v,s,s);nodes.push_back(std::move(v));}
    std::vector<unsigned> ans;for(auto [a,b]:joins){if(a>=nodes.size()||b>=nodes.size())throw std::out_of_range("concat parent");
        Node v;auto& p=nodes[a];auto& q=nodes[b];v.mask=p.mask;for(std::size_t i=0;i<mask_size;++i)v.mask[i]|=q.mask[i];
        mark(v,p.tail+q.head);ends(v,p.head+q.head,p.tail+q.tail);unsigned lvl=0;
        for(unsigned j=1;j<=k;++j){bool ok=true;auto start=std::size_t{1}<<j,finish=start*2;
            for(auto x=start;x<finish;){auto next=std::min(finish,(x/64+1)*64);auto count=next-x;U bits=(count==64?~U{0}:((U{1}<<count)-1)<<(x%64));
                if((v.mask[x/64]&bits)!=bits){ok=false;break;}x=next;}if(!ok)break;lvl=j;}ans.push_back(lvl);nodes.push_back(std::move(v));}
    return ans;
}
inline std::optional<std::size_t> minimum_skipped_keys_for_stack_output(std::string_view keys,std::string_view target){
    auto n=keys.size();std::vector<std::size_t> mate(n,n),stack;
    for(std::size_t i=0;i<n;++i){if(keys[i]=='.'){if(!stack.empty()){mate[stack.back()]=i;stack.pop_back();}}else if(keys[i]>='a'&&keys[i]<='z')stack.push_back(i);else throw std::invalid_argument("keys");}
    for(auto c:target)if(c<'a'||c>'z')throw std::invalid_argument("target");
    if(target.size()>n)return {};
    auto inf=n+1;std::vector<std::size_t> cur(n+1,inf),next(n+1,inf);cur[0]=0;
    for(std::size_t j=0;;++j){std::fill(next.begin(),next.end(),inf);for(std::size_t i=0;i<n;++i)if(cur[i]<inf){
            cur[i+1]=std::min(cur[i+1],cur[i]+1);if(mate[i]<n)cur[mate[i]+1]=std::min(cur[mate[i]+1],cur[i]);
            if(j<target.size()&&keys[i]==target[j])next[i+1]=std::min(next[i+1],cur[i]);}
        if(j==target.size())return cur[n]==inf?std::nullopt:std::optional<std::size_t>{cur[n]};
        cur.swap(next);}
}
inline std::uint32_t count_deque_builds_with_prefix(std::string_view s,std::string_view t,std::uint32_t mod=998244353){
    if(!mod)throw std::invalid_argument("positive modulus");
    auto n=s.size(),m=t.size();if(m>n)return 0;
    std::vector<std::uint32_t> dp(n+1,1%mod),next(n+1);std::uint64_t ans=m?0:1%mod;
    for(std::size_t k=1;k<=n;++k){for(std::size_t l=0;l<=n-k;++l){auto r=l+k-1;std::uint64_t v=0;
            if(l>=m||s[k-1]==t[l])v+=dp[l+1];
            if(r>=m||s[k-1]==t[r])v+=dp[l];
            next[l]=std::uint32_t(v%mod);}
        dp.swap(next);if(k>=m)ans=(ans+dp[0])%mod;}return std::uint32_t(ans);
}
inline std::vector<std::uint64_t> dictionary_pair_counts_by_seam(std::string_view s,const std::vector<std::string>& words){
    using U=std::uint64_t;for(auto& w:words)if(w.empty())throw std::invalid_argument("nonempty dictionary entries");
    auto totals=[](std::string_view t,const std::vector<std::string>& d){AhoCorasick<> ac(d);std::vector<U> score(ac.states()),out(t.size()+1);
        for(std::size_t j=0;j<d.size();++j)++score[ac.terminal_state(j)];
        for(auto v:ac.bfs_order())if(v)score[v]+=score[ac.failure(v)];
        int v=0;for(std::size_t i=0;i<t.size();++i){v=ac.advance(v,t[i]);out[i+1]=score[v];}return out;};
    auto left=totals(s,words);auto rev=words;for(auto& w:rev)std::reverse(w.begin(),w.end());auto right=totals(std::string(s.rbegin(),s.rend()),rev);
    for(std::size_t i=0;i<=s.size();++i){auto b=right[s.size()-i];if(left[i]&&b>std::numeric_limits<U>::max()/left[i])throw std::overflow_error("dictionary seam count");left[i]*=b;}
    return left;
}
class ThreeSubsequenceDisjointEditor {
    using Row=std::array<int,26>;int n_;std::vector<Row> next_;std::array<std::size_t,3> cap_;std::array<std::string,3> words_;
    std::vector<int> dp_;std::size_t index(std::size_t a,std::size_t b,std::size_t c)const{return (a*(cap_[1]+1)+b)*(cap_[2]+1)+c;}
    int advance(int i,char c)const{return i>n_?n_+1:next_[i][c-'a'];}
    void update(std::size_t a,std::size_t b,std::size_t c){int best=n_+1;if(a)best=advance(dp_[index(a-1,b,c)],words_[0][a-1]);
        if(b)best=std::min(best,advance(dp_[index(a,b-1,c)],words_[1][b-1]));
        if(c)best=std::min(best,advance(dp_[index(a,b,c-1)],words_[2][c-1]));
        dp_[index(a,b,c)]=best;}
public:
    ThreeSubsequenceDisjointEditor(std::string_view s,std::array<std::size_t,3> cap):cap_(cap){if(s.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw std::length_error("text length");
        n_=int(s.size());next_.resize(s.size()+1);next_.back().fill(n_+1);for(int i=n_;i-- >0;){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument("lowercase text");next_[i]=next_[i+1];next_[i][c-'a']=i+1;}
        std::size_t cells=1;for(auto d:cap){if(d==std::numeric_limits<std::size_t>::max()||cells>dp_.max_size()/(d+1))throw std::length_error("three-word DP capacity");cells*=d+1;}
        dp_.assign(cells,n_+1);dp_[0]=0;}
    bool feasible()const{return dp_[index(words_[0].size(),words_[1].size(),words_[2].size())]<=n_;}
    bool push(unsigned lane,char c){if(lane>=3||c<'a'||c>'z')throw std::invalid_argument("lane or letter");if(words_[lane].size()==cap_[lane])throw std::length_error("lane capacity");
        words_[lane]+=c;std::array<std::size_t,3> from{},to{words_[0].size(),words_[1].size(),words_[2].size()};from[lane]=to[lane];
        for(auto a=from[0];a<=to[0];++a)for(auto b=from[1];b<=to[1];++b)for(auto h=from[2];h<=to[2];++h)update(a,b,h);
        return feasible();}
    bool pop(unsigned lane){if(lane>=3||words_[lane].empty())throw std::invalid_argument("empty lane");words_[lane].pop_back();return feasible();}
};
inline std::optional<std::uint64_t> count_maximum_windows_containing_one(std::uint64_t n,std::uint64_t ones){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(ones>n)return {};if(!ones)return 0;
    if(ones==lim)throw std::overflow_error("window count");
    auto mul=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error("window count");return a*b;};
    auto pairs=[&](U a){if(a<2)return U{};return a%2?mul(a,(a-1)/2):mul(a/2,a-1);};
    U groups=ones+1,q=(n-ones)/groups,wide=(n-ones)%groups,small=groups-wide;
    auto a=mul(mul(pairs(wide),q+2),q+2),b=mul(mul(pairs(small),q+1),q+1),c=mul(mul(mul(wide,small),q+2),q+1);
    if(b>lim-a||c>lim-a-b)throw std::overflow_error("window count");
    return a+b+c;
}
struct OneContainingWindowMaximum {std::uint64_t count;std::string word;};
inline std::optional<OneContainingWindowMaximum> maximize_windows_containing_one(std::size_t n,std::size_t ones){
    if(ones>n)return {};
    using U=std::uint64_t;if(ones==std::numeric_limits<std::size_t>::max())throw std::length_error("size");
    auto gaps=ones+1,q=(n-ones)/gaps,r=(n-ones)%gaps;std::string s;s.reserve(n);U last=0,total=0;
    for(std::size_t j=0;j<gaps;++j){auto zeros=q+(j<r);if(zeros&&last>(std::numeric_limits<U>::max()-total)/zeros)throw std::overflow_error("window count");
        total+=last*zeros;s.append(zeros,'0');if(j<ones){s+='1';last=s.size();if(last>std::numeric_limits<U>::max()-total)throw std::overflow_error("window count");total+=last;}}
    return OneContainingWindowMaximum{total,std::move(s)};
}
inline std::optional<std::vector<int>> poman_parenthesization_signs(std::string_view s,std::int64_t target){
    using I=std::int64_t;if(s.empty())return {};std::array<std::vector<std::size_t>,26> bucket;I sum=0;
    auto value=[](char c)->I{if(c<'a'||c>'z')throw std::invalid_argument("lowercase poman digit");return I{1}<<(c-'a');};
    for(std::size_t i=0;i+2<s.size();++i){auto x=value(s[i]);if(sum>std::numeric_limits<I>::max()/4-x)throw std::length_error("Poman magnitude");sum+=x;bucket[s[i]-'a'].push_back(i);}
    I fix=value(s.back());std::vector<int> sign(s.size(),-1);sign.back()=1;if(s.size()>=2)fix-=value(s[s.size()-2]);
    if(target<fix-sum||target>fix+sum)return {};
    auto diff=target-(fix-sum);if(diff%2)return {};auto want=diff/2;
    for(int k=26;k-- >0;){I v=I{1}<<k;for(auto i:bucket[k]){if(want<v)break;want-=v;sign[i]=1;}}
    if(want)return {};
    return sign;
}
class OneShotPairDeletionSuffixIndex {
    struct Run{char c=0;std::size_t count=0,next=0,len=0;};std::vector<Run> nodes_{{}};std::vector<std::size_t> best_;std::vector<std::string> tail_;
public:
    explicit OneShotPairDeletionSuffixIndex(std::string_view s):best_(s.size()+1),tail_(s.size()+1){for(std::size_t r=s.size();r;){auto l=r-1;while(l&&s[l-1]==s[r-1])--l;
            auto v=best_[r];char c=s[l];auto past=(v&&nodes_[v].c==c)?nodes_[v].next:v;bool all=past&&static_cast<unsigned char>(c)<static_cast<unsigned char>(nodes_[past].c);
            for(std::size_t i=l;i<r;++i){auto take=all?r-i:(r-i)%2;if(!take){best_[i]=v;tail_[i]=tail_[r];continue;}
                auto h=take+(past==v?0:nodes_[v].count);nodes_.push_back({c,h,past,take+nodes_[v].len});best_[i]=nodes_.size()-1;
                tail_[i]=std::string(std::min<std::size_t>(2,take),c)+tail_[r];if(tail_[i].size()>2)tail_[i].erase(0,tail_[i].size()-2);}
            r=l;}}
    std::size_t length(std::size_t l)const{return nodes_[best_.at(l)].len;}
    std::string prefix(std::size_t l,std::size_t limit)const{std::string w;for(auto v=best_.at(l);v&&w.size()<limit;v=nodes_[v].next)w.append(std::min(limit-w.size(),nodes_[v].count),nodes_[v].c);return w;}
    const std::string& last_two(std::size_t l)const{return tail_.at(l);}
};
inline std::pair<std::uint64_t,std::string> maximize_palindromic_factors_in_bag(std::string_view s){
    using U=std::uint64_t;std::array<U,256> counts{};U total=0;for(unsigned char c:s){auto v=++counts[c];if(v>std::numeric_limits<U>::max()-total)throw std::overflow_error("palindrome count");total+=v;}
    std::string w;w.reserve(s.size());for(std::size_t c=0;c<256;++c)w.append(counts[c],static_cast<char>(c));return {total,std::move(w)};
}
inline std::optional<std::size_t> minimum_right_rotations_to_word(std::string_view s,std::string_view t){
    if(s.size()!=t.size())return {};
    auto n=s.size();std::array<std::size_t,256> freq{};for(unsigned char c:s)++freq[c];
    for(unsigned char c:t){if(!freq[c])return {};--freq[c];}
    auto inf=n+1;std::vector<std::size_t> dp(n+1,inf),next(n+1);dp[n]=0;
    std::array<std::size_t,256> unreads{};for(unsigned char c:s)++unreads[c];
    for(auto i=n;;--i){auto unreadt=std::array<std::size_t,256>{};for(unsigned char c:t)++unreadt[c];std::fill(next.begin(),next.end(),inf);
        for(auto j=n;;--j){auto cost=dp[j];if(i&&cost<inf)next[j]=std::min(next[j],cost+1);
            if(!j)break;
            auto c=static_cast<unsigned char>(t[j-1]);if(i&&s[i-1]==t[j-1])next[j-1]=std::min(next[j-1],cost);
            if(unreadt[c]>unreads[c])dp[j-1]=std::min(dp[j-1],cost);
            --unreadt[c];}
        if(!i)return dp[0];
        --unreads[static_cast<unsigned char>(s[i-1])];dp.swap(next);}
}
}
