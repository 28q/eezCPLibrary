#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html
#include "../convolution/ntt998.hpp"
#include "../convolution/RelaxedConvolution.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// Return [x^t] A(x)K(x) on receipt of a_t. K is known in advance.
class SemiRelaxedConvolution {
    std::vector<mint> k,a,c;
public:
    explicit SemiRelaxedConvolution(std::vector<mint> kernel) : k(std::move(kernel)) {
        while (!k.empty() && k.back()==0) k.pop_back();
    }
    usize size() const { return a.size(); }
    mint push(mint x) {
        a.push_back(x);
        const usize p=a.size();
        if (k.empty()) return 0;
        if (c.size()<p) c.resize(p);
        c[p-1]+=k[0]*x;
        // Lag [w,2w) only needs to be scheduled after each full w-block.
        for (usize w=1; w<k.size() && p%w==0; w*=2) {
            const usize len=std::min(w,k.size()-w);
            if (c.size()<p+w+len-1) c.resize(p+w+len-1);
            if (len<=16) {
                for (usize i=0; i<w; ++i)
                    for (usize j=0; j<len; ++j) c[p+i+j]+=a[p-w+i]*k[w+j];
            } else {
                auto r=ntt998::convolution(std::span(a).last(w),std::span(k).subspan(w,len));
                for (usize i=0; i<r.size(); ++i) c[p+i]+=r[i];
            }
        }
        return c[p-1];
    }
};

using OnlineProduct=RelaxedConvolution<mint,decltype(&ntt998::convolution)>;
// Symmetric off-diagonal blocks contribute twice. Diagonal blocks are squared.
class OnlineSquare {
    std::vector<mint> a,c;
public:
    mint push(mint x) {
        a.push_back(x);
        const usize p=a.size();
        if (c.size()<p) c.resize(p);
        c[p-1]+=a[0]*x*(p==1 ? 1 : 2);
        for (usize w=1; w<=p/2 && p%w==0; w*=2) {
            if (c.size()<p+2*w-1) c.resize(p+2*w-1);
            const auto left=std::span(a).subspan(w,w),right=std::span(a).last(w);
            const mint factor=(p==2*w ? 1 : 2);
            if (w<=16) {
                for (usize i=0; i<w; ++i)
                    for (usize j=0; j<w; ++j) c[p+i+j]+=left[i]*right[j]*factor;
            } else {
                auto prod=ntt998::convolution(left,right);
                for (usize j=0; j<prod.size(); ++j) c[p+j]+=prod[j]*factor;
            }
        }
        return c[p-1];
    }
};

class OnlineInverse {
    OnlineProduct product{0,ntt998::convolution};
    mint constant,prev;
    bool init=false;
public:
    mint push(mint x) {
        if (!init) {
            constant=x.inv();
            init=true;
            return prev=constant;
        }
        return prev=-constant*product.push(x,prev);
    }
};
class OnlineExp {
    OnlineProduct product{0,ntt998::convolution};
    mint prev=1;
    std::vector<mint> inv;
public:
    mint push(mint x) {
        usize t=inv.size();
        if (!t) {
            if (x!=0) throw std::invalid_argument("online exp needs zero constant");
            inv.push_back(0);
            return 1;
        }
        if (t>=ntt998::mod) throw std::length_error("online exp precision");
        inv.push_back(t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t]);
        return prev=product.push(x*t,prev)*inv[t];
    }
};

// dp[v][t] = base[v][t] + sum_{u->v} sum_{d=1..t} k[d]*dp[u][t-d].
class ConvolutionDP {
    using Row=std::vector<mint>;
    using Table=std::vector<Row>;
    struct Edge { usize u,v; Row k; };
    usize len;
    Table base;
    std::vector<Edge> edges;

    void solve_range(Table& a,usize l,usize r) const {
        if (r-l<=1) return;
        const usize m=l+(r-l)/2;
        solve_range(a,l,m);
        // Each pair (source time, destination time) crosses exactly one split.
        for (const auto& [u,v,k]:edges) {
            const usize h=std::min(r-l,k.size());
            if (h<=1) continue;
            const usize start=std::max(l,m-std::min(m,h-1));
            if (std::min(m-start,h)<=24) {
                for (usize i=start; i<m; ++i)
                    for (usize j=m; j<std::min(r,i+h); ++j) a[v][j]+=a[u][i]*k[j-i];
            } else {
                auto c=ntt998::convolution(std::span(a[u]).subspan(start,m-start),
                                           std::span(k).first(h));
                for (usize j=m; j<r && j-start<c.size(); ++j) a[v][j]+=c[j-start];
            }
        }
        solve_range(a,m,r);
    }
public:
    ConvolutionDP(usize vertices,usize last_time) : len(last_time+1) {
        if (!len || len>ntt998::max_size/2) throw std::length_error("DP horizon");
        base.assign(vertices,Row(len));
    }
    void set(usize u,usize t,mint value) { base.at(u).at(t)=value; }
    void add_edge(usize u,usize v,Row k) {
        if (u>=base.size() || v>=base.size()) throw std::out_of_range("DP vertex");
        if (!k.empty() && k[0]!=0) throw std::invalid_argument("zero-time transition");
        if (k.size()>len) k.resize(len);
        while (!k.empty() && k.back()==0) k.pop_back();
        if (!k.empty()) edges.push_back({u,v,std::move(k)});
    }
    Table solve() const {
        Table a=base;
        solve_range(a,0,len);
        return a;
    }
};
} // namespace eez::daily::fps998
