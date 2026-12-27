// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedConstructs.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedConstructs.hpp
#pragma once
#include "PermutationAdvancedProcessQueries.hpp"
#include <functional>
#include <string>

namespace eez::daily::arrangement {
// No contiguous block may consist of exactly the smallest k labels, for each forbidden k.
inline std::optional<std::vector<int>> least_permutation_avoiding_contiguous_low_sets(int n,const std::vector<int>& forbidden){
    if(n<0||n>100000000)throw std::invalid_argument("forbidden set permutation size");
    std::vector<unsigned char> bad(n+1);for(int k:forbidden){if(k<=0||k>n)throw std::invalid_argument("forbidden low set size");bad[k]=1;}
    if(!n)return std::vector<int>{};
    if(bad[1]||bad[n])return std::nullopt;
    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);
    for(int k=2;k<n;++k)if(bad[k])std::swap(p[k-1],p[k]);
    return p;
}

struct RepeatedAddSwap {int left;std::uint64_t repeat;};
struct OneSidedAddSwapSortResult {std::uint64_t count;std::vector<RepeatedAddSwap> runs;};
// (A[i],A[i+1])->(A[i+1]+K,A[i]). Construct nondecreasing result.
// Compressed runs; not a minimum count for N>=3.
inline std::optional<OneSidedAddSwapSortResult> one_sided_add_neighbor_sort(const std::vector<int>& a,int k){
    using U=std::uint64_t;using I=std::int64_t;
    if(k<=0)throw std::invalid_argument("positive swap addition");
    int n=detail::size(a.size());OneSidedAddSwapSortResult out{0,{}};
    if(std::is_sorted(a.begin(),a.end()))return out;
    if(n==2){if(I(a[1])+k>a[0])return std::nullopt;return OneSidedAddSwapSortResult{1,{{0,1}}};}
    U range=U(I(*std::max_element(a.begin(),a.end()))-*std::min_element(a.begin(),a.end())),m=(range+k-1)/k+1;
    for(int i=1;i<n;++i){U repeat=2*U(i)*m+1;if(repeat>std::numeric_limits<U>::max()-out.count)throw std::overflow_error("add swap plan count");out.count+=repeat;out.runs.push_back({i-1,repeat});}
    return out;
}

struct ColorUnlockSortResult {std::uint64_t cost;std::vector<int> recolored;};
// Different-color adjacent swaps are free; paying the original color value to
// recolor an item to a label in [1,N] allows sorting with minimum cost.
inline ColorUnlockSortResult minimum_recolor_cost_for_adjacent_sort(const std::vector<int>& p,const std::vector<int>& color){
    detail::permutation(p);int n=int(p.size());if(int(color.size())!=n)throw std::invalid_argument("color length");
    std::vector<std::vector<int>> groups(n+1);for(int i=0;i<n;++i){int c=color[i];if(c<1||c>n)throw std::invalid_argument("color label");groups[c].push_back(i);}
    std::vector<unsigned char> keep(n);std::vector<int> available,prev(n,-1);
    ColorUnlockSortResult out{0,color};
    for(int c=1;c<=n;++c)if(groups[c].empty())available.push_back(c);else{
        std::vector<int> tails;
        for(int i:groups[c]){
            auto it=std::lower_bound(tails.begin(),tails.end(),i,[&](int x,int y){return p[x]<p[y];});
            if(it!=tails.begin())prev[i]=*std::prev(it);
            if(it==tails.end())tails.push_back(i);else *it=i;
        }
        for(int i=tails.back();i>=0;i=prev[i])keep[i]=1;
    }
    for(int i=0;i<n;++i)if(!keep[i]){out.cost+=color[i];out.recolored[i]=available.back();available.pop_back();}
    return out;
}

struct PreviousSmallerPermutationResult {std::uint32_t count;std::vector<int> permutation;};
// Previous strictly smaller index for each entry; -1 if none.
inline std::optional<PreviousSmallerPermutationResult> count_permutations_from_previous_smaller(const std::vector<int>& previous){
    using namespace weighted_count_detail;
    int n=detail::size(previous.size());if(n>=int(prime))throw std::length_error("previous smaller modulus");
    if(!n)return PreviousSmallerPermutationResult{1,{}};
    std::vector<int> st,left(n,-1),right(n,-1);
    for(int i=0;i<n;++i){
        int x=previous[i],last=-1;if(x>=i||x< -1)throw std::invalid_argument("previous smaller index");
        while(!st.empty()&&st.back()!=x){last=st.back();st.pop_back();}
        if(x!=-1&&st.empty())return std::nullopt;
        if(x!=-1)right[x]=i;
        left[i]=last;st.push_back(i);
    }
    PreviousSmallerPermutationResult out{1,std::vector<int>(n)};
    std::vector<int> order{st.front()},size(n,1);for(std::size_t i=0;i<order.size();++i){int v=order[i];if(left[v]>=0)order.push_back(left[v]);if(right[v]>=0)order.push_back(right[v]);}
    if(int(order.size())!=n)throw std::logic_error("Cartesian tree disconnected");
    std::vector<M> inverse(n+1,1);for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));
    for(int i=n-1;i>=0;--i){int v=order[i];if(left[v]>=0)size[v]+=size[left[v]];if(right[v]>=0)size[v]+=size[right[v]];out.count=mul(out.count,mul(i+1,inverse[size[v]]));out.permutation[v]=i;}
    return out;
}

