#include "../daily/string/CommonSubsequenceEmbeddings.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
using U = std::uint64_t;
using Word = std::vector<int>;

static auto all_indices(std::size_t n) {
    std::vector<std::vector<std::size_t>> sets(1U << n);
    for (std::size_t mask = 0; mask < sets.size(); ++mask)
        for (std::size_t i = 0; i < n; ++i)
            if ((mask >> i) & 1) sets[mask].push_back(i);
    return sets;
}

template<class Equal>
static void verify(const Word& a, const Word& b, U mod, Equal eq) {
    const auto got = common_subsequence_embedding_counts(a,b,mod,eq);
    std::vector<U> endings(b.size());
    U total = 1;
    const auto right = all_indices(b.size());
    for (const auto& i : all_indices(a.size())) {
        if (i.empty()) continue;
        for (const auto& j : right) {
            if (i.size() != j.size()) continue;
            bool match = true;
            for (std::size_t k = 0; k < i.size(); ++k)
                match &= eq(a[i[k]], b[j[k]]);
            if (match) { ++endings[j.back()]; ++total; }
        }
    }
    for (auto& c : endings) c %= mod;
    assert(got.total == total % mod && got.ending_at == endings);
}

using Mat = std::array<int,4>;

static Mat add(Mat a, Mat b) {
    for (int i = 0; i < 4; ++i) a[i] = (a[i]+b[i]) % 97;
    return a;
}
static Mat mul(Mat a, Mat b) {
    return { (a[0]*b[0]+a[1]*b[2])%97, (a[0]*b[1]+a[1]*b[3])%97,
             (a[2]*b[0]+a[3]*b[2])%97, (a[2]*b[1]+a[3]*b[3])%97 };
}

int main() {
    constexpr U mod = 1000000007, max = ~U(0);
    const auto count = [&](Word a, Word b) { return common_subsequence_embedding_counts(a,b,mod).total; };
    assert(count({1,3},{3,1}) == 3);
    assert(count({1,1},{1,1}) == 6);
    assert(count({3,4,5,6},{3,4,5,6}) == 16);
    assert(count({9,6,5,7,5,9,8,5,6,7}, {8,6,8,5,5,7,9,9,7}) == 191);
    assert(count(Word(20,1), Word(20,1)) == 846527861);
    constexpr auto expected = 5771031160256665240ULL;
    const auto large = common_subsequence_embedding_counts(Word(90), Word(90), max);
    assert(large.total == expected);
    assert(large.ending_at[89] == 2885515580128332620ULL);
    assert(large.ending_at[74] == 17356393677524622300ULL);
    assert(count(Word(2100,1), Word(1900,2)) == 1);

    bool caught = false;
    try { (void) common_subsequence_embedding_counts(Word{}, Word{}, 0); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
    const auto structural = fold_common_subsequence_embeddings(3,3,false,true,
        [](bool x,bool y){return x || y;}, [](bool x,std::size_t i,std::size_t j){return x && i == j;});
    assert(structural.total && structural.ending_at[0] && structural.ending_at[1]);

    std::mt19937 rng(49130);
    for (int t = 0; t < 3900; ++t) {
        Word a(rng()%8), b(rng()%8);
        for (auto& x : a) x = rng()%5;
        for (auto& x : b) x = rng()%5;
        verify(a,b,t%3==0 ? max : U(1+rng()%37), std::equal_to<>{});
        verify(a,b,t%2==0 ? max : U(1+rng()%79), [](int x,int y){return x%2 == y%2;});
    }
    const Mat zero{}, one{1,0,0,1};
    for (int t = 0; t < 1050; ++t) {
        const unsigned n = rng()%7, m = rng()%7;
        std::vector<Mat> w(n*m);
        for (auto& a : w) {
            if (rng()%4 == 0) continue;
            for (auto& x : a) x = rng()%97;
        }
        const auto got = fold_common_subsequence_embeddings(n,m,zero,one,add,
            [&](Mat prefix,std::size_t i,std::size_t j){return mul(prefix,w[i*m+j]);});
        std::vector<Mat> endings(m);
        Mat total = one;
        const auto right = all_indices(m);
        for (const auto& a : all_indices(n)) {
            if (a.empty()) continue;
            for (const auto& b : right) {
                if (a.size() != b.size()) continue;
                Mat product = one;
                for (std::size_t k = 0; k < a.size(); ++k)
                    product = mul(product,w[a[k]*m+b[k]]);
                endings[b.back()] = add(endings[b.back()],product);
                total = add(total,product);
            }
        }
        assert(got.ending_at == endings && got.total == total);
    }
}
