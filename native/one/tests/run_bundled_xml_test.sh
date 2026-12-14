#!/usr/bin/env bash
# Host test of the built-in patch pack (native/one/bundled_xml.h). Needs gcc or clang.
#   bash native/one/tests/run_bundled_xml_test.sh
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-$(command -v gcc || command -v clang)}"
B="$(mktemp -d)"
"$CC" -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -o "$B/bundled_xml_test" "$HERE/bundled_xml_test.c"
"$B/bundled_xml_test"
