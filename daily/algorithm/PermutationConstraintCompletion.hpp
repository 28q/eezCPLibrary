// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCompletion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCompletion.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include <map>
#include <set>

namespace eez::daily::arrangement {
// The cut profile is min(max on left, max on right); values 0..N-1.
inline std::uint32_t count_permutations_from_cut_maxima(const std::vector<int>& cuts){
    using namespace counting_detail;constexpr M mod=998244353;
    int n=detail::size(cuts.size())+1;if(n==1)return 1;
    if(n>=int(mod))throw std::length_error("cut maxima modulus");
    int first=n,last=-1;
    for(int i=0;i<n-1;++i){if(cuts[i]<0||cuts[i]>=n)return 0;if(cuts[i]==n-2){first=std::min(first,i);last=i;}}
    if(last<0)return 0;
    auto count=[&](int t){
        std::vector<unsigned char> used(n);std::vector<int> upper(n);
        used[n-1]=1;int prior=-1;
        for(int i=0;i<t;++i){
            int x=cuts[i];if(x<prior)return M(0);
            if(x>prior){if(used[x])return M(0);used[x]=1;}else ++upper[x];
            prior=x;
        }
        prior=-1;
        for(int i=n-1;i>t;--i){
            int x=cuts[i-1];if(x<prior)return M(0);
            if(x>prior){if(used[x])return M(0);used[x]=1;}else ++upper[x];
            prior=x;
        }
        M ans=1;int available=0;
        for(int i=0;i<n;++i){available+=!used[i];for(int j=0;j<upper[i];++j){if(!available)return M(0);ans=mul(ans,available--,mod);}}
        return ans;
    };
    return add(count(first),count(last+1),mod);
}

// Restore a lexicographically least permutation b commuting with p,
// whose specified entries are given, -1 marks any hole.
inline std::optional<std::vector<int>> complete_commuting_permutation(const std::vector<int>& p,std::vector<int> b){
    detail::permutation(p);int n=int(p.size());if(int(b.size())!=n)throw std::invalid_argument("partial commuting length");
    std::vector<int> comp(n,-1),position(n),target,offset;
    std::vector<std::vector<int>> cycles;
    for(int i=0;i<n;++i)if(comp[i]<0){
        int c=int(cycles.size());cycles.emplace_back();
        for(int j=i;comp[j]<0;j=p[j]){comp[j]=c;position[j]=int(cycles[c].size());cycles[c].push_back(j);}
    }
    int m=int(cycles.size());target.assign(m,-1);offset.assign(m,-1);
    std::vector<int> used(m,-1);std::vector<unsigned char> specified(n);
    for(int i=0;i<n;++i)if(b[i]!=-1){
        int j=b[i];if(j<0||j>=n||specified[j])return std::nullopt;specified[j]=1;
        int x=comp[i],y=comp[j],len=int(cycles[x].size());if(len!=int(cycles[y].size()))return std::nullopt;
        int off=(position[j]-position[i]+len)%len;
        if(target[x]>=0&&(target[x]!=y||offset[x]!=off))return std::nullopt;
        if(used[y]>=0&&used[y]!=x)return std::nullopt;
        target[x]=y;offset[x]=off;used[y]=x;
    }
    std::map<int,std::set<int>> free;
    for(int c=0;c<m;++c)if(used[c]<0)free[int(cycles[c].size())].insert(c);
    for(int x=0;x<m;++x){
        int len=int(cycles[x].size());
        if(target[x]<0){auto& options=free[len];if(options.empty())return std::nullopt;target[x]=*options.begin();offset[x]=0;options.erase(options.begin());}
        for(int j=0;j<len;++j)b[cycles[x][j]]=cycles[target[x]][(j+offset[x])%len];
    }
    return b;
}

// For a permutation, exchange i<->i+2 and i+1<->i+3 simultaneously.
// Return lexicographically least reachable permutation.
inline std::vector<int> least_quartet_swap_permutation(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(n<4)return p;
    std::array<std::vector<int>,2> rail;
    for(int i=0;i<n;++i)rail[i%2].push_back(p[i]);
    for(auto& a:rail)std::sort(a.begin(),a.end());
    std::vector<int> q(n);for(int i=0;i<n;++i)q[i]=rail[i%2][i/2];
    auto inverse=move_detail::inverse(q);std::vector<int> relative(n);for(int i=0;i<n;++i)relative[i]=inverse[p[i]];
    std::vector<unsigned char> visited(n);int cycles=0;
    for(int i=0;i<n;++i)if(!visited[i]){++cycles;for(int j=i;!visited[j];j=relative[j])visited[j]=1;}
    if((n-cycles)&1)std::swap(q[n-1],q[n-3]);
    return q;
}

// Initially p is known. Erase the given positions persistently. For each
// prefix of erasures return minimum # independent writes A[i]=i to an arbitrary permutation.
inline std::vector<int> repair_counts_for_permutation_erasures(const std::vector<int>& p,const std::vector<int>& erasures){
    detail::permutation(p);int n=int(p.size());
    std::vector<int> cycle(n,-1),length;for(int i=0;i<n;++i)if(cycle[i]<0){
        int c=int(length.size()),l=0;for(int j=i;cycle[j]<0;j=p[j]){cycle[j]=c;++l;}length.push_back(l);}
    std::vector<unsigned char> touched(length.size());std::vector<int> answer;int count=0;
    for(int i:erasures){if(i<0||i>=n)throw std::out_of_range("erased position");int c=cycle[i];if(!touched[c]){touched[c]=1;count+=length[c];}answer.push_back(count);}
    return answer;
}

struct CrossedColumnSortResult {std::vector<int> first,second;};
// Operation on two distinct columns: cross-swap the four entries.
// Labels in both rows are all distinct; row values may be arbitrary integers.
inline std::optional<CrossedColumnSortResult> sort_two_rows_by_crossed_column_swaps(const std::vector<int>& a,const std::vector<int>& b){
    int n=detail::size(a.size());if(int(b.size())!=n)throw std::invalid_argument("cross-column length");
    std::set<int> labels(a.begin(),a.end());labels.insert(b.begin(),b.end());if(labels.size()!=std::size_t(n)*2)throw std::invalid_argument("distinct crossed-column values");
    if(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()))return CrossedColumnSortResult{a,b};
    if(n==2){if(a[0]>a[1]&&b[0]>b[1])return CrossedColumnSortResult{{b[1],b[0]},{a[1],a[0]}};return std::nullopt;}
    int parity=0;std::vector<Swap> pairs;for(int i=0;i<n;++i){parity^=a[i]>b[i];pairs.emplace_back(std::min(a[i],b[i]),std::max(a[i],b[i]));}
    std::sort(pairs.begin(),pairs.end());for(int i=1;i<n;++i)if(pairs[i-1].second>pairs[i].second)return std::nullopt;
    CrossedColumnSortResult out;out.first.resize(n);out.second.resize(n);
    for(int i=0;i<n;++i){out.first[i]=pairs[i].first;out.second[i]=pairs[i].second;}
    if(!parity)return out;
    for(int l=0;l<n;){int r=l+1;while(r<n&&pairs[r-1].second>pairs[r].first)++r;
        if((r-l)&1){for(int i=l;i<r;++i)std::swap(out.first[i],out.second[i]);return out;}l=r;}
    return std::nullopt;
}

