#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaper.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaper.hpp.html
#include "BoundedMonotoneModulusScore.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <span>
#include <vector>
#include <limits>
#include <stdexcept>
#include <utility>

namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus {
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using u128 = __uint128_t;
using i128 = __int128_t;
using IntSpan = std::span<const std::int64_t>;
using Vec = std::vector<u64>;

inline u64 root_scale(u64 value) {
    return u64(1) << ((std::bit_width(value) + 1) / 2);
}
inline std::vector<i128> direct_signed(IntSpan a,IntSpan b) {
    std::vector<i128> z(a.size()+b.size()-1,i128(1)<<100);
    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)
        z[i+j]=std::min(z[i+j],i128(a[i])+b[j]);
    return z;
}
inline Vec direct_unsigned(const Vec& a,const Vec& b) {
    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());
    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)
        z[i+j]=std::min(z[i+j],a[i]+b[j]);
    return z;
}

struct Statistics {
    u64 run_levels=0, fixed_levels=0, selected_levels=0, direct_levels=0;
    u64 candidates_scored=0, nodes=0, fixed_aborts=0;
};

// Internal test seam. The public functions always use adaptive, which retains
// the worst-case bound. Tests can also force the composite construction.
enum class Plan {adaptive, force_selected};

inline Vec run_product(const Vec& a,const Vec& b,u64 work) {
    using Last=std::pair<std::size_t,u64>;
    const auto pack=[](const Vec& v) {
        std::vector<Last> z;
        for (std::size_t i=0;i<v.size();++i)
            if(i+1==v.size()||v[i+1]!=v[i]) z.emplace_back(i,v[i]);
        return z;
    };
    auto x=pack(a),y=pack(b);
    if(u128(x.size())*y.size()>work) return {};
    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());
    for(auto [i,u]:x) for(auto [j,v]:y) z[i+j]=std::min(z[i+j],u+v);
    for(std::size_t k=z.size()-1;k>0;--k) z[k-1]=std::min(z[k-1],z[k]);
    return z;
}

inline unsigned prime_scale(u64 v) {
    unsigned s=2, bits=std::bit_width(v);
    while(s*s<bits) ++s;
    return 1U<<s;
}
inline std::vector<unsigned> small_primes(unsigned r) {
    std::vector<unsigned> result;
    for(unsigned p=r;p<=2*r;++p) {
        bool ok=p>=2;
        for(unsigned d=2;d*d<=p;++d) if(p%d==0) {ok=false;break;}
        if(ok) result.push_back(p);
    }
    return result;
}

// S(Q) counts (segment start, output target, error r) for which Q divides
// delta-r. The unknown delta=r contributes the SAME constant at every Q.
// Therefore minimizing this computable score also minimizes its false part.
inline u64 good_modulus(const Vec& a,const Vec& b,const Vec& prev,
                        u64 d,u64 v,Statistics& stats) {
    const unsigned r=prime_scale(v);
    auto primes=small_primes(r);
    u64 q=1;
    while(q <= d/(2*r)) {
        u128 best=~u128(0);
        u64 next=q;
        for(unsigned p:primes) {
            const u64 mod=q*p;
            u128 score=0;
            for(u64 width=1;width<=d;width*=2)
                score+=modulus_score(a,b,prev,mod,width);
            if(score<best) {best=score;next=mod;}
            ++stats.candidates_scored;
        }
        q=next;
    }
    return q; // d/(2r) < q <= d (including d < 2r).
}

// For every bit width, jump to the end of the constant dyadic cell of
// floor(A[i]/2^s) going right, or its start going left for B. No scanning
// through all indices in a long constant cell.
struct Partitions {
    std::vector<std::vector<int>> right,left;
    Partitions(const Vec& a,const Vec& b,int top) : right(top+1),left(top+1) {
        for(int s=0;s<=top;++s) {
            auto& x=right[s]; x.resize(a.size());
            auto& y=left[s]; y.resize(b.size());
            for(int i=int(a.size())-1;i>=0;--i)
                x[i]=i+1==int(a.size())||(a[i]>>s)!=(a[i+1]>>s)?i+1:x[i+1];
            for(int j=0;j<int(b.size());++j)
                y[j]=j==0||(b[j]>>s)!=(b[j-1]>>s)?j:y[j-1];
        }
    }
    int end(int s,int k,int i,int hi)const {
        // Use 64-bit for k-left+1 at the public output length limit.
        return int(std::min<std::int64_t>(std::min(hi,right[s][i]),
                    std::int64_t(k)-left[s][k-i]+1));
    }
};

inline bool near_nonzero_multiple(u64 magnitude,u64 q,u64 radius) {
    if(magnitude < q) return q-magnitude <= radius;
    const u64 residue=magnitude%q;
    return std::min(residue,q-residue)<=radius;
}

