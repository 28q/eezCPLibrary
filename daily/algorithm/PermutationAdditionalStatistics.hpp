// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalStatistics.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalStatistics.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationWeightedCounting.hpp"
#include <bit>
#include <map>

namespace eez::daily::arrangement {
// Inversion count of concatenated blocks p[i]*2^q[j]. p is permutation
// of 1,3,...,2N-1; q a permutation of 0..K-1.
inline std::uint32_t inversion_count_dyadic_product_permutations(const std::vector<int>& p,const std::vector<int>& q){
    using namespace weighted_count_detail;int n=detail::size(p.size()),k=detail::size(q.size());
    std::vector<int> labels;labels.reserve(n);for(int x:p){if(x<=0||!(x&1)||x>2*n-1)throw std::invalid_argument("dyadic odd permutation");labels.push_back((x-1)/2);}
    detail::permutation(labels);detail::permutation(q);if(!n||!k)return 0;
    FenwickTree<int> bitq(k);U invq=0;for(int i=0;i<k;++i){invq+=i-bitq.prefix_sum(q[i]+1);bitq.add(q[i],1);}
    M ans=mul(n,invq%prime);int width=int(std::bit_width(unsigned(2*n-1)));FenwickTree<int> bit(n);
    auto greater=[&](int i,U threshold){return i-bit.prefix_sum(std::min(U(n),(threshold+1)/2));};
    for(int i=0;i<n;++i){U x=p[i];
        for(int d=0;d<k&&d<width;++d)ans=add(ans,mul(k-d,greater(i,x>>d)));
        if(k>width){U a=k-width;ans=add(ans,mul(i,(a*(a+1)/2)%prime));}
        for(int d=1;d<k&&d<=width;++d){U threshold=x<<d;if(threshold>=U(2*n-1))break;ans=add(ans,mul(k-d,greater(i,threshold)));}
        bit.add(labels[i],1);
    }
    return ans;
}

// Count N-wide windows of sum N(N+1)/2 in the lexicographic concatenation of
// all permutations (no need to construct the concatenation).
inline std::uint32_t count_full_sum_windows_in_lex_concatenation(int n,std::uint32_t mod=998244353){
    using namespace counting_detail;require_mod(mod);if(n<1||n>100000000)throw std::invalid_argument("lex concatenation length");
    M product=1%mod,bad=0;for(int i=n;i>=2;--i){product=mul(product,i,mod);bad=add(bad,product,mod);}
    return sub(mul(n,product,mod),bad,mod);
}

// Append rotations of 1..s to make a length-n word. Forbidden pairs are
// (0-based position, 1-based value). Count distinct words, not decompositions.
inline std::uint32_t count_forbidden_cyclic_block_concatenations(int n,const std::vector<Swap>& forbidden,int limit=100){
    using namespace weighted_count_detail;if(n<0||n>limit||n>250)throw std::invalid_argument("cyclic concatenation size");
    std::vector<std::vector<unsigned char>> bad(n,std::vector<unsigned char>(n+1));
    for(auto [i,x]:forbidden){if(i<0||i>=n||x<=0||x>n)throw std::out_of_range("cyclic word forbidden");bad[i][x]=1;}
    std::vector<std::vector<M>> normal(n+1,std::vector<M>(n+1));std::vector<M> total(n+1);total[0]=1;
    for(int i=0;i<n;++i)for(int s=1;i+s<=n;++s)for(int r=1;r<=s;++r){
        M ways=sub(total[i],r>1?normal[i][r-1]:0);if(!ways)continue;
        bool ok=true;for(int j=0;j<s;++j)if(bad[i+j][(j+r-1)%s+1]){ok=false;break;}if(!ok)continue;
        total[i+s]=add(total[i+s],ways);if(r==1)normal[i+s][s]=add(normal[i+s][s],ways);
    }
    return total[n];
}

// Count i<j with (p[i]+1)*(p[j]+1) divisible by (i+1)*(j+1).
inline std::uint64_t count_permutation_index_product_divisibility_pairs(const std::vector<int>& p){
    using U=std::uint64_t;detail::permutation(p);int n=int(p.size());std::vector<int> smallest(n+1);
    for(int i=2;i<=n;++i)if(!smallest[i]){smallest[i]=i;if(i<=n/i)for(int j=i*i;j<=n;j+=i)if(!smallest[j])smallest[j]=i;}
    std::vector<Swap> keys;std::vector<int> divisors;
    for(int i=1;i<=n;++i){
        int x=p[i-1]+1,g=std::gcd(i,x),a=x/g,b=i/g;divisors={1};
        for(;a>1;){int prime=smallest[a],power=1,old=int(divisors.size());while(a%prime==0){a/=prime;power*=prime;for(int j=0;j<old;++j)divisors.push_back(divisors[j]*power);}}
        for(int d:divisors)keys.emplace_back(b,d);
    }
    std::sort(keys.begin(),keys.end());std::vector<std::pair<Swap,int>> count;
    for(auto x:keys){if(count.empty()||count.back().first!=x)count.emplace_back(x,1);else ++count.back().second;}
    U ans=0;for(auto [key,num]:count){auto [b,d]=key;if(b>d)continue;if(b==d){ans+=U(num)*(num-1)/2;continue;}
        auto it=std::lower_bound(count.begin(),count.end(),Swap{d,b},[](const auto& r,Swap key){return r.first<key;});if(it!=count.end()&&it->first==Swap{d,b})ans+=U(num)*it->second;}
    return ans;
}

// Values 1..N (p is zero-based). Count all 1<=L<=R<=2N such that
// swapping labels x,y only when L<=x+y<=R permits sorting.
inline std::uint64_t count_value_sum_ranges_allowing_sort(const std::vector<int>& p){
    using U=std::uint64_t;detail::permutation(p);int n=int(p.size()),lo=n+1,hi=0,same=-1;bool single=true;
    for(int i=0;i<n;++i)if(p[i]!=i){lo=std::min(lo,i+1);hi=std::max(hi,i+1);int sum=i+p[i]+2;if(same<0)same=sum;else if(same!=sum)single=false;}
    if(hi==0)return U(2*n)*(2*n+1)/2;
    U ans=single;for(int l=1;l<=lo+n;++l){int r=std::max(l+1,hi+1);if(r<=2*n)ans+=2*n-r+1;}return ans;
}

// One optional arbitrary interval shuffle containing exactly K ones in a
// binary word. Count distinct outcomes modulo 998244353.
inline std::uint32_t count_binary_shuffle_exactly_k_ones(const std::vector<int>& a,int k){
    using namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime)||k<0)throw std::invalid_argument("binary shuffle bounds");
    std::vector<int> pos{-1};for(int i=0;i<n;++i){if(a[i]==1)pos.push_back(i);else if(a[i]!=0)throw std::invalid_argument("binary shuffle value");}
    int m=int(pos.size())-1;pos.push_back(n);if(!k||k>m)return 1;
    Binomial bin(n);M ans=0;
    for(int i=1;i+k-1<=m;++i){int l=pos[i-1]+1,r=pos[i+k];ans=add(ans,bin.choose(r-l,k));if(i>1)ans=sub(ans,bin.choose(pos[i+k-1]-l,k-1));}
    return ans;
}