// The lexicographic K-th permutation maximizing sum of minima of all nonempty
// subarrays, rank is 1-based and saturates at uint64_t's maximum representable rank.
inline std::optional<std::vector<int>> kth_max_subarray_minima_permutation(int n,std::uint64_t rank){
    using U=std::uint64_t;if(n<0||n>100000000||!rank)throw std::invalid_argument("subarray minima rank");
    auto ways=[](int n)->U{return n<=1?1:n>64?std::numeric_limits<U>::max():U(1)<<(n-1);};
    if(rank>ways(n))return std::nullopt;
    std::vector<int> out(n);int l=0,r=n-1;
    for(int x=0;x<n;++x){U first=ways(n-x-1);if(rank<=first)out[l++]=x;else{rank-=first;out[r--]=x;}}
    return out;
}

// K distinct permutations of labels 1..N, having equal sum in every column.
inline std::optional<std::vector<std::vector<int>>> harmonious_distinct_permutations(int n,int k,std::size_t output_limit=1000000){
    if(n<1||k<1)throw std::invalid_argument("harmonious dimensions");
    if(std::size_t(n)>output_limit/std::size_t(k))throw std::length_error("harmonious output limit");
    if(n==1)return k==1?std::optional<std::vector<std::vector<int>>>(std::vector<std::vector<int>>{{1}}):std::nullopt;
    std::uint64_t fac=1;for(int i=2;i<=n&&fac<=std::uint64_t(k)+1;++i)fac*=i;
    if(fac<std::uint64_t(k)||((k&1)&&(!(n&1)||k==1||fac==std::uint64_t(k)+1)))return std::nullopt;
    std::vector<std::vector<int>> out;std::set<std::vector<int>> banned;
    auto complement=[&](std::vector<int> p){for(int& x:p)x=n+1-x;return p;};
    if(k&1){
        int h=n/2;std::vector<int> p(n),q(n),r(n);
        for(int i=0;i<n;++i){p[i]=i+1;q[i]=(i+h)%n+1;r[i]=3*(h+1)-p[i]-q[i];}
        for(auto a:{p,q,r}){banned.insert(a);banned.insert(complement(a));out.push_back(std::move(a));}
    }
    std::vector<int> p(n);std::iota(p.begin(),p.end(),1);
    while(int(out.size())<k){auto q=complement(p);if(p<q&&!banned.contains(p)){out.push_back(p);out.push_back(std::move(q));}
        if(int(out.size())<k&&!std::next_permutation(p.begin(),p.end()))throw std::logic_error("harmonious enumeration");}
    return out;
}

