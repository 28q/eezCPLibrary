#include "../daily/algorithm/CuboidFaceContacts.hpp"
#include "../daily/algorithm/ThreeCubeOverlapVolumes.hpp"
#include "../daily/algorithm/CuboidMultiplicityVolumeProfile.hpp"
#include "../daily/algorithm/ExteriorHexFacade.hpp"
#include "../daily/algorithm/OrderedMazeCheckpoints.hpp"
#include "../daily/algorithm/SpacedTurnPathCount.hpp"
#include "../daily/algorithm/SandcastleWaveTimes.hpp"
#include "../daily/algorithm/LongestThinIceTrail.hpp"
#include "../daily/algorithm/ExactPatchClassGrid.hpp"
#include "../daily/algorithm/CornerMotifFlagCompletions.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 gen(202623);
int rnd(int n) { return gen() % n; }
using Box = eez::daily::AxisAlignedBox3;
using A = std::array<int, 3>;
void boxes() {
  for (int it = 0; it < 500; ++it) {
    std::vector<Box> a, b;
    int n = rnd(10);
    for (int i = 0; i < n; ++i) {
      Box p{rnd(5) - 2, rnd(5) - 2, rnd(5) - 2, rnd(5) - 2, rnd(5) - 2, rnd(5) - 2};
      if (p.xl > p.xr) {
        std::swap(p.xl, p.xr);
      }
      if (p.yl > p.yr) {
        std::swap(p.yl, p.yr);
      }
      if (p.zl > p.zr) {
        std::swap(p.zl, p.zr);
      }
      a.push_back(p);
      if (p.xl == p.xr || p.yl == p.yr || p.zl == p.zr) {
        continue;
      }
      bool ok = true;
      for (auto q : b) {
        if (p.xl < q.xr && q.xl < p.xr && p.yl < q.yr && q.yl < p.yr && p.zl < q.zr &&
            q.zl < p.zr) {
          ok = false;
        }
      }
      if (ok) {
        b.push_back(p);
      }
    }
    std::vector<std::uint64_t> histogram(n + 1);
    for (int x = -2; x < 2; ++x) {
      for (int y = -2; y < 2; ++y) {
        for (int z = -2; z < 2; ++z) {
          int k = 0;
          for (auto p : a) {
            k += p.xl <= x && x < p.xr && p.yl <= y && y < p.yr && p.zl <= z && z < p.zr;
          }
          for (int j = 1; j <= k; ++j) {
            ++histogram[j];
          }
        }
      }
    }
    ck(cuboid_multiplicity_volume_profile(a) == histogram);
    std::map<std::pair<int, int>, int> want, got;
    for (int i = 0; i < int(b.size()); ++i) {
      for (int j = 0; j < i; ++j) {
        auto p = b[i], q = b[j];
        A over{int(std::min(p.xr, q.xr) - std::max(p.xl, q.xl)),
               int(std::min(p.yr, q.yr) - std::max(p.yl, q.yl)),
               int(std::min(p.zr, q.zr) - std::max(p.zl, q.zl))};
        std::sort(over.begin(), over.end());
        if (over[0] == 0 && over[1] > 0) {
          want[{j, i}] = over[1] * over[2];
        }
      }
    }
    for (auto c : cuboid_face_contacts(b)) {
      ck(got.emplace(std::pair{c.a, c.b}, c.area).second);
    }
    ck(got == want);
  }
  bool threw = false;
  try {
    (void)cuboid_multiplicity_volume_profile({{INT64_MIN, INT64_MAX, 0, 2, 0, 1}});
  } catch (std::overflow_error const &) {
    threw = true;
  }
  ck(threw);
}
A volumes(int l, const std::array<A, 3> &p) {
  std::map<A, int> vox;
  for (auto [x, y, z] : p) {
    for (int i = x; i < x + l; ++i) {
      for (int j = y; j < y + l; ++j) {
        for (int k = z; k < z + l; ++k) {
          ++vox[{i, j, k}];
        }
      }
    }
  }
  A f{};
  for (auto [v, t] : vox) {
    (void)v;
    ++f[t - 1];
  }
  return f;
}
void cubes() {
  for (int l : {1, 2}) {
    std::set<A> feas;
    std::vector<A> starts;
    for (int x = -l; x <= l; ++x) {
      for (int y = -l; y <= l; ++y) {
        for (int z = -l; z <= l; ++z) {
          starts.push_back({x, y, z});
        }
      }
    }
    for (auto b : starts) {
      for (auto c : starts) {
        feas.insert(volumes(l, {{{0, 0, 0}, b, c}}));
      }
    }
    int V = l * l * l;
    for (int b = 0; b <= 3 * V / 2; ++b) {
      for (int c = 0; c <= V; ++c) {
        int a = 3 * V - 2 * b - 3 * c;
        auto p = three_cube_overlap_volumes(l, a, b, c);
        ck(bool(p) == feas.contains({a, b, c}));
        if (p) {
          ck(volumes(l, *p) == A{a, b, c});
        }
      }
    }
  }
}
int hex_oracle(Bits a) {
  using P = std::pair<int, int>;
  std::set<P> stones, air;
  int h = a.size(), w = a.front().size();
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        stones.emplace(r, 2 * c + (r % 2 == 0));
      }
    }
  }
  const std::array<P, 6> ds{{{0, 2}, {0, -2}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}}};
  std::vector<P> q{{-2, -3}};
  air.insert(q[0]);
  for (std::size_t i = 0; i < q.size(); ++i) {
    for (auto [dr, dc] : ds) {
      auto [r, x] = q[i];
      P v{r + dr, x + dc};
      if (v.first >= -2 && v.first <= h + 1 && v.second >= -3 && v.second <= 2 * w + 3 &&
          !stones.contains(v) && air.insert(v).second) {
        q.push_back(v);
      }
    }
  }
  int ret = 0;
  for (auto [r, x] : stones) {
    for (auto [dr, dx] : ds) {
      ret += air.contains({r + dr, x + dx});
    }
  }
  return ret;
}
int checkpoint_oracle(const Bits &b, const std::vector<Cell> &p) {
  int h = b.size(), w = b[0].size();
  auto consume = [&](int s, int i) {
    while (s < int(p.size()) && p[s] == Cell{i / w, i % w}) {
      ++s;
    }
    return s;
  };
  int i = p[0].r * w + p[0].c;
  std::vector<std::pair<int, int>> q{{consume(0, i), i}};
  std::map<std::pair<int, int>, int> dist{{q[0], 0}};
  for (std::size_t z = 0; z < q.size(); ++z) {
    auto [k, j] = q[z];
    if (k == int(p.size())) {
      return dist[q[z]];
    }
    for (int x = 0; x < h * w; ++x) {
      if (std::abs(x / w - j / w) + std::abs(x % w - j % w) == 1 && b[x / w][x % w] == '0') {
        std::pair s{consume(k, x), x};
        if (!dist.contains(s)) {
          dist[s] = dist[q[z]] + 1;
          q.push_back(s);
        }
      }
    }
  }
  return -1;
}
int spaced(const Bits &b) {
  int h = b.size(), w = b[0].size(), n = h + w - 2, count = 0;
  for (int mask = 0; mask < 1 << n; ++mask) {
    int r = 0, c = 0, last = -1, change = -2;
    bool ok = b[0][0] == '0';
    for (int i = 0; i < n && ok; ++i) {
      int d = mask >> i & 1;
      r += d;
      c += 1 - d;
      if (i && d != last) {
        if (change == i - 1) {
          ok = false;
        }
        change = i;
      }
      last = d;
      ok = ok && r < h && c < w && b[r][c] == '0';
    }
    count += ok && r == h - 1 && c == w - 1;
  }
  return count;
}
int thin(const Bits &b) {
  int h = b.size(), w = b[0].size(), n = h * w;
  std::vector<int> end(1 << n);
  int res = 0;
  for (int i = 0; i < n; ++i) {
    if (b[i / w][i % w] == '1') {
      end[1 << i] = 1 << i;
    }
  }
  for (int m = 1; m < 1 << n; ++m) {
    if (end[m]) {
      res = std::max(res, std::popcount(unsigned(m)));
      for (int i = 0; i < n; ++i) {
        if (end[m] >> i & 1) {
          for (int j = 0; j < n; ++j) {
            if (!(m >> j & 1) && b[j / w][j % w] == '1' &&
                std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
              end[m | 1 << j] |= 1 << j;
            }
          }
        }
      }
    }
  }
  return res;
}
void binary() {
  for (int it = 0; it < 800; ++it) {
    int h = rnd(3) + 1, w = rnd(4) + 1;
    Bits b(h, std::string(w, '0'));
    for (auto &row : b) {
      for (auto &x : row) {
        x = '0' + rnd(2);
      }
    }
    ck(exterior_hex_facade(b) == hex_oracle(b));
    ck(int(spaced_turn_path_count(b, 60)) == spaced(b) % 60);
    ck(longest_thin_ice_trail(b) == thin(b));
    std::vector<Cell> open;
    for (int i = 0; i < h * w; ++i) {
      if (b[i / w][i % w] == '0') {
        open.push_back({i / w, i % w});
      }
    }
    if (open.empty()) {
      continue;
    }
    std::vector<Cell> p;
    for (int i = 0, n = rnd(5) + 1; i < n; ++i) {
      p.push_back(open[rnd(open.size())]);
    }
    auto v = ordered_maze_checkpoints(b, p);
    ck((v ? v->steps : -1) == checkpoint_oracle(b, p));
    if (v) {
      ck(int(v->path.size()) == v->steps + 1);
      int k = 0;
      for (int i = 0; i < int(v->path.size()); ++i) {
        auto t = v->path[i];
        ck(t.r >= 0 && t.r < h && t.c >= 0 && t.c < w && b[t.r][t.c] == '0');
        if (i) {
          ck(std::abs(t.r - v->path[i - 1].r) + std::abs(t.c - v->path[i - 1].c) == 1);
        }
        while (k < int(p.size()) && t == p[k]) {
          ++k;
        }
      }
      ck(k == int(p.size()));
    }
  }
  bool threw = false;
  try {
    (void)longest_thin_ice_trail({"11"}, 1);
  } catch (std::length_error const &) {
    threw = true;
  }
  ck(threw);
}
void sand() {
  for (int it = 0; it < 1000; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Bits b(h, std::string(w, '.'));
    Matrix t(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < h * w; ++i) {
      if (rnd(3)) {
        b[i / w][i % w] = '1' + rnd(9);
        t[i / w][i % w] = -1;
      }
    }
    auto a = b;
    int wave = 0;
    while (true) {
      auto next = a;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (a[r][c] != '.') {
            int k = 0;
            for (int y = 0; y < h; ++y) {
              for (int x = 0; x < w; ++x) {
                k += std::max(std::abs(r - y), std::abs(c - x)) == 1 && a[y][x] == '.';
              }
            }
            if (k >= a[r][c] - '0') {
              next[r][c] = '.';
              t[r][c] = wave + 1;
            }
          }
        }
      }
      if (next == a) {
        break;
      }
      a = next;
      ++wave;
    }
    ck(sandcastle_wave_times(b) == std::pair{wave, t});
  }
}
void patches() {
  for (int it = 0; it < 750; ++it) {
    int h = 1 + rnd(7), w = 1 + rnd(7);
    Bits b(h, std::string(w, 0));
    for (auto &row : b) {
      for (char &x : row) {
        x = char(rnd(3) * 110);
      }
    }
    int ph = rnd(h) + 1, pw = rnd(w) + 1;
    std::map<Bits, int> ids;
    Matrix want(h - ph + 1, std::vector<std::int32_t>(w - pw + 1));
    for (int r = 0; r + ph <= h; ++r) {
      for (int c = 0; c + pw <= w; ++c) {
        Bits patch;
        for (int i = 0; i < ph; ++i) {
          patch.push_back(b[r + i].substr(c, pw));
        }
        want[r][c] = ids.try_emplace(patch, int(ids.size())).first->second;
      }
    }
    ck(exact_patch_class_grid(b, ph, pw) == std::pair{int(ids.size()), want});
  }
}
int color(Bits &a, int i) {
  int h = a.size(), w = a[0].size();
  if (i == h * w) {
    for (int y = 0; y + 1 < h; ++y) {
      for (int x = 0; x + 1 < w; ++x) {
        if (a[y][x] == 'J' && a[y][x + 1] == 'O' && a[y + 1][x] == 'I') {
          return 1;
        }
      }
    }
    return 0;
  }
  if (a[i / w][i % w] != '?') {
    return color(a, i + 1);
  }
  int s = 0;
  for (char c : std::string("JOI")) {
    a[i / w][i % w] = c;
    s += color(a, i + 1);
  }
  a[i / w][i % w] = '?';
  return s;
}
void flags() {
  for (int it = 0; it < 900; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(3);
    Bits a(h, std::string(w, '?'));
    for (auto &row : a) {
      for (char &c : row) {
        c = std::string("JOI??")[rnd(5)];
      }
    }
    std::uint32_t m = it % 9 == 0 ? UINT32_MAX : 1 + rnd(100);
    ck(corner_motif_flag_completions(a, m) == color(a, 0) % m);
  }
}
} // namespace
int main() {
  boxes();
  cubes();
  binary();
  sand();
  patches();
  flags();
  std::cout << checks << " independent checks\n";
}
