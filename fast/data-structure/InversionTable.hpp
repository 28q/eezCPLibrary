#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/InversionTable.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <functional>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::fast {
// Static, arbitrary query order. For i<j with key[j]<key[i], add
// left[i]*right[j] in this order. Multiplication need not commute.
template<class F>
class InversionTable {
    int n_, width_;
    std::vector<int> rank_, ordered_;
    std::vector<F> left_, right_;
    std::vector<std::vector<F>> table_;

    int end(int base) const { return base+std::min(width_,n_-base); }
    // Each interval lies within one sorted block.
    F fringe(int l, int r, int a, int b) const {
        F sum(0), result(0);
        if (l==r || a==b) return result;
        int first=l/width_*width_, last=end(first);
        int p=a/width_*width_, stop=end(p);
        for (int i=first;i<last;++i) {
            int x=ordered_[i];
            if (x<l || x>=r) continue;
            while (p<stop && rank_[ordered_[p]]<rank_[x]) {
                int y=ordered_[p++];
                if (a<=y && y<b) sum=sum+right_[y];
            }
            result=result+left_[x]*sum;
        }
        return result;
    }

public:
    template<class Key, class Compare = std::less<>>
    InversionTable(const std::vector<Key>& key,const std::vector<F>& left,
                   const std::vector<F>& right,int block=512,
                   std::size_t cell_budget=32'000'000,Compare less={}) {
        if (block<=0 || left.size()!=key.size() || right.size()!=key.size())
            throw std::invalid_argument("inversion dimensions");
        if (key.size()>INT_MAX/2) throw std::length_error("inversion size");
        n_=int(key.size());
        width_=block;
        int m=n_ ? (n_-1)/width_+1 : 0;
        if (std::size_t(m+1)>cell_budget/std::size_t(n_+1))
            throw std::length_error("inversion table budget");
        left_=left;
        right_=right;
        rank_.resize(n_);
        ordered_.resize(n_);
        table_.resize(m+1);
        for (auto& row:table_) row.assign(n_+1,F(0));
        std::vector<int> order(n_), cursor(m);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int i,int j){return less(key[i],key[j]);});
        for (int t=0;t<m;++t) cursor[t]=t*width_;
        int classes=0, prev=-1;
        for (int i:order) {
            if (prev<0 || less(key[prev],key[i])) ++classes;
            rank_[i]=classes;
            ordered_[cursor[i/width_]++]=i;
            prev=i;
        }

        // table_[t][i] is the inversion sum between boundary t and i,
        // always taken in increasing index order. Initialize within blocks.
        std::vector<F> bit(classes+1,F(0));
        auto prefix=[&](int p){
            F x(0);
            for (;p;p-=p&-p) x=x+bit[p];
            return x;
        };
        auto insert=[&](int p,const F& x){
            for (;p<=classes;p+=p&-p) bit[p]=bit[p]+x;
        };
        auto clear=[&](int a,int b) {
            for (int i=a;i<b;++i)
                for (int p=rank_[i];p<=classes;p+=p&-p) bit[p]=F(0);
        };
        for (int t=0;t<m;++t) {
            int a=t*width_, b=end(a);
            F sum(0);
            for (int i=a;i<b;++i) {
                table_[t][i+1]=table_[t][i]+(sum-prefix(rank_[i]))*right_[i];
                insert(rank_[i],left_[i]);
                sum=sum+left_[i];
            }
            clear(a,b);
            for (int i=b-1;i>=a;--i) {
                table_[t+1][i]=table_[t+1][i+1]+left_[i]*prefix(rank_[i]-1);
                insert(rank_[i],right_[i]);
            }
            clear(a,b);
        }

        // Extend every interval by one whole block. A sweep through all
        // keys gives its cross contributions with no search per element.
        std::vector<F> delta(n_,F(0));
        for (int t=1;t<m;++t) {
            int a=t*width_, b=end(a), j=a;
            F sum(0), total=table_[t][b];
            for (int i:order) if (i<a) {
                while (j<b && rank_[ordered_[j]]<rank_[i]) sum=sum+right_[ordered_[j++]];
                delta[i]=left_[i]*sum;
            }
            for (int i=a-1;i>=0;--i) {
                total=total+delta[i];
                table_[t+1][i]=table_[t][i]+total;
            }
        }
        for (int t=m-2;t>=0;--t) {
            int a=t*width_, b=end(a), j=b;
            F sum(0), total=table_[t][b];
            for (int q=n_-1;q>=0;--q) {
                int i=order[q];
                if (i<b) continue;
                while (j>a && rank_[ordered_[j-1]]>rank_[i]) sum=sum+left_[ordered_[--j]];
                delta[i]=sum*right_[i];
            }
            for (int i=b;i<n_;++i) {
                total=total+delta[i];
                table_[t][i+1]=table_[t+1][i+1]+total;
            }
        }
    }

    F query(int l,int r) const {
        if (l<0 || l>r || r>n_) throw std::out_of_range("inversion interval");
        if (r-l<2) return F(0);
        int a=l/width_, b=(r-1)/width_;
        if (a==b) {
            int low=a*width_, high=end(low);
            return table_[a+1][l]+table_[a][r]-table_[a][high]+fringe(low,l,r,high);
        }
        int p=(a+1)*width_, q=b*width_;
        return table_[b][l]+table_[a+1][r]-table_[b][p]+fringe(l,p,q,r);
    }
    F cross(int a,int b,int c,int d) const {
        if (a<0 || a>b || b>c || c>d || d>n_)
            throw std::out_of_range("ordered disjoint inversion intervals");
        return query(a,d)-query(a,c)-query(b,d)+query(b,c);
    }
};
} // namespace eez::fast
