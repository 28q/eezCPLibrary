#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowBand.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail {

template<class T>
struct TiledBand {
    static constexpr int log_width = 11;
    static constexpr int width = 1 << log_width;
    std::vector<T> best;
    std::vector<int> cap;

    bool has(int k) const {
        const int threshold = cap[k >> log_width];
        return threshold >= 0 && best[k] <= T(threshold);
    }
};

// The score cutoff is chosen separately for each output tile. A candidate
// belonging to a tile arrives from one of two adjacent input-block sums.
// Counting the full block rectangle for both possible tiles deliberately
// overestimates work. Enumerating every pair below its actual tile's cutoff
// makes each returned finite score exact. Other rows need a separate solve.
template<class T>
TiledBand<T> tiled_band(const std::vector<T>& a, const std::vector<T>& rb, bool zeros) {
    using R=TiledBand<T>;
    if (zeros || std::min(a.size(),rb.size())<64 || a.size()+rb.size()<16384)
        return {};
    const T ma=*std::max_element(a.begin(),a.end()), mb=*std::max_element(rb.begin(),rb.end());
    if (ma>384 || mb>384 || ma+mb>512) return {};
    // Flat noise is already wide in a short window. A wandering trend
    // usually has a much smaller short-window span: let the old tree handle it.
    const auto flat = [](const std::vector<T>& x, T range) {
        constexpr int samples = 16;
        const std::size_t width = std::min<std::size_t>(512, x.size());
        std::array<T, samples> spans{};
        for (int i = 0; i < samples; ++i) {
            const auto l = std::size_t(std::uint64_t(i) * (x.size()-width) / (samples-1));
            const auto [lo, hi] = std::minmax_element(x.begin()+l, x.begin()+l+width);
            spans[i] = *hi - *lo;
        }
        auto mid = spans.begin() + samples/2;
        std::nth_element(spans.begin(), mid, spans.end());
        return 4 * (*mid) >= range;
    };
    if (!flat(a, ma) || !flat(rb, mb)) return {};
    const int width=R::width, lev=int(ma+mb)+1;
    const int n=int(a.size()),m=int(rb.size()),len=n+(m-1);
    using Entry=std::pair<unsigned,std::vector<int>>;
    using Block=std::vector<Entry>;
    const auto partition=[&](const std::vector<T>& x,int xmax,bool rev){
        std::vector<Block> blocks((x.size()+width-1)>>R::log_width);
        std::vector<std::vector<int>> vals(xmax+1);
        for(int l=0;l<int(x.size());) {
            const int r=l+std::min(width,int(x.size())-l);
            for(int i=l;i<r;++i) {
                const auto v=x[rev?int(x.size())-1-i:i];
                vals[std::size_t(v)].push_back(i);
            }
            auto& b=blocks[l>>R::log_width];
            for(unsigned v=0;v<vals.size();++v) if(!vals[v].empty()) {
                b.emplace_back(v,std::move(vals[v]));
                vals[v].clear();
            }
            l=r;
        }
        return blocks;
    };
    const auto x=partition(a,int(ma),false), y=partition(rb,int(mb),true);
    std::uint64_t X=0,Y=0;
    for(const auto& b:x)X+=b.size();
    for(const auto& b:y)Y+=b.size();
    if(X*Y>std::min<std::uint64_t>(18'000'000,48*std::uint64_t(len))) return {};
    const int out_tiles=((len-1)>>R::log_width)+1;
    std::vector<std::uint64_t> counts(std::size_t(out_tiles+1)*lev);
    for(int i=0;i<int(x.size());++i)for(int j=0;j<int(y.size());++j){
        auto* c=counts.data()+std::size_t(i+j)*lev;
        for(const auto& [u,xs]:x[i])for(const auto& [v,ys]:y[j]){
            const auto w=std::uint64_t(xs.size())*ys.size();
            c[u+v]+=w;c[lev+u+v]+=w;
        }
    }
    std::vector<int> cap(out_tiles+1,-1);
    constexpr unsigned pairs_per_output=56;
    std::uint64_t work=0;
    for(int i=0;i<out_tiles;++i){
        std::uint64_t sofar=0;
        const auto* c=counts.data()+std::size_t(i)*lev;
        const auto budget=unsigned(std::min(width,len-i*width))*pairs_per_output;
        for(int v=0;v<lev && sofar+c[v]<=budget;++v){
            sofar+=c[v];
            cap[i]=v;
        }
        work+=sofar;
    }
    if(work<std::uint64_t(len)/4)return {};
    std::vector<T> best(len,~T(0));
    for(int i=0;i<int(x.size());++i)for(int j=0;j<int(y.size());++j){
        const int ca=cap[i+j],cb=cap[i+j+1],c=std::max(ca,cb);
        if(c<0)continue;
        for(const auto& [u,xs]:x[i]) {
            if(int(u)>c)break;
            for(const auto& [v,ys]:y[j]){
                const int score=int(u+v);
                if(score>c)break;
                if(score<=ca && score<=cb) {
                    for(const int xi:xs)for(const int yi:ys) {
                        const int k=xi+yi;best[k]=std::min(best[k],T(score));
                    }
                } else {
                    for(const int xi:xs)for(const int yi:ys) {
                        const int k=xi+yi;if(score<=cap[k>>R::log_width])best[k]=std::min(best[k],T(score));
                    }
                }
            }
        }
    }
    return {std::move(best), std::move(cap)};
}

} // namespace eez::fast::bounded_monotone_min_plus_detail
