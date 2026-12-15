#include "../fast/optimization/AssignmentSensitivity.hpp"
#include <cassert>
#include <numeric>
#include <random>

using AS = eez::fast::AssignmentSensitivity;
using Cost = AS::Cost;
using Matrix = AS::Matrix;
using Entry = AS::Entry;

std::optional<Cost> brute(const Matrix& a, int force_row = -1, int force_col = -1) {
    const int rows = a.size(), columns = rows ? a.front().size() : 0;
    std::vector<int> perm(columns);
    std::iota(perm.begin(),perm.end(),0);
    std::optional<Cost> optimum;
    do {
        if (force_row >= 0 && perm[force_row] != force_col) continue;
        bool valid = true;
        Cost sum = 0;
        for (int i=0;i<rows;++i) {
            auto w=a[i][perm[i]];
            if (!w) { valid = false; break; }
            sum += *w;
        }
        if (valid && (!optimum || sum < *optimum)) optimum = sum;
    } while (std::next_permutation(perm.begin(),perm.end()));
    return optimum;
}

void validate(const Matrix& a, std::optional<Cost> w, const std::optional<AS::Matching>& match,
              int force_row = -1, int force_column = -1) {
    assert(w.has_value() == match.has_value());
    if (!match) return;
    assert(match->size() == a.size());
    if (force_row >= 0) assert((*match)[force_row] == force_column);
    std::vector<bool> taken(a.empty()?0:a.front().size());
    Cost sum = 0;
    for (std::size_t i=0;i<a.size();++i) {
        const int j = (*match)[i];
        assert(j >= 0 && std::size_t(j)<taken.size() && !taken[j] && a[i][j]);
        taken[j] = true;
        sum += *a[i][j];
    }
    assert(sum == *w);
}

void compare(const Matrix& a, long long new_cost) {
    const AS s(a);
    const auto base = brute(a);
    assert(s.optimum() == base);
    validate(a,base,s.assignment());
    for (int i=0;i<static_cast<int>(a.size());++i) for (int j=0;j<static_cast<int>(a[i].size());++j) {
        const auto forced = base ? brute(a,i,j) : std::nullopt;
        assert(s.force(i,j)==forced);
        validate(a,forced,s.force_assignment(i,j),i,j);

        Matrix altered=a;
        altered[i][j]=std::nullopt;
        const auto forbidden = base ? brute(altered) : std::nullopt;
        assert(s.forbid(i,j)==forbidden);
        validate(altered,forbidden,s.forbid_assignment(i,j));

        altered[i][j]=new_cost;
        const auto replacement = base ? brute(altered) : std::nullopt;
        assert(s.replace(i,j,new_cost)==replacement);
        validate(altered,replacement,s.replace_assignment(i,j,new_cost));
    }
    assert(s.optimum() == base);
}

int main() {
    constexpr auto low = std::numeric_limits<long long>::min();
    constexpr auto high = std::numeric_limits<long long>::max();
    compare({},0);
    compare({{std::nullopt}},0); // Adding this edge could repair the graph, but the API rejects all perturbations of infeasible input.
    compare({{0}},low);
    compare({{low,high},{high,low}},high);
    compare({{high,high},{high,high}},low);
    compare({{4,1,std::nullopt},{2,4,3}},-5);
    compare(Matrix(3,std::vector<Entry>(6,0)),0);
    compare({{0,0,std::nullopt},{0,0,0},{0,std::nullopt,0}},0);
    compare({{low,high,0},{high,low,0},{0,high,low}},low);

    std::mt19937 rng(24709);
    for (int trial=0;trial<620;++trial) {
        const int n=1+rng()%6, r=1+rng()%n;
        Matrix a(r,std::vector<Entry>(n));
        for (auto& row:a) for (auto& w:row) if (rng()%4) {
            if (trial%11==0) w=rng()%2?low:high;
            else if (trial%3==0) w=0;
            else w=int(rng()%43)-21;
        }
        if (trial%5==0) for (int i=0;i<r;++i) if (!a[i][i]) a[i][i]=0;
        const long long w=trial%7==0 ? low : trial%11==0 ? high : int(rng()%63)-31;
        compare(a,w);
    }

    const AS impossible(Matrix(2,std::vector<Entry>(3)));
    auto bad_index=[](auto fn) {
        try { fn(); } catch(const std::out_of_range&) {return;}
        assert(false);
    };
    bad_index([&]{impossible.force(-1,0);});
    bad_index([&]{impossible.forbid(2,0);});
    bad_index([&]{impossible.replace(0,3,0);});
    bad_index([&]{impossible.replace_assignment(0,-1,0);});
    try { AS more_rows({{2},{1}}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { AS ragged({{0,1},{2}}); assert(false); }
    catch(const std::invalid_argument&) {}
}