// Permit swapping two positions that are each a current prefix minimum or maximum.
inline std::optional<std::vector<Swap>> prefix_extrema_swap_sort(std::vector<int> p,int limit=300){
    detail::permutation(p);int n=int(p.size());if(n>limit||n>1000)throw std::length_error("record swap construction limit");
    for(int i=0;i<n;++i)if(i>std::max(p[i],n-1-p[i]))return std::nullopt;
    struct Move{int i,j;bool minimum;};
    auto solve=[&](auto&& self,int l,int r)->std::vector<Move>{
        if(r-l<2)return {};
        std::vector<Move> out;
        auto exchange=[&](int i,int j,bool min){std::swap(p[i],p[j]);out.push_back({i,j,min});};
        if(r-l==2){if(p[l]>p[r-1])exchange(l,r-1,true);return out;}
        bool min=p[r-1]==r-1;
        std::vector<int> record{l};for(int i=l+1;i<r-1;++i)if(min?p[i]<p[record.back()]:p[i]>p[record.back()])record.push_back(i);
        for(int i=int(record.size())-1;i>0;--i)exchange(record[i-1],record[i],min);
        auto middle=self(self,l+1,r-1);
        for(auto move:middle){
            if((p[l]==r-1)!=move.minimum)exchange(l,r-1,p[l]==r-1);
            out.push_back(move);
        }
        if(p[l]==r-1)exchange(l,r-1,true);
        return out;
    };
    auto steps=solve(solve,0,n);std::vector<Swap> out;out.reserve(steps.size());
    for(auto [i,j,min]:steps){(void)min;out.emplace_back(i,j);}return out;
}

// Restore a balanced-label word from the lexicographically least and greatest
// index permutations whose reading is a balanced bracket sequence.
inline std::optional<std::string> brackets_from_extreme_reading_orders(const std::vector<int>& least,const std::vector<int>& greatest){
    detail::permutation(least);detail::permutation(greatest);int n=int(least.size());
    if(n!=int(greatest.size())||n%2)throw std::invalid_argument("bracket order shape");
    std::string s(n,'?');auto force=[&](int i,char c){if(s[i]!='?'&&s[i]!=c)return false;s[i]=c;return true;};
    for(int i=0;i<n;i+=2){
        if(least[i]>least[i+1]&&(!force(least[i],'(')||!force(least[i+1],')')))return std::nullopt;
        if(greatest[i]<greatest[i+1]&&(!force(greatest[i],'(')||!force(greatest[i+1],')')))return std::nullopt;
    }
    if(std::count(s.begin(),s.end(),'(')!=n/2||std::count(s.begin(),s.end(),')')!=n/2)return std::nullopt;
    auto verify=[&](const std::vector<int>& order,bool ascending){
        std::vector<int> open,close;for(int i=0;i<n;++i)(s[i]=='('?open:close).push_back(i);
        if(ascending){std::reverse(open.begin(),open.end());std::reverse(close.begin(),close.end());}
        int balance=0;for(int predicted:order){
            bool take_open=!open.empty()&&(!balance||close.empty()||(ascending?open.back()<close.back():open.back()>close.back()));
            if(take_open){if(open.back()!=predicted)return false;open.pop_back();++balance;}
            else {if(close.empty()||close.back()!=predicted)return false;close.pop_back();--balance;}
        }
        return balance==0;
    };
    return verify(least,true)&&verify(greatest,false)?std::optional<std::string>(s):std::nullopt;
}

struct ModularIncrementPermutationResult {std::uint64_t rounds;std::vector<std::uint64_t> increments;};
// Each round choose exactly m distinct positions and increment mod N.
// Target: all residues appear once. Return exact rounds and per-position totals.
inline std::optional<ModularIncrementPermutationResult> minimum_modular_increments_to_permutation(const std::vector<int>& a,int m){
    using I=std::int64_t;using U=std::uint64_t;
    int n=detail::size(a.size());if(m<=0||m>=n||n>1000000)throw std::invalid_argument("modular increment cardinality/size");
    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});
    I sum=0,lo=0,hi=0;for(int i=0;i<n;++i){if(a[order[i]]<0||a[order[i]]>=n)throw std::invalid_argument("residue range");
        I d=I(i)-a[order[i]];sum+=d;lo=std::min(lo,d);hi=std::max(hi,d);}
    I bound=-lo,numerator=I(m)*hi-sum,den=n-m;
    if(numerator>0)bound=std::max(bound,(numerator+den-1)/den);
    I g=std::gcd(n,m);if(sum%g)return std::nullopt;
    I mod=m/g,r=n/g,s=mod,x=1,y=0;
    while(s){I q=r/s;r%=s;std::swap(r,s);x-=q*y;std::swap(x,y);}
    I residue=((-sum/g)%mod*(x%mod))%mod;if(residue<0)residue+=mod;
    I start=bound+(residue-bound%mod+mod)%mod;
    ModularIncrementPermutationResult out{U((sum+I(n)*start)/m),std::vector<U>(n)};
    for(int i=0;i<n;++i)out.increments[order[i]]=U(start+i-a[order[i]]);
    return out;
}
} // namespace eez::daily::arrangement
