#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;using W=__uint128_t;using T=SparseNonnegativeTerm;using S=SparseNonnegativeStatus;
namespace d=sparse_nonnegative_detail;
// Force the actual cached product above the single-prime and two-prime bounds.
void check_wide_profiles() {
    constexpr U far = U(1) << 49;
    std::size_t checked = 0;
    for (unsigned fields : {2u, 3u}) {
        for (unsigned case_id = 0; case_id < 24; ++case_id) {
            const U wide = fields == 2 ? 30'000 : 310'000'000;
            const U step = case_id % 2 == 0 ? 1 : 1'000'000'007;
            const auto make = [&](unsigned side) {
                std::vector<T> out;
                for (unsigned k = 0; k < 13; ++k) {
                    const bool large = k < 2 - side;
                    const U origin = k * far + side + (k % 3) * (case_id + 1);
                    const U factor = large ? 1 : k + side + case_id + 1;
                    for (U j = 0; j < 9; ++j) {
                        const U weight = large ? wide + j : 1 + ((j + k % 2) % 5);
                        out.push_back({origin + j * step, factor * weight});
                    }
                }
                return out;
            };
            auto a = make(0), b = make(1);
            SparseNonnegativeOptions options;
            options.max_pair_products = 0;
            const auto plan = d::tiled_plan(a, b, options, options.max_dense_span);
            assert(plan.n && plan.moduli == fields && plan.step == step);
            const auto ap = d::tile_profiles(a, plan.a), bp = d::tile_profiles(b, plan.b);
            assert(ap.id[0] == ap.id[1] && ap.reps.size() == 3 && bp.reps.size() == 3);
            assert(ap.reps.size() * bp.reps.size() <= plan.a.size() * plan.b.size() / 4);
            std::map<U, W> coefficients;
            for (T x : a)
                for (T y : b)
                    coefficients[x.exponent + y.exponent] += W(x.coefficient) * y.coefficient;
            W mass = 0, peak = 0;
            std::vector<T> expected;
            for (auto [exponent, coefficient] : coefficients) {
                mass += coefficient;
                peak = std::max(peak, coefficient);
                assert(coefficient <= ~U(0));
                expected.push_back({exponent, static_cast<U>(coefficient)});
            }
            assert(mass <= ~U(0));
            assert(peak >= (fields == 2 ? W(998'244'353) : W(998'244'353) * 754'974'721));
            const auto answer = sparse_nonnegative_convolution(a, b, options);
            assert(answer.status == S::exact && answer.method == SparseNonnegativeMethod::dense);
            assert(answer.terms == expected);
            std::vector<T> cached;
            assert(d::tiled(a, b, plan, expected.size(), cached) == S::exact && cached == expected);
            cached.clear();
            assert(d::tiled(a, b, plan, expected.size() - 1, cached) == S::output_limit);
            checked += expected.size();
        }
    }
    std::cout << "48 exact multi-prime cached products, " << checked << " coefficients\n";
}
int main(){
 check_wide_profiles();
 std::mt19937_64 g(0x8ead2d20a4824eb2ULL);
 std::size_t outputs=0,normalized_profiles=0;
 for(unsigned c=0;c<50;++c){
   const U step=c&1?1'000'000'007:1;
   std::vector<T>a,b;
   const auto make=[&](std::vector<T>& x,unsigned shift){
     const unsigned blocks=13+c%7;
     for(unsigned h=0;h<blocks;++h){
       const U base=h?U(h)*(1ULL<<48)+(g()%7)*step+(h%3)+shift:0;
       const U factor=c%3==0&&h==1?75'000'001:1+g()%100'001;
       const unsigned kind=h%3;
       for(unsigned j=0;j<12;++j)if(j!=2+kind&&j!=6+kind){
         const U weight=1+(j+kind)%5;
         x.push_back({base+j*step,weight*factor});
       }
     }
   };
   make(a,1);make(b,2);
   const auto sum=[](const std::vector<T>& x){return std::accumulate(x.begin(),x.end(),U(0),[](U s,T t){return s+t.coefficient;});};
   assert(W(sum(a))*sum(b)<=~U(0));
   SparseNonnegativeOptions o;o.max_pair_products=0;o.max_dense_span=2048;
   const auto p=d::tiled_plan(a,b,o,o.max_dense_span);
   assert(p.n&&p.step==step&&p.moduli==1);
   const auto xa=d::tile_profiles(a,p.a),xb=d::tile_profiles(b,p.b);
   assert(xa.reps.size()==3 && xb.reps.size()==3);
   normalized_profiles+=xa.reps.size()+xb.reps.size();
   const auto same=[](const std::vector<T>& x,const d::Tile& s,const d::Tile& t){
       if(s.last-s.first!=t.last-t.first)return false;
       for(std::size_t i=0;i<s.last-s.first;++i)
          if(x[s.first+i].exponent-s.origin!=x[t.first+i].exponent-t.origin||
             x[s.first+i].coefficient/s.factor!=x[t.first+i].coefficient/t.factor)return false;
       return true;
   };
   for(std::size_t i=0;i<p.a.size();++i)assert(same(a,p.a[i],xa.reps[xa.id[i]]));
   for(std::size_t i=0;i<p.b.size();++i)assert(same(b,p.b[i],xb.reps[xb.id[i]]));
   for(std::size_t i=0;i<3;++i)for(std::size_t j=i+1;j<3;++j)
      assert(!same(a,xa.reps[i],xa.reps[j])&&!same(b,xb.reps[i],xb.reps[j]));
   std::map<U,U> map;
   for(const auto x:a)for(const auto y:b)map[x.exponent+y.exponent]+=x.coefficient*y.coefficient;
   std::vector<T> want;
   for(const auto [e,w]:map)want.push_back({e,w});
   std::vector<T> got;
   assert(d::tiled(a,b,p,o.max_output,got)==S::exact&&got==want);
   got.clear();assert(d::tiled(a,b,p,want.size()-1,got)==S::output_limit);
   const U sa=(~U(0)-want.back().exponent)/2,sb=~U(0)-want.back().exponent-sa;
   for(T& t:a)t.exponent+=sa;
   for(T& t:b)t.exponent+=sb;
   for(T& t:want)t.exponent+=sa+sb;
   std::shuffle(a.begin(),a.end(),g);std::shuffle(b.begin(),b.end(),g);
   const auto res=sparse_nonnegative_convolution(a,b,o);
   assert(res.status==S::exact&&res.terms==want);
   outputs+=want.size();
 }
 assert(normalized_profiles==300);
 std::cout<<"50 exact profile gcd/cache cases, "<<outputs<<" coefficients with overlapping offsets/max-u64 restore, 300 distinct profile IDs checked\n";
}