// For each k, the exact value is 2*prev[k], +1 or +2. Count witnesses
// modulo q, then remove whole constant intervals whose sum is a false alias.
// Traversal with a small speculative budget may abort; no partial result is
// returned. With the chosen composite modulus the audited traversal finishes.
inline Vec refine(const Vec& a,const Vec& b,const Vec& prev,
                  const Partitions& parts,int top,u64 q,u64 limit,Statistics& st) {
    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());
    std::vector<u32> x(n),y(m);
    for(int i=0;i<n;++i) x[i]=u32(a[i]%q);
    for(int j=0;j<m;++j) y[j]=u32(b[j]%q);
    std::vector<std::array<std::int64_t,6>> target(L);
    for(int k=0;k<L;++k) for(int s=0;s<3;++s) {
        const auto r=(2*prev[k]+s)%q;
        target[k][s]=std::int64_t(r); target[k][s+3]=std::int64_t(r+q);
    }
    const auto all=count_exact(x,y,target);
    u64 seen=0;
    Vec out(L);
    for(int k=0;k<L;++k) {
        const u64 base=2*prev[k];
        std::array<u64,3> c{};
        for(int t=0;t<3;++t) c[t]=u64(all[k][t])+all[k][t+3];
        const int lo=std::max(0,k-(m-1)),hi=std::min(n-1,k)+1;
        // The endpoint is a genuine witness and supplies a free upper bound.
        const u64 upper=std::min(a[lo]+b[k-lo],a[hi-1]+b[k-hi+1]);
        int active=0;
        for(int t=0;t<2;++t) if(c[t]&&base+t<upper) active|=1<<t;
        const auto walk=[&](auto&& self,int s,int l,int h,int mask)->bool {
            if(++seen>limit)return false;
            const u64 sum=a[l]+b[k-l],radius=u64(4)<<s;
            int next=0;
            for(int t=0;t<2;++t) if(mask>>t&1) {
                const u64 T=base+t;
                const u64 gap=sum>=T?sum-T:T-sum;
                if(!s) {
                    if(gap&&gap%q==0) c[t]-=u64(h-l);
                } else if(near_nonzero_multiple(gap,q,radius)) next|=1<<t;
            }
            if(next) for(int i=l;i<h;) {
                const int j=parts.end(s-1,k,i,h);
                if(!self(self,s-1,i,j,next)) return false;
                i=j;
            }
            return true;
        };
        if(active) for(int i=lo;i<hi;) {
            const int j=parts.end(top,k,i,hi);
            if(!walk(walk,top,i,j,active)) {st.nodes+=seen;return {};}
            i=j;
        }
        int t=0;
        while(t<2&&base+t<upper&&!c[t]) ++t;
        out[k]=base+t;
    }
    st.nodes+=seen;
    return out;
}

// Preconditions: nonempty, sorted; the public signed wrapper checks sizes,
// input monotonicity and the safe normalized range first.
inline Vec solve_normalized(const Vec& original_a,const Vec& original_b,
                            Plan plan,Statistics& st) {
    const u64 v=std::max(original_a.back(),original_b.back());
    const u64 L=original_a.size()+original_b.size()-1;
    Vec prev(L,0),a(original_a.size()),b(original_b.size());
    const u64 pairs=u64(a.size())*b.size();
    for(int bit=int(std::bit_width(v))-1;bit>=0;--bit) {
        for(std::size_t i=0;i<a.size();++i)a[i]=original_a[i]>>bit;
        for(std::size_t j=0;j<b.size();++j)b[j]=original_b[j]>>bit;
        const u64 level_v=v>>bit,d=root_scale(level_v);
        if(plan==Plan::adaptive) {
            // At the high bits the number of distinct levels is often tiny.
            if(auto res=run_product(a,b,2*L*d);!res.empty()) {
                ++st.run_levels;prev=std::move(res);continue;
            }
        }
        const int top=std::countr_zero(d);
        const Partitions parts(a,b,top);
        if(plan==Plan::adaptive) {
            auto z=refine(a,b,prev,parts,top,d,4*L*d,st);
            if(!z.empty()) {++st.fixed_levels;prev=std::move(z);continue;}
            ++st.fixed_aborts;
            // For this finite size direct computation can beat enumerating
            // even the small-prime candidates. The inequality itself keeps
            // direct work within L*sqrt(V)*V^o(1), not an unbounded fallback.
            if(u128(pairs)<=u128(L)*d*prime_scale(level_v)*std::bit_width(L)) {
                ++st.direct_levels;prev=direct_unsigned(a,b);continue;
            }
        }
        const u64 q=good_modulus(a,b,prev,d,level_v,st);
        prev=refine(a,b,prev,parts,top,q,std::numeric_limits<u64>::max(),st);
        ++st.selected_levels;
    }
    return prev;
}

inline std::vector<i128> solve(IntSpan a,IntSpan b,Plan plan=Plan::adaptive,
                               Statistics* counters=nullptr) {
    if(a.empty()||b.empty()) return {};
    const std::size_t cap=std::size_t(std::numeric_limits<int>::max());
    if(a.size()>cap||b.size()>cap-a.size()+1) throw std::length_error("min-plus result too long");
    if(!std::is_sorted(a.begin(),a.end())||!std::is_sorted(b.begin(),b.end()))
        throw std::invalid_argument("min-plus operands must be nondecreasing");
    const u64 v=std::max(u64(a.back())-u64(a.front()),u64(b.back())-u64(b.front()));
    // This test also bounds all normalized intermediate sums by 2^62.
    if(std::min(a.size(),b.size())<=root_scale(v)) return direct_signed(a,b);
    Vec x(a.size()),y(b.size());
    for(std::size_t i=0;i<a.size();++i)x[i]=u64(a[i])-u64(a.front());
    for(std::size_t j=0;j<b.size();++j)y[j]=u64(b[j])-u64(b.front());
    Statistics local;
    const auto z=solve_normalized(x,y,plan,counters?*counters:local);
    std::vector<i128> result(z.size());
    const i128 offset=i128(a.front())+b.front();
    for(std::size_t i=0;i<z.size();++i) result[i]=offset+z[i];
    return result;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus
