#!/usr/bin/env bash
# Run the native tests that can execute on lavapipe.
# RX 9070 XT tests and the one-hour soak require that GPU and are covered by
# the local Gate 3-9 runners. A SKIP is never a pass, so those tests are left
# unselected here instead of being skipped.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$(command -v blood 2>/dev/null || echo "$HOME/.blood/toolchains/v0.0.26/blood")}"

mapfile -t listed < <("$BLOOD" test --list | sed -n 's/^blood_vk_compute\.\(.*\) (depth .*/\1/p')
if [ "${#listed[@]}" -eq 0 ]; then
  echo "no native tests listed" >&2
  exit 1
fi

names=()
excluded=0
for name in "${listed[@]}"; do
  case "$name" in
    *rx9070xt*) excluded=$((excluded + 1)) ;;
    *) names+=("$name") ;;
  esac
done

if [ "${#names[@]}" -eq 0 ] || [ "$excluded" -eq 0 ]; then
  echo "lavapipe native selection failed: selected=${#names[@]} excluded=$excluded" >&2
  exit 1
fi
if [ $(( ${#names[@]} + excluded )) -ne "${#listed[@]}" ]; then
  echo "lavapipe native selection does not cover the listed tests" >&2
  exit 1
fi

echo "lavapipe native tests: selected=${#names[@]} excluded_rx9070xt=$excluded"
exec "$BLOOD" test --engine native --timeout 300 "${names[@]}"