// Simultaneously keep only entries greater than all their existing neighbors.
// Construct a permutation whose size becomes one exactly at round k.
inline std::optional<std::vector<int>> permutation_for_exact_peak_erosion_rounds(int n,int k){
    if(n<=0||n>100000000||k<0)throw std::invalid_argument("peak erosion dimensions");
    if(k==0)return n==1?std::optional<std::vector<int>>(std::vector<int>{0}):std::nullopt;
    int min_size=2;for(int i=1;i<k;++i){if(min_size>n/2+1)return std::nullopt;min_size=2*min_size-1;}
    if(min_size>n)return std::nullopt;
    auto make=[&](auto&&self,int length,int rounds)->std::vector<int>{
        if(rounds==1){std::vector<int> a(length);std::iota(a.begin(),a.end(),0);return a;}
        int survivors=(1<<(rounds-2))+1;
        auto p=self(self,survivors,rounds-1);std::vector<int> a;int low=length-survivors-1;
        for(int i=0;i<survivors;++i){a.push_back(p[i]+length-survivors);if(i+1<survivors)a.push_back(low--);}
        while(low>=0)a.push_back(low--);
        return a;
    };
    return make(make,n,k);
}

// Both inv(q) and inv(q[p[i]]) are counted; find a permutation with sum K.
inline std::optional<std::vector<int>> permutation_for_composite_inversion_sum(const std::vector<int>& p,std::uint64_t k){
    using U=std::uint64_t;detail::permutation(p);int n=int(p.size());
    auto pos=move_detail::inverse(p);FenwickTree<int> bit(n);std::vector<int> block(n);U inversions=0;
    for(int i=0;i<n;++i){block[i]=bit.prefix_sum(pos[i]);inversions+=i-block[i];bit.add(pos[i],1);}
    U total=U(n)*(n?U(n-1):0)/2;if(k<inversions||k>2*total-inversions||((k-inversions)&1))return std::nullopt;
    U need=(k-inversions)/2;std::vector<int> order;int x=n-1;
    while(x>=0&&need>=U(block[x])){need-=block[x];order.push_back(x--);}
    if(x>=0){int at=x;while(need){--at;need-=pos[at]<pos[x];}
        for(int i=0;i<at;++i)order.push_back(i);
        order.push_back(x);for(int i=at;i<x;++i)order.push_back(i);}
    std::vector<int> q(n);for(int i=0;i<n;++i)q[order[i]]=i;return q;
}

// A permutation of 1..N whose N nonempty prefix sums modulo N are all distinct.
inline std::optional<std::vector<int>> permutation_with_distinct_prefix_residues(int n){
    if(n<=0||n>100000000)throw std::invalid_argument("prefix residues length");
    if(n==1)return std::vector<int>{1};
    if(n&1)return std::nullopt;
    std::vector<int> p(n);p[0]=n;for(int i=1;i<n;++i)p[i]=(i&1)?i:n-i;return p;
}
} // namespace eez::daily::arrangement