// Count subsequences split into at most two nondecreasing subsequences
// (equivalently no strictly decreasing triple), including the empty one.
inline std::uint32_t count_two_monotone_rail_subsequences(const std::vector<int>& a,int limit=3000){
    using namespace counting_detail;constexpr M mod=1000000007;int n=detail::size(a.size());if(n>limit||n>5000)throw std::length_error("two rail subsequences quadratic limit");
    std::vector<int> values=a;std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());int m=int(values.size()),width=m+2;
    std::vector<M> row(std::size_t(m+1)*width),col(row.size());
    auto update=[&](auto& bit,int r,int k,M x){for(int i=k+1;i<width;i+=i&-i){auto& v=bit[std::size_t(r)*width+i];v=add(v,x,mod);}};
    auto prefix=[&](const auto& bit,int r,int k){M ans=0;for(int i=k+1;i;i-=i&-i)ans=add(ans,bit[std::size_t(r)*width+i],mod);return ans;};
    auto put=[&](int x,int y,M c){update(row,x,y,c);update(col,y,x,c);};
    put(0,0,1);M total=1;std::vector<M> ways(m+1);
    for(int x:a){
        int v=int(std::lower_bound(values.begin(),values.end(),x)-values.begin())+1;
        for(int smaller=0;smaller<=v;++smaller)ways[smaller]=prefix(row,smaller,v);
        for(int larger=v+1;larger<=m;++larger)ways[larger]=prefix(col,larger,v);
        for(int i=0;i<=m;++i){total=add(total,ways[i],mod);if(ways[i]){if(i<=v)put(i,v,ways[i]);else put(v,i,ways[i]);}}
    }
    return total;
}

