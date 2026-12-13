#!/usr/bin/env bash
# Feedback only: this is not an exhaustive source-compliance audit.
set -euo pipefail
files=(LinearProbingHashTable.h WeightedGraph.h WeightedGraph.cpp BKMove.h BKMove.cpp)
for file in "${files[@]}"; do
    [[ -f "$file" ]] || { echo "Missing file: $file" >&2; exit 2; }
done
for file in "${files[@]}"; do
    source_without_line_comments=$(sed -E 's,//.*$,,' "$file")
    if printf '%s\n' "$source_without_line_comments" | grep -nE '^[[:space:]]*#[[:space:]]*include[[:space:]]*[<"](unordered_map|unordered_set|ext/pb_ds|boost/)|(^|[^[:alnum:]_])(std[[:space:]]*::[[:space:]]*)?unordered_(multi)?(map|set)[[:space:]]*<' ; then
        echo "[SOURCE RULE] Forbidden replacement hash container in $file" >&2
        exit 1
    fi
done
# In Q1 the built-in ordered map/set containers cannot replace linear probing.
q1_source_without_line_comments=$(sed -E 's,//.*$,,' LinearProbingHashTable.h)
if printf '%s\n' "$q1_source_without_line_comments" | grep -nE '^[[:space:]]*#[[:space:]]*include[[:space:]]*[<"](map|set)[>"]|(^|[^[:alnum:]_])(std[[:space:]]*::[[:space:]]*)?(map|multimap|set|multiset)[[:space:]]*<' ; then
    echo '[SOURCE RULE] Implement hash slots yourself in Q1' >&2
    exit 1
fi
echo 'Basic source-rule checks passed (not a complete compliance audit).'
