#!/usr/bin/env bash
# Scaffold one LeetCode problem in C and Rust.
# Usage: pixi run new <id> <slug>
# Example: pixi run new 2 add-two-numbers

set -euo pipefail

if [[ $# -lt 2 ]]; then
    echo "usage: pixi run new <id> <slug>" >&2
    echo "example: pixi run new 2 add-two-numbers" >&2
    exit 1
fi

id_raw=$1
shift
slug_raw="$*"

if ! [[ "$id_raw" =~ ^[0-9]+$ ]]; then
    echo "problem id must be a positive integer, got: $id_raw" >&2
    exit 1
fi

id_num=$((10#$id_raw))
if ((id_num < 1)); then
    echo "problem id must be at least 1" >&2
    exit 1
fi
printf -v id '%05d' "$id_num"

slug=$(printf '%s' "$slug_raw" | tr '[:upper:]' '[:lower:]' | tr -c 'a-z0-9' '_')
while [[ "$slug" == _* ]]; do slug="${slug#_}"; done
while [[ "$slug" == *_ ]]; do slug="${slug%_}"; done
while [[ "$slug" == *"__"* ]]; do slug="${slug//__/_}"; done

if ! [[ "$slug" =~ ^[a-z][a-z0-9_]*$ ]]; then
    echo "slug must start with a letter, got: $slug_raw" >&2
    exit 1
fi

source_dir=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$source_dir/.." && pwd)
name="${id}_${slug}"
rust_mod="p${name}"
c_dir="$root/c/$name"
rust_file="$root/rust/src/${rust_mod}.rs"
lib_rs="$root/rust/src/lib.rs"
url_slug=${slug//_/-}

if [[ -e "$c_dir" || -e "$rust_file" ]]; then
    echo "$name already exists" >&2
    exit 1
fi
if grep -qx "pub mod ${rust_mod};" "$lib_rs"; then
    echo "rust module ${rust_mod} is already declared" >&2
    exit 1
fi

mkdir -p "$c_dir"

guard=$(printf 'SOLUTION_%s_%s_H' "$id" "$slug" | tr '[:lower:]' '[:upper:]')
cat >"$c_dir/solution.h" <<EOF
#ifndef ${guard}
#define ${guard}

/*
 * https://leetcode.com/problems/${url_slug}/
 *
 * Declare the LeetCode function here and implement it in solution.c.
 */

#endif
EOF

cat >"$c_dir/solution.c" <<EOF
/* https://leetcode.com/problems/${url_slug}/ */

#include "solution.h"
EOF

cat >"$c_dir/main.c" <<EOF
#include <stdio.h>

int main(void) {
    fprintf(stderr, "${name}: implement solution.c and check it from main.c\\n");
    return 1;
}
EOF

cat >"$rust_file" <<EOF
//! <https://leetcode.com/problems/${url_slug}/>

#[cfg(test)]
mod tests {
    #[test]
    fn examples() {
        panic!("implement the solution and check the examples from the problem statement");
    }
}
EOF

if [[ -n "$(tail -c 1 "$lib_rs")" ]]; then
    echo >>"$lib_rs"
fi
printf 'pub mod %s;\n' "$rust_mod" >>"$lib_rs"

echo "created c/${name} and rust/src/${rust_mod}.rs"