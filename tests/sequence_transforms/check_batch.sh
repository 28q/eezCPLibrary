#!/usr/bin/env bash
# Run from the repository root. All test executables and examples are temporary.
set -euo pipefail
CXX=${CXX:-g++}
out=$(mktemp -d); trap 'rm -rf -- "$out"' EXIT
flags=(-std=c++20 -O2 -Wall -Wextra -Werror -pedantic-errors -mno-avx -mno-avx2 -I.)
headers=(algorithm/StarSwapPlan algorithm/NeighborUnitTransfer algorithm/SingleElementRelocation algorithm/SingleStableSortIntervals string/GlobalSymbolReplacementPlan)
tests=(daily_star_swap_plan daily_neighbor_unit_transfer single_element_relocation daily_single_stable_sort_intervals daily_global_symbol_replacement)
for i in "${!tests[@]}"; do
  h=${headers[i]}; test=${tests[i]}
  "$CXX" "${flags[@]}" "tests/$test.cpp" -o "$out/check"; "$out/check"
  python3 - "docs/$h.md" "$out/example.cpp" <<'PY'
import pathlib,re,sys
doc=pathlib.Path(sys.argv[1]).read_text()
examples=re.findall(r"^(~~~|`{3})cpp\s*?\n(.*?)^\1\s*$",doc,re.M|re.S)
assert all("{{" not in block and "{%" not in block for _,block in examples), "Liquid syntax in C++ example"
assert len(examples)==1, (sys.argv[1],len(examples))
pathlib.Path(sys.argv[2]).write_text(examples[0][1])
PY
  "$CXX" "${flags[@]}" "$out/example.cpp" -o "$out/guide"; "$out/guide"
  printf '#include "daily/%s.hpp"\n' "$h" >> "$out/combined.cpp"
done
printf 'int main(){}\n' >> "$out/combined.cpp"
"$CXX" "${flags[@]}" "$out/combined.cpp" -o "$out/combined"; "$out/combined"
"$CXX" "${flags[@]}" tests/daily_global_symbol_replacement_usaco.cpp -o "$out/usaco"
printf '3\nab ba\naaa aba\nabc baa\n' | "$out/usaco" > "$out/result"
printf '3\n-1\n3\n' > "$out/expected"; diff -u "$out/expected" "$out/result"
