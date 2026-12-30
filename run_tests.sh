#!/bin/bash
# Runs each tests/*.txt program and compares its output with the .out file
pass=0; fail=0
for program in tests/*.txt; do
    expected="${program%.txt}.out"
    if diff --strip-trailing-cr <(./interpreter "$program" 2>&1 </dev/null) "$expected" >/dev/null; then
        pass=$((pass+1))
    else
        echo "FAIL: $program"; fail=$((fail+1))
    fi
done
echo "$pass passed, $fail failed"
