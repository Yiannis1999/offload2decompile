tmp="$(mktemp)"

for file in data/train/src/*.c; do
    if ../c-standardization-tools/macro-expand "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "macro-expand failed for $file" >&2
        continue
    fi

    if ../c-standardization-tools/expr-simplify "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "expr-simplify failed for $file" >&2
        continue
    fi

    if ../c-standardization-tools/binop-reorder "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "binop-reorder failed for $file" >&2
        continue
    fi

    if ../c-standardization-tools/unop-simplify "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "unop-simplify failed for $file" >&2
        continue
    fi

    if ../c-standardization-tools/type-simplify "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "type-simplify failed for $file" >&2
        continue
    fi

    if clang-format -style="{BasedOnStyle: LLVM, ColumnLimit: 0, MaxEmptyLinesToKeep: 0}" "$file" > "$tmp"; then
        cp "$tmp" "$file"
    else
        echo "clang-format failed for $file" >&2
        continue
    fi
done

rm -f "$tmp"
