#include "../daily/algorithm/BorderRayReversi.hpp"
#include "../daily/algorithm/ThreeRayQueenPathCount.hpp"
#include "../daily/algorithm/NestedRectangleStampDuel.hpp"
#include "../daily/algorithm/SeparatedColorRookCounts.hpp"
#include "../daily/algorithm/SignedRowColumnCollection.hpp"
#include "../daily/algorithm/RowMajorWildcardSort.hpp"
#include "../daily/algorithm/MandatoryDominoWitness.hpp"
#include "../daily/algorithm/DownDiagonalInkClosures.hpp"
#include "../daily/algorithm/SingleToggleComponentProfile.hpp"
#include "../daily/algorithm/UncoveredDominoObjectives.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &x : a) {
    std::cin >> x;
  }
  return a;
}
template <class T = int> auto mat(int h, int w) {
  std::vector<std::vector<T>> a(h, std::vector<T>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      std::cin >> x;
    }
  }
  return a;
}
Bits bin(Bits a) {
  for (auto &row : a) {
    for (auto &x : row) {
      x = x == '#' ? '1' : '0';
    }
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc179_f") {
    int n = get(), q = get();
    BorderRayReversi r(n);
    while (q--) {
      int type = get(), k = get() - 1;
      if (type == 1) {
        r.down(k);
      } else {
        r.right(k);
      }
    }
    std::cout << r.remaining();
  } else if (s == "abc183_e") {
    int h = get();
    get();
    std::cout << three_ray_queen_path_count(bin(rows(h)), 1000000007);
  } else if (s == "abc228_f") {
    int h = get(), w = get(), a = get(), b = get(), c = get(), d = get();
    std::cout << nested_rectangle_stamp_duel(mat(h, w), a, b, c, d);
  } else if (s == "abc242_f") {
    int h = get(), w = get(), b = get(), k = get();
    std::cout << separated_color_rook_counts(h, w, b, k);
  } else if (s == "abc259_g") {
    int h = get(), w = get();
    std::cout << signed_row_column_collection(mat(h, w)).score;
  } else if (s == "abc277_f") {
    int h = get(), w = get();
    std::cout << (row_major_wildcard_sort(mat(h, w)) ? "Yes" : "No");
  } else if (s == "abc285_g") {
    int h = get();
    get();
    std::cout << (mandatory_domino_witness(rows(h)) ? "Yes" : "No");
  } else if (s == "abc311_f") {
    int h = get();
    get();
    std::cout << down_diagonal_ink_closures(bin(rows(h)), 998244353);
  } else if (s == "abc334_e" || s == "abc334_g") {
    int h = get(), w = get();
    auto a = bin(rows(h));
    auto [base, m] = single_toggle_component_profile(a);
    (void)base;
    std::int64_t z = 0, n = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (a[i][j] == (s == "abc334_e" ? '0' : '1')) {
          z += m[i][j];
          ++n;
        }
      }
    }
    constexpr int p = 998244353;
    z %= p;
    for (int e = p - 2; e; e /= 2) {
      if (e & 1) {
        z = z * n % p;
      }
      n = n * n % p;
    }
    std::cout << z;
  } else if (s == "abc407_g") {
    int h = get(), w = get();
    std::cout << uncovered_domino_sum(mat<std::int64_t>(h, w));
  } else if (s == "abc407_d") {
    int h = get(), w = get();
    std::cout << uncovered_domino_xor(mat<std::uint64_t>(h, w));
  } else {
    return 1;
  }
}
