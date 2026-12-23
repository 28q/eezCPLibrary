// Compare the bounded dispatcher / deterministic path on the same exact product.
// g++ -O3 -std=c++20 -I. benchmarks/sparse_nonnegative_guaranteed.cpp && ./a.out [block_length]
#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string_view>

int main(int argc,char** argv) {
    using namespace eez::fast;
    using T=SparseNonnegativeTerm;
    using U=std::uint64_t;
    const int n=argc==1?256:std::atoi(argv[1]);
    if(n<2||n>30000) throw std::invalid_argument("choose 2..30000");
    const U d=1000000007;
    std::vector<T> a,b;
    for(int i=0;i<n;++i) { a.push_back({d*i,1}); a.push_back({d*i+5,2});
                           b.push_back({d*i,3}); b.push_back({d*i+7,4}); }
    const auto run=[&](std::string_view name,auto solve) {
        const auto start=std::chrono::steady_clock::now();
        const auto r=solve();
        const auto end=std::chrono::steady_clock::now();
        if(r.status!=SparseNonnegativeStatus::exact || r.terms.size()!=static_cast<std::size_t>(4*(2*n-1)))
            throw std::runtime_error("incorrect result size");
        for(int i=0;i<2*n-1;++i) {
            const U m=std::min(i+1,2*n-1-i), j=4*U(i), k=U(i)*d;
            if(r.terms[j]!=T{k,3*m} || r.terms[j+1]!=T{k+5,6*m} ||
               r.terms[j+2]!=T{k+7,4*m} || r.terms[j+3]!=T{k+12,8*m})
                throw std::runtime_error("incorrect coefficient");
        }
        std::cout<<name<<" n="<<n<<" T="<<r.terms.size()<<" supportInterpolations="
                 <<r.support_interpolations<<" bucketLevels="<<r.support_bucket_levels<<" seconds="<<std::fixed<<std::setprecision(5)
                 <<std::chrono::duration<double>(end-start).count()<<'\n';
    };
    run("default",[&] { return sparse_nonnegative_convolution(a,b); });
    run("deterministic",[&] { SparseNonnegativeOptions cfg; cfg.method=SparseNonnegativeMethod::deterministic;
                             return sparse_nonnegative_convolution(a,b,cfg); });
}
