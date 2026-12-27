// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationDynamicSortability.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationDynamicSortability.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include <bit>
#include <cstdint>
#include <limits>
#include <numeric>
#include <string>
#include <vector>

namespace eez::daily::arrangement {
// Minimum k such that arbitrary exchanges of indices i,j with (i xor j)<=k
// suffice to sort the current array. Supports persistent element updates.
class DynamicXorIndexSortThreshold {
    struct Node{int lo=0,hi=0;unsigned answer=0;bool valid=false;};
    int n_;std::size_t leaves_;std::vector<Node> tree_;
    static Node merge(Node a,Node b,unsigned half){
        if(!a.valid)return b;
        if(!b.valid)return a;
        return {std::min(a.lo,b.lo),std::max(a.hi,b.hi),a.hi>b.lo?half:std::max(a.answer,b.answer),true};
    }
public:
    explicit DynamicXorIndexSortThreshold(const std::vector<int>& a):n_(detail::size(a.size())),leaves_(std::bit_ceil(std::max(std::size_t(1),a.size()))),tree_(2*leaves_){
        for(int i=0;i<n_;++i)tree_[leaves_+i]={a[i],a[i],0,true};
        for(std::size_t i=leaves_-1;i>0;--i){
            unsigned half=unsigned(leaves_/(std::size_t(1)<<std::bit_width(i)));
            tree_[i]=merge(tree_[2*i],tree_[2*i+1],half);
        }
    }
    unsigned minimum_threshold()const{return tree_[1].answer;}
    unsigned assign(int i,int value){
        if(i<0||i>=n_)throw std::out_of_range("xor sorting position");
        std::size_t v=leaves_+i;tree_[v]={value,value,0,true};unsigned half=1;
        for(v/=2;v;v/=2,half*=2)tree_[v]=merge(tree_[2*v],tree_[2*v+1],half);
        return minimum_threshold();
    }
};

// Find the largest K for which exchanges of values with absolute difference
// >=K permit sorting. nullopt = already sorted, so K is unbounded.
inline std::optional<std::uint64_t> maximum_value_gap_sort_threshold(const std::vector<int>& a){
    using U=std::uint64_t;using I=std::int64_t;
    auto b=a;std::sort(b.begin(),b.end());if(a==b)return std::nullopt;
    U out=std::numeric_limits<U>::max();
    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i])out=std::min(out,U(std::max(I(a[i])-b.front(),I(b.back())-a[i])));
    return out;
}

// Check whether one optional distance-two exchange (cost 1), plus arbitrary
// adjacent exchanges, strictly improves the shortest sort distance in a range.
class DistanceTwoSortShortcutIndex {
    int n_;std::vector<int> first_bad_end_;
public:
    explicit DistanceTwoSortShortcutIndex(const std::vector<int>& p):n_(detail::size(p.size())),first_bad_end_(p.size()+1,n_+1){
        detail::permutation(p);std::vector<int> previous(n_,-1),stack;
        for(int i=0;i<n_;++i){while(!stack.empty()&&p[stack.back()]<p[i])stack.pop_back();if(!stack.empty())previous[i]=stack.back();stack.push_back(i);}
        stack.clear();
        for(int i=n_-1;i>=0;--i){while(!stack.empty()&&p[stack.back()]>p[i])stack.pop_back();if(!stack.empty()&&previous[i]>=0)first_bad_end_[previous[i]]=std::min(first_bad_end_[previous[i]],stack.back()+1);stack.push_back(i);}
        for(int i=n_-1;i>=0;--i)first_bad_end_[i]=std::min(first_bad_end_[i],first_bad_end_[i+1]);
    }
    bool shortcut_improves(int l,int r)const{
        if(l<0||l>r||r>n_)throw std::out_of_range("sort shortcut range");
        return first_bad_end_[l]<=r;
    }
    bool perfect(int l,int r)const{return !shortcut_improves(l,r);}
};

// Independent +k mod m operations may change each element any number of times.
// Persistent point assignments, independent sortability queries.
class DynamicModularAdditionSortability {
    int modulus_;std::vector<int> a_,divisors_,descents_;
public:
    explicit DynamicModularAdditionSortability(std::vector<int> a,int modulus):modulus_(modulus),a_(std::move(a)){
        if(modulus<=0||modulus>1000000000)throw std::invalid_argument("modular sorting modulus");
        for(int x:a_)if(x<0||x>=modulus_)throw std::invalid_argument("residue range");
        for(int d=1;d<=modulus_/d;++d)if(modulus_%d==0){divisors_.push_back(d);if(d!=modulus_/d)divisors_.push_back(modulus_/d);}
        std::sort(divisors_.begin(),divisors_.end());descents_.resize(divisors_.size());
        for(std::size_t t=0;t<divisors_.size();++t){int g=divisors_[t];for(std::size_t i=1;i<a_.size();++i)descents_[t]+=a_[i-1]%g>a_[i]%g;}
    }
    void assign(int i,int value){
        if(i<0||std::size_t(i)>=a_.size()||value<0||value>=modulus_)throw std::out_of_range("modular sorting assignment");
        for(std::size_t t=0;t<divisors_.size();++t){
            int g=divisors_[t],old=a_[i]%g,x=value%g;
            if(i)descents_[t]+=int(a_[i-1]%g>x)-int(a_[i-1]%g>old);
            if(std::size_t(i+1)<a_.size())descents_[t]+=int(x>a_[i+1]%g)-int(old>a_[i+1]%g);
        }
        a_[i]=value;
    }
    bool sortable(int k)const{
        if(k<0)throw std::invalid_argument("nonnegative modular increment");
        int g=std::gcd(k,modulus_);auto it=std::lower_bound(divisors_.begin(),divisors_.end(),g);
        return descents_[it-divisors_.begin()]<modulus_/g;
    }
};

// Original permutation is restored after each independent sortability query.
// A position labeled L/R allows exchanging with its left/right neighbor.
class DynamicDirectionalNeighborSortability {
    std::string direction_;std::vector<unsigned char> required_;int blocked_=0;
    int bad(int i)const{return i>=0&&std::size_t(i)<required_.size()&&required_[i]&&direction_[i]=='L'&&direction_[i+1]=='R';}
public:
    DynamicDirectionalNeighborSortability(const std::vector<int>& p,std::string direction):direction_(std::move(direction)){
        detail::permutation(p);int n=int(p.size());if(int(direction_.size())!=n)throw std::invalid_argument("direction length");
        for(char c:direction_)if(c!='L'&&c!='R')throw std::invalid_argument("direction character");
        required_.resize(std::max(0,n-1));int mx=-1;for(int i=0;i+1<n;++i){mx=std::max(mx,p[i]);required_[i]=mx>i;blocked_+=bad(i);}
    }
    bool sortable()const{return !blocked_;}
    bool flip(int i){
        if(i<0||std::size_t(i)>=direction_.size())throw std::out_of_range("direction position");
        blocked_-=bad(i-1)+bad(i);direction_[i]=direction_[i]=='L'?'R':'L';blocked_+=bad(i-1)+bad(i);return sortable();
    }
};
} // namespace eez::daily::arrangement
