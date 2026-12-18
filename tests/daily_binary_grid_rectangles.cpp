#include "../daily/algorithm/BinaryGridRectangles.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <tuple>
#include <vector>

using Grid = eez::daily::BinaryGridRectangles;
using Rows = std::vector<std::vector<bool>>;
static void pick(Grid::Box& best, Grid::Box candidate) {
    const auto key = [](Grid::Box x) {
        return std::tuple(-static_cast<long long>(x.area()),x.top,x.left,x.bottom,x.right);
    };
    if (key(candidate) < key(best)) best = candidate;
}
static Grid::Profile brute(const Rows& a, bool last_only) {
    Grid::Profile ans;
    if (a.empty()) return ans;
    for (std::size_t t = 0; t < a.size(); ++t)
      for (std::size_t b = last_only ? a.size() : t+1; b <= a.size(); ++b)
        for (std::size_t l = 0; l < a[0].size(); ++l)
          for (std::size_t r = l+1; r <= a[0].size(); ++r) {
            bool good = true;
            for (std::size_t y = t; y < b && good; ++y)
                for (std::size_t x = l; x < r; ++x)
                    if (!a[y][x]) { good = false; break; }
            if (!good) continue;
            ++*ans.rectangle_count;
            pick(ans.largest_rectangle,{t,l,b,r});
            if (b-t == r-l) {
                ++*ans.square_count;
                pick(ans.largest_square,{t,l,b,r});
            }
          }
    return ans;
}
static void check(const Rows& full, unsigned width) {
    Grid g(width);
    assert(g.width() == width && g.rows() == 0 && g.total() == Grid::Profile{});
    Rows prefix;
    for (const auto& row : full) {
        const auto res = g.append_row(row);
        prefix.push_back(row);
        assert(res == brute(prefix,true));
        assert(g.total() == brute(prefix,false));
        assert(g.rows() == prefix.size());
    }
}
int main() {
    for (unsigned h = 0; h <= 4; ++h) for (unsigned w = 0; w <= 4; ++w) {
        if (h*w > 12) continue;
        for (unsigned bits = 0; bits < (1U << (h*w)); ++bits) {
            Rows a(h,std::vector<bool>(w));
            for (unsigned i = 0; i < h; ++i)
                for (unsigned j = 0; j < w; ++j) a[i][j] = (bits >> (i*w+j)) & 1U;
            check(a,w);
        }
    }
    check(Rows(0),12);
    std::mt19937 rng(61144);
    for (int trial = 0; trial < 2700; ++trial) {
        const unsigned h = 1 + rng()%12, w = 1 + rng()%12, threshold = rng()%17;
        Rows a(h,std::vector<bool>(w));
        for (auto& row : a)
            for (unsigned j = 0; j < w; ++j) row[j] = rng()%16 < threshold;
        check(a,w);
    }

    // Official AOJ DPL_3_A / DPL_3_B statement sample (usable cells are 0).
    Grid sample(5);
    for (const std::string row : {"00100","10000","00010","00010"})
        sample.append_mask([&](std::size_t c) { return row[c] == '0'; });
    assert(sample.total().largest_square.area() == 4);
    assert(sample.total().largest_rectangle.area() == 6);
    const auto old = sample.total();
    bool rejected = false;
    try { sample.append_row(std::vector<bool>{true}); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected && old == sample.total() && sample.rows() == 4);

    constexpr std::uint64_t h = 1000, w = 1700;
    Grid stress(w);
    for (std::uint64_t b = 1; b <= h; ++b) {
        const auto r = stress.append_mask([](std::size_t) { return true; });
        assert(r.rectangle_count == b*w*(w+1)/2);
        assert(r.square_count == b*(w+1)-b*(b+1)/2);
    }
    const auto x = stress.total();
    assert(x.rectangle_count == h*(h+1)/2*w*(w+1)/2);
    assert(x.square_count == (w+1)*h*(h+1)/2 - h*(h+1)*(h+2)/6);
    assert((x.largest_rectangle == Grid::Box{0,0,h,w}));
    assert((x.largest_square == Grid::Box{0,0,h,h}));
}