// Sum the maximum packing count of pairwise disjoint length-K permutation
// windows over all words of length N on K symbols modulo 998244353.
inline std::uint32_t sum_disjoint_permutation_window_packing(int n,int k,int limit=4000){
    using namespace weighted_count_detail;if(n<0||k<=0||n>limit||k>=int(prime))throw std::invalid_argument("permutation window packing bounds");
    if(k>n)return 0;
    std::vector<M> count(k),score(k),nc(k),ns(k);count[0]=1;
    for(int i=0;i<n;++i){
        std::fill(nc.begin(),nc.end(),0);std::fill(ns.begin(),ns.end(),0);
        M suffix_count=0,suffix_score=0;
        for(int j=k-1;j>=0;--j){
            suffix_count=add(suffix_count,count[j]);suffix_score=add(suffix_score,score[j]);
            if(j){nc[j]=add(nc[j],suffix_count);ns[j]=add(ns[j],suffix_score);}
            int next=(j+1)%k;M mult=M(k-j);
            nc[next]=add(nc[next],mul(count[j],mult));ns[next]=add(ns[next],mul(add(score[j],next==0?count[j]:0),mult));
        }
        count.swap(nc);score.swap(ns);
    }
    M ans=0;for(M x:score)ans=add(ans,x);return ans;
}

// Count ordered pairs p<q lexicographically but inv(p)>inv(q), arbitrary
// positive modulus. N<=50 by default.
inline std::uint32_t count_abnormal_permutation_pairs(int n,std::uint32_t mod,int limit=50){
    using namespace counting_detail;require_mod(mod);if(n<0||n>limit||n>100)throw std::invalid_argument("abnormal permutation pairs bounds");
    std::vector<M> prefix_ways(n+1,1%mod);for(int m=n-1;m>=0;--m)prefix_ways[m]=mul(prefix_ways[m+1],m+1,mod);
    std::vector<M> hist{M(1%mod)};M answer=0;
    for(int m=2;m<=n;++m){
        // Extend the histogram from m-2 labels to m-1 labels.
        std::vector<M> next(hist.size()+m-2);M window=0;
        for(int x=0;x<int(next.size());++x){if(x<int(hist.size()))window=add(window,hist[x],mod);if(x>=m-1&&x-(m-1)<int(hist.size()))window=sub(window,hist[x-(m-1)],mod);next[x]=window;}
        hist.swap(next);std::vector<M> prefix(hist.size());M sum=0;for(std::size_t i=0;i<hist.size();++i){sum=add(sum,hist[i],mod);prefix[i]=sum;}
        M ways=0;for(int gap=1;gap<m;++gap){M d=0;for(int x=gap+1;x<int(hist.size());++x)d=add(d,mul(hist[x],prefix[x-gap-1],mod),mod);ways=add(ways,mul(m-gap,d,mod),mod);}
        answer=add(answer,mul(prefix_ways[m],ways,mod),mod);
    }
    return answer;
}

// Sum over permutations of the count of nonempty consecutive subarrays whose
// values form an interval of consecutive integers. Arbitrary positive mod.
inline std::uint32_t sum_framed_segments_over_permutations(int n,std::uint32_t mod){
    using namespace counting_detail;require_mod(mod);if(n<0||n>100000000)throw std::invalid_argument("framed segment length");
    auto fac=factorials(n,mod);M ans=0;for(int k=1;k<=n;++k){M x=mul(n-k+1,n-k+1,mod);ans=add(ans,mul(x,mul(fac[k],fac[n-k],mod),mod),mod);}return ans;
}
} // namespace eez::daily::arrangement
