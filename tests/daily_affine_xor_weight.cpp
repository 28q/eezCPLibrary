#include "../daily/linear-algebra/AffineXorWeightDistribution.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <set>

using namespace eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;

static V binom(unsigned n) {
    V b(n+1);b[0]=1;
    for (unsigned i=1;i<=n;++i)
        for (unsigned j=i;j>0;--j) b[j]+=b[j-1];
    return b;
}

int main() {
    std::mt19937_64 rng(75694701);
    for (int z=0;z<2700;++z) {
        const unsigned width=rng()%13;
        const U mask=(U{1}<<width)-1;
        const U offset=rng()&mask;
        V g(rng()%19);
        for (auto& x:g) x=rng()&mask;
        std::set<U> span{offset};
        for (const auto x:g) {
            const V old(span.begin(),span.end());
            for (const auto y:old) span.insert(x^y);
        }
        V brute(width+1);
        for (const auto x:span) ++brute[std::popcount(x)];
        assert(affine_xor_weight_distribution(width,g,offset)==brute);
    }
    V full;
    for (unsigned i=0;i<64;++i) full.push_back(U{1}<<i);
    assert(affine_xor_weight_distribution(64,full,~U{0})==binom(64));
    V even;
    for (unsigned i=1;i<64;++i) even.push_back(U{1}|(U{1}<<i));
    for (U offset:{U{0},U{1},U{1}<<63}) {
        auto brute=binom(64);
        for (unsigned j=0;j<=64;++j) if (j%2!=std::popcount(offset)%2U) brute[j]=0;
        assert(affine_xor_weight_distribution(64,even,offset)==brute);
    }
    // Independent product of local binomial lists for blocks of fixed parity.
    for (int z=0;z<550;++z) {
        std::array<unsigned,64> positions{};
        for (unsigned i=0;i<64;++i) positions[i]=i;
        std::shuffle(positions.begin(),positions.end(),rng);
        const U offset=rng();
        unsigned cursor=0;
        V g,poly{1};
        while (cursor<64) {
            const unsigned len=std::min(3+static_cast<unsigned>(rng()%16),64-cursor);
            const auto first=U{1}<<positions[cursor];
            auto parity=std::popcount(first&offset)%2;
            for (unsigned j=1;j<len;++j) {
                const auto bit=U{1}<<positions[cursor+j];
                parity^=std::popcount(bit&offset)%2;
                g.push_back(first|bit);
            }
            auto b=binom(len);
            for (unsigned j=0;j<=len;++j) if (j%2!=static_cast<unsigned>(parity)) b[j]=0;
            V next(poly.size()+len);
            for (std::size_t i=0;i<poly.size();++i)
                for (unsigned j=0;j<=len;++j) next[i+j]+=poly[i]*b[j];
            poly.swap(next);
            cursor+=len;
        }
        assert(affine_xor_weight_distribution(64,g,offset)==poly);
    }
    // Deficit 21 forces substantial signed intermediate sums without 128-bit compiler extensions.
    V fixed;
    for (unsigned i=21;i<64;++i) fixed.push_back(U{1}<<i);
    for (U offset:{U{0},U{1},(U{1}<<21)-1}) {
        V expected(65);
        const auto b=binom(43);
        std::copy(b.begin(),b.end(),expected.begin()+std::popcount(offset));
        assert(affine_xor_weight_distribution(64,fixed,offset)==expected);
    }
    assert(affine_xor_weight_distribution(0,{})==V{1});
    try { (void)affine_xor_weight_distribution(16,std::span<const U>(full.data(),8),0,7);assert(false); }
    catch (const std::length_error&) {}
    try { (void)affine_xor_weight_distribution(8,V{256});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)affine_xor_weight_distribution(65,{});assert(false); }
    catch (const std::invalid_argument&) {}
}
