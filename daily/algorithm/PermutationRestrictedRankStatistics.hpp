// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRestrictedRankStatistics.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRestrictedRankStatistics.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
namespace eez::daily::arrangement {
namespace restricted_rank_detail {
inline constexpr std::int64_t mod=998244353;
inline std::int64_t mul(std::int64_t a,std::int64_t b){return a*b%mod;}
inline std::int64_t factorial(int n){std::int64_t z=1;for(int i=2;i<=n;++i)z=mul(z,i);return z;}
inline std::int64_t power(std::int64_t a,int e){std::int64_t r=1;for(;e;e>>=1,a=mul(a,a))if(e&1)r=mul(r,a);return r;}
inline std::int64_t norm(std::int64_t x){x%=mod;return x<0?x+mod:x;}
}
inline std::uint32_t sum_run_counts_over_index_permutations(const std::vector<int>& a) {
    using namespace restricted_rank_detail;
    int n=detail::size(a.size());if(!n)return 0;
    std::map<int,int> f;for(int x:a)++f[x];std::int64_t same=0;
    for(auto&[x,c]:f){(void)x;same=(same+std::int64_t(c)*(c-1))%mod;}
    return std::uint32_t(mul(factorial(n-1),norm(std::int64_t(n)*n-same)));
}
class GcdRestrictedPermutationInversionSum {
    using I=std::int64_t;using U=std::uint32_t;
    int n_,free_,max_position_=-1;I ways_=1,free_max_contribution_=0;
    std::vector<int> remaining_,specified_;
    std::vector<I> inv_;
    static int checked(int n){if(n<1||n>2000000)throw std::invalid_argument("N outside 1..2000000");return n;}
public:
    explicit GcdRestrictedPermutationInversionSum(int n):n_(checked(n)),free_(n_),remaining_(n_+1),specified_(n_),inv_(n_+1) {
        using namespace restricted_rank_detail;
        inv_[1]=1;for(int i=2;i<=n_;++i)inv_[i]=mod-mul(mod/i,inv_[mod%i]);
        for(int i=1;i<=n_;++i){++remaining_[std::gcd(i,n_)];ways_=mul(ways_,i);}
        free_max_contribution_=std::int64_t(n_)*(n_-1)/2%mod;
    }
    U ways() const{return U(ways_);}
    U inversion_sum() const {
        using namespace restricted_rank_detail;
        if(!ways_)return 0;
        I base=mul(mul(n_-1,n_-2),748683265); // inverse of 4
        if(n_==1)base=0;
        I extra=max_position_>=0?n_-1-max_position_:mul(free_max_contribution_,inv_[free_]);
        return U(mul(ways_,norm(base+extra)));
    }
    U specify(int i,int g){
        using namespace restricted_rank_detail;
        if(i<0||i>=n_||specified_[i]||g<1||g>n_||n_%g)throw std::invalid_argument("invalid or repeated restriction");
        specified_[i]=g;if(g==n_)max_position_=i;
        ways_=mul(mul(ways_,remaining_[g]),inv_[free_]);if(remaining_[g])--remaining_[g];
        --free_;free_max_contribution_=norm(free_max_contribution_-(n_-1-i));
        return inversion_sum();
    }
};
// Joint inversion/descent counts with k<=11, N may be close to the modulus.
class SmallInversionDescentPermutationIndex {
    using I=std::int64_t;
    static constexpr int K=11,L=22;
    struct Component{int len,inv,desc;I cnt;};
    static std::vector<Component> components(){
        std::vector<Component> c;
        for(int n=2;n<=K+1;++n){
            std::array<std::array<I,K+1>,K+1> cnt{};
            std::vector<int> rem(n);std::iota(rem.begin(),rem.end(),0);
            auto dfs=[&](auto&& self,int pos,int inv,int desc,int last,int maximum)->void{
                if(pos==n){++cnt[inv][desc];return;}
                for(int rank=0;rank<int(rem.size())&&inv+rank<=K;++rank){
                    int x=rem[rank],mx=std::max(maximum,x);
                    if(pos+1<n&&mx==pos)continue;
                    rem.erase(rem.begin()+rank);
                    self(self,pos+1,inv+rank,desc+(pos>0&&last>x),x,mx);
                    rem.insert(rem.begin()+rank,x);
                }
            };dfs(dfs,0,0,0,-1,-1);
            for(int k=1;k<=K;++k)for(int x=1;x<=k;++x)if(cnt[k][x])c.push_back({n,k,x,cnt[k][x]});
        }return c;
    }
    static constexpr std::size_t index(int k,int d,int l,int r){return (((std::size_t(k)*(K+1)+d)*(L+1)+l)*(K+1)+r);}
    std::vector<I> dp_;
public:
    SmallInversionDescentPermutationIndex():dp_(index(K,K,L,K)+1){
        using namespace restricted_rank_detail;
        auto c=components();dp_[0]=1;
        for(int k=0;k<K;++k)for(int d=0;d<=k;++d)for(int l=0;l<=2*k;++l)for(int r=0;r<=k;++r){
            I z=dp_[index(k,d,l,r)];if(!z)continue;
            for(auto x:c){if(k+x.inv>K||l+x.len>L)continue;
                auto& v=dp_[index(k+x.inv,d+x.desc,l+x.len,r+1)];v=(v+mul(z,x.cnt))%mod;}
        }
    }
    std::uint32_t count(int n,int inversions,int descents)const{
        using namespace restricted_rank_detail;
        if(n<0||n>=mod||inversions<0||inversions>K||descents<0)throw std::invalid_argument("invalid N or inversion/descents");
        if(descents>inversions)return 0;
        std::array<I,K+1> inv{};inv[1]=1;for(int i=2;i<=K;++i)inv[i]=mod-mul(mod/i,inv[mod%i]);
        I answer=0;
        for(int l=0;l<=std::min(L,n);++l){
            I binom=1;
            for(int r=0;r<=inversions;++r){
                if(r){binom=mul(binom,n-l+r);binom=mul(binom,inv[r]);}
                answer=(answer+mul(binom,dp_[index(inversions,descents,l,r)]))%mod;
            }
        }return std::uint32_t(answer);
    }
};
// All obtainable distinct permutations from disjoint interval reversals with
// sum(len-1)<=budget. Rank is zero-based, budget <=4, N<=30000.
class DisjointReversalRankIndex {
    using U=std::uint64_t;
    int n_,budget_;std::vector<int> p_;
    std::vector<std::array<U,5>> ways_,prefix_;
public:
    DisjointReversalRankIndex(std::vector<int> p,int budget):n_(detail::size(p.size())),budget_(budget),p_(std::move(p)){
        if(n_>30000||budget<0||budget>4)throw std::invalid_argument("N<=30000 and 0<=budget<=4 required");
        detail::permutation(p_);ways_.resize(n_+1);prefix_.resize(n_+1);
        ways_[n_].fill(1);
        for(int i=n_-1;i>=0;--i)for(int b=0;b<=budget_;++b)
            for(int len=1;len<=b+1&&i+len<=n_;++len)ways_[i][b]+=ways_[i+len][b-len+1];
        for(int i=0;i<n_;++i)for(int b=0;b<=budget_;++b){
            U z=0;for(int len=2;len<=b+1&&i+len<=n_;++len)if(p_[i+len-1]<p_[i])z+=ways_[i+len][b-len+1];
            prefix_[i+1][b]=prefix_[i][b]+z;
        }
    }
    U count()const{return ways_[0][budget_];}
    std::optional<std::vector<Interval>> unrank(U rank)const{
        if(rank>=count())return std::nullopt;
        int i=0,b=budget_;std::vector<Interval> ans;
        while(i<n_&&b){
            int l=i,r=n_+1;while(r-l>1){int m=l+(r-l)/2;U z=prefix_[m][b]-prefix_[i][b];if(rank>=z&&rank-z<ways_[m][b])l=m;else r=m;}
            rank-=prefix_[l][b]-prefix_[i][b];i=l;if(i==n_)break;
            std::vector<int> len;for(int s=1;s<=b+1&&i+s<=n_;++s)len.push_back(s);
            std::sort(len.begin(),len.end(),[&](int x,int y){return p_[i+x-1]<p_[i+y-1];});
            bool selected=false;for(int s:len){U z=ways_[i+s][b-s+1];if(rank>=z){rank-=z;continue;}if(s>1)ans.emplace_back(i,i+s);i+=s;b-=s-1;selected=true;break;}
            if(!selected)throw std::logic_error("rank partition");
        }return ans;
    }
    std::optional<int> at(U rank,int position)const{
        if(position<0||position>=n_)throw std::out_of_range("position");
        auto r=unrank(rank);if(!r)return std::nullopt;for(auto[l,u]:*r)if(l<=position&&position<u)return p_[l+u-1-position];return p_[position];
    }
};
// Apply d-sorting to windows [i,i+k) for every i from 0 to N-k.
inline std::vector<int> rolling_residue_window_shuffle_indices(int n,int k,int d){
    if(n<1||n>100000000||k<1||k>n||d<1||d>k)throw std::invalid_argument("invalid N,K,D");
    std::vector<int> order, f(k), g(k);order.reserve(k);
    for(int j=0;j<d;++j)for(int x=j;x<k;x+=d)order.push_back(x);
    for(int j=0;j<k;++j){f[order[j]]=j;g[order[j]]=(j+k-1)%k;}
    std::vector<int> cid(k,-1),offset(k),data(k);std::iota(data.begin(),data.end(),0);
    std::vector<std::vector<int>> cycles;
    for(int x=0;x<k;++x)if(cid[x]<0){int i=int(cycles.size());std::vector<int> v;for(int y=x;cid[y]<0;y=g[y]){cid[y]=i;offset[y]=int(v.size());v.push_back(y);}cycles.push_back(std::move(v));}
    auto slot=[&](int x,int t){const auto& v=cycles[cid[x]];int len=int(v.size());return v[(offset[x]-t%len+len)%len];};
    std::vector<int> result;result.reserve(n);
    for(int t=0;t<n-k;++t){int x=slot(order[0],t);result.push_back(data[x]);data[x]=t+k;}
    for(int x:order)result.push_back(data[slot(x,n-k)]);
    return result;
}
template<class T>
std::vector<T> rolling_residue_window_shuffle(const std::vector<T>& a,int k,int d){
    auto p=rolling_residue_window_shuffle_indices(detail::size(a.size()),k,d);std::vector<T> out;out.reserve(a.size());for(int i:p)out.push_back(a[i]);return out;
}
} // namespace eez::daily::arrangement
