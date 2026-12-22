#include "../daily/algorithm/SubarrayFoldRuns.hpp"
#include "../fast/data-structure/OfflineDistinctSubarrayFolds.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

using namespace eez::fast;

namespace {
using V=std::uint64_t;
struct Stat {
    std::size_t count;
    std::optional<V> kth;
    std::size_t l=0,r=0;
    friend bool operator==(const Stat&,const Stat&)=default;
};
using Clock=std::chrono::steady_clock;

template<class Op>
std::vector<Stat> index_run(const std::vector<V>& a,Op op,
                            const std::vector<DistinctSubarrayFoldRange>& queries,
                            DistinctSubarrayFoldOptions options) {
    const auto answers=offline_distinct_subarray_folds<V>(a,op,queries,options);
    std::vector<Stat> out;
    out.reserve(answers.size());
    for (const auto& ans:answers) {
        if (ans.kth) out.push_back({ans.count,ans.kth->value,ans.kth->l,ans.kth->r});
        else out.push_back({ans.count,std::nullopt});
    }
    return out;
}

template<class Op>
std::vector<Stat> run_scan(const std::vector<V>& a,Op op,
                           const std::vector<DistinctSubarrayFoldRange>& queries,
                           DistinctSubarrayFoldOptions options) {
    // Stronger than enumerating all subarrays: reuse the daily compressed
    // suffix runs, then stamp visited value IDs per query, never recopied.
    struct Candidate { std::size_t start,code; };
    std::vector<Candidate> candidate;
    std::vector<V> raw;
    std::vector<std::size_t> offsets(a.size()+1);
    eez::daily::SubarrayFoldRuns<V,Op> runs(op);
    for (std::size_t i=0;i<a.size();++i) {
        runs.append(a[i]);
        const auto end=i+1;
        if (end>=options.min_length) {
            const auto top=end-options.min_length;
            const auto floor=end>options.max_length?end-options.max_length:0;
            for (const auto& x:runs.runs()) {
                const auto start=std::min(top,x.last-1);
                if (start>=std::max(floor,x.first)) {
                    candidate.push_back({start,0});
                    raw.push_back(x.value);
                }
            }
        }
        offsets[end]=candidate.size();
    }
    auto keys=raw;
    std::sort(keys.begin(),keys.end());
    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    for (std::size_t i=0;i<candidate.size();++i)
        candidate[i].code=static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),raw[i])-keys.begin());
    std::vector<std::size_t> stamps(keys.size()),last(keys.size()),finish(keys.size()),seen;
    std::vector<Stat> out;
    out.reserve(queries.size());
    for (std::size_t i=0;i<queries.size();++i) {
        const auto [l,r,k]=queries[i];
        seen.clear();
        if (r-l>=options.min_length) {
            for (auto end=l+options.min_length;end<=r;++end) {
                for (auto p=offsets[end-1];p<offsets[end];++p) {
                    const auto [start,code]=candidate[p];
                    if (start<l) continue;
                    if (stamps[code]!=i+1) {
                        stamps[code]=i+1;
                        last[code]=start;
                        finish[code]=end;
                        seen.push_back(code);
                    } else if (last[code]<start) {
                        last[code]=start;
                        finish[code]=end;
                    }
                }
            }
        }
        if (!k||*k>=seen.size()) out.push_back({seen.size(),std::nullopt});
        else {
            std::nth_element(seen.begin(),seen.begin()+*k,seen.end());
            const auto code=seen[*k];
            out.push_back({seen.size(),keys[code],last[code],finish[code]});
        }
    }
    return out;
}

template<class Op>
std::vector<Stat> direct(const std::vector<V>& a,Op op,
                         const std::vector<DistinctSubarrayFoldRange>& queries,
                         DistinctSubarrayFoldOptions options) {
    struct Entry { V value; std::size_t l,r; };
    std::vector<Entry> seen;
    std::vector<Stat> out;
    out.reserve(queries.size());
    for (const auto [l,r,k]:queries) {
        seen.clear();
        for (auto x=l;x<r;++x) {
            auto v=a[x];
            for (auto y=x+1;y<=r;++y) {
                if (y-x>=options.min_length) seen.push_back({v,x,y});
                if (y==r||y-x>=options.max_length) break;
                v=op(v,a[y]);
            }
        }
        std::sort(seen.begin(),seen.end(),[](const Entry& x,const Entry& y) {
            if (x.value!=y.value) return x.value<y.value;
            if (x.l!=y.l) return x.l>y.l;
            return x.r<y.r;
        });
        const auto last=std::unique(seen.begin(),seen.end(),[](const Entry& a,const Entry& b){return a.value==b.value;});
        const auto count=static_cast<std::size_t>(last-seen.begin());
        if (!k||*k>=count) out.push_back({count,std::nullopt});
        else {
            const auto hit=seen[*k];
            out.push_back({count,hit.value,hit.l,hit.r});
        }
    }
    return out;
}

template<class F>
auto time_it(F f) {
    const auto start=Clock::now();
    auto result=f();
    return std::pair{std::chrono::duration<double,std::milli>(Clock::now()-start).count(),std::move(result)};
}
double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

template<class Op>
void run(std::string_view name,std::size_t n,std::size_t q,bool ranked,bool narrow,Op op) {
    std::mt19937_64 rng(221833);
    std::vector<V> a(n);
    for (auto& x:a) x=rng()&16383;
    std::vector<DistinctSubarrayFoldRange> queries;
    for (std::size_t i=0;i<q;++i) {
        auto l=rng()%(n+1),r=rng()%(n+1);
        if (narrow) r=std::min(n,l+r%10);
        if (l>r) std::swap(l,r);
        queries.push_back({l,r,ranked?std::optional<std::size_t>(rng()%51):std::nullopt});
    }
    const DistinctSubarrayFoldOptions options{2,31};
    std::vector<double> indexed,run_scanner,direct_scan;
    for (int rep=0;rep<3;++rep) {
        std::pair<double,std::vector<Stat>> x,y;
        if (rep%2) {
            x=time_it([&]{return index_run(a,op,queries,options);});
            y=time_it([&]{return run_scan(a,op,queries,options);});
        } else {
            y=time_it([&]{return run_scan(a,op,queries,options);});
            x=time_it([&]{return index_run(a,op,queries,options);});
        }
        if (x.second!=y.second) throw std::runtime_error("run scanner disagrees");
        indexed.push_back(x.first);
        run_scanner.push_back(y.first);
        if (narrow) {
            const auto z=time_it([&]{return direct(a,op,queries,options);});
            if (z.second!=x.second) throw std::runtime_error("direct enumeration disagrees");
            direct_scan.push_back(z.first);
        }
    }
    std::cout<<name<<" n="<<n<<" q="<<q<<std::fixed<<std::setprecision(2)
             <<" sweep="<<median(indexed)<<"ms run_scan="<<median(run_scanner)<<"ms";
    if (narrow) std::cout<<" direct="<<median(direct_scan)<<"ms";
    std::cout<<std::endl;
}

} // namespace

int main() {
    run("gcd count only",40000,10000,false,false,[](V a,V b){return std::gcd(a,b);});
    run("OR with rank",65000,11000,true,false,std::bit_or<V>{});
    run("OR short",65000,11000,true,true,std::bit_or<V>{});
    run("gcd few broad",65000,8,true,false,[](V a,V b){return std::gcd(a,b);});
}
