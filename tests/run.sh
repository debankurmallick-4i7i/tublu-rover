#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
out="$(mktemp -d)/tublu_test"
python3 tools/build_page.py --check
node tests/test_words.js
for core in 2 3; do
  g++ -std=gnu++17 -Wall -DESP_ARDUINO_VERSION_MAJOR=$core -Itests/stubs -Ifirmware/tublu \
      -Wno-cpp tests/test_safety.cpp firmware/tublu/motors.cpp firmware/tublu/sonar.cpp -o "$out"
  "$out"
done
