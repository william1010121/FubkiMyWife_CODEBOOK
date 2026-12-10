#!/usr/bin/env bash
set -u
set -o pipefail

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
test_dir="$root/brute_heavy"
bin_dir="$root/brute_heavy/bin"
log_dir="$root/brute_heavy/logs"
mkdir -p "$bin_dir" "$log_dir"

requested=${JOBS:-4}
timeout_seconds=${TIMEOUT_SECONDS:-60}
CXX=${CXX:-g++}

mapfile -d '' tests < <(
  find "$test_dir" -type f \( -name '*.cpp' -o -name '*_brute.py' \) -print0 | sort -z
)

run_one() {
  local src=$1
  local rel=${src#"$test_dir"/}
  local stem=${rel%.cpp}
  local exe="$bin_dir/$stem"
  local log="$log_dir/$stem.log"
  mkdir -p "$(dirname -- "$exe")" "$(dirname -- "$log")"
  case "$src" in
    *.cpp)
      if ! timeout "${timeout_seconds}s" "$CXX" -std=c++20 -O2 -pipe -I"$root" "$src" -o "$exe" >"$log" 2>&1; then
        echo "FAIL compile $rel"; return 1
      fi
      if ! timeout "${timeout_seconds}s" "$exe" >>"$log" 2>&1; then
        echo "FAIL run     $rel"; return 1
      fi
      ;;
    *_brute.py)
      if ! timeout "${timeout_seconds}s" python3 "$src" >"$log" 2>&1; then
        echo "FAIL run     $rel"; return 1
      fi
      ;;
  esac
  echo "PASS        $rel"
}
export -f run_one
export root test_dir bin_dir log_dir timeout_seconds CXX

printf '%s\0' "${tests[@]}" | xargs -0 -r -n1 -P"$requested" bash -c 'run_one "$1"' _
