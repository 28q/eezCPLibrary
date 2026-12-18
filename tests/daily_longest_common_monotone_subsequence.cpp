#include "../daily/algorithm/LongestCommonMonotoneSubsequence.hpp"

#include <cassert>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <utility>
#include <vector>

using namespace eez::daily;
using V = long long;

template<class Less>
static std::map<std::vector<V>,std::uint64_t> enumerate(const std::vector<V>& a,
                                                        CommonMonotoneOrder order,Less less) {
    std::map<std::vector<V>,std::uint64_t> ans;
    for (unsigned mask = 0; mask < (1U<<a.size()); ++mask) {
        std::vector<V> out;
        bool ok = true;
        for (unsigned i = 0; i < a.size(); ++i) if ((mask>>i)&1) {
            if (!out.empty()) {
                ok &= order == CommonMonotoneOrder::strict
                    ? less(out.back(),a[i]) : !less(a[i],out.back());
            }

            out.push_back(a[i]);
        }
        if (ok) ++ans[std::move(out)];
    }
    return ans;
}
template<class Less>
static void check(const std::vector<V>& a,const std::vector<V>& b,CommonMonotoneOrder order,Less less) {
    const auto ax = enumerate(a,order,less), bx = enumerate(b,order,less);
    std::size_t len = 0;
    std::uint64_t count = 0;
    for (const auto& [values,n] : ax) {
        const auto it = bx.find(values);
        if (it == bx.end()) continue;
        if (values.size() > len) { len = values.size(); count = 0; }
        if (values.size() == len) count += n*it->second;
    }
    assert(lcms_length(a,b,order,less) == len);
    assert(lcms_count(a,b,order,less).first == len &&
           lcms_count(a,b,order,less).second == count);
    const auto mod = lcms_count_with(a,b,1,[](int x,int y){return (x+y)%17;},order,less);
    assert(mod.first == len && mod.second == int(count%17));
    const auto w = lcms_witness(a,b,order,less);
    assert(w.size() == len);
    for (std::size_t k = 0; k < w.size(); ++k) {
        const auto [i,j] = w[k];
        assert(i < a.size() && j < b.size() && a[i] == b[j]);
        if (k) {
            const auto [p,q] = w[k-1];
            assert(p < i && q < j);
            if (order == CommonMonotoneOrder::strict) assert(less(a[p],a[i]));
            else assert(!less(a[i],a[p]));
        }
    }
}
int main() {
    std::vector<std::vector<V>> arrays;
    for (int n = 0,cases = 1; n <= 4; ++n,cases *= 3) for (int code = 0; code < cases; ++code) {
        auto x = code;
        std::vector<V> a(n);
        for (auto& v : a) { v = x%3-1; x /= 3; }
        arrays.push_back(std::move(a));
    }
    for (const auto& a : arrays) for (const auto& b : arrays) {
        check(a,b,CommonMonotoneOrder::strict,std::less<>{});
        check(a,b,CommonMonotoneOrder::weak,std::less<>{});
    }

    std::mt19937 rng(120767);
    const V extremes[] = {std::numeric_limits<V>::min(),-1,0,0,1,std::numeric_limits<V>::max()};
    for (int t = 0; t < 4400; ++t) {
        std::vector<V> a(rng()%11),b(rng()%11);
        for (auto& v : a) v = extremes[rng()%6];
        for (auto& v : b) v = extremes[rng()%6];
        if (t%4 == 0) check(a,b,CommonMonotoneOrder::strict,std::less<>{});
        if (t%4 == 1) check(a,b,CommonMonotoneOrder::weak,std::less<>{});
        if (t%4 == 2) check(a,b,CommonMonotoneOrder::strict,std::greater<>{});
        if (t%4 == 3) check(a,b,CommonMonotoneOrder::weak,std::greater<>{});
    }
    const auto sample = [](const std::vector<int>& a,const std::vector<long long>& b,
                           std::size_t expected) {
        std::vector<int> out;
        std::size_t next_i = 0,next_j = 0;
        for (auto [i,j] : lcms_witness(a,b)) {
            assert(i >= next_i && j >= next_j);
            next_i = i+1; next_j = j+1;
            assert(a[i] == b[j]);
            assert(out.empty() || out.back() < a[i]);
            out.push_back(a[i]);
        }
        assert(out.size() == expected);
    };
    sample({2,3,1,6,5,4,6},{1,3,5,6},3);
    sample({1,2,0,2,1},{1,0,1},2);

    const std::vector<V> a(100,5),b(50,5);
    const auto [len,over] = lcms_count(a,b,CommonMonotoneOrder::weak);
    assert(len == 50 && !over);
    assert(lcms_count(a,b).second == 5000);
    const auto [len2,ways] = lcms_count_with(a,b,1,
        [](int x,int y){return (x+y)%97;},CommonMonotoneOrder::weak);
    std::vector<int> choose(51);
    choose[0] = 1;
    for (int i = 0; i < 100; ++i)
        for (int j = 50; j; --j) choose[j] = (choose[j]+choose[j-1])%97;
    assert(len2 == 50 && ways == choose[50]);
    assert(lcms_witness(a,b,CommonMonotoneOrder::weak).size() == 50);
    const std::vector<int> far(3000,0),other(4000,1);
    assert(lcms_length(far,other) == 0 && lcms_witness(far,other).empty());
    const auto equiv = [](int x,int y){return (x>0)<(y>0);};
    assert(lcms_length(std::vector<int>{-1,1},std::vector<int>{-2,3},
                       CommonMonotoneOrder::strict,equiv) == 2);
}
