#!/bin/sh
# Runs each program on its .in files and compares the output with the .out
# files. Cases named invalid_* must fail with exit code 1.
# Set RUNNER to run the programs through another tool, such as valgrind.
cd "$(dirname "$0")/.." || exit 1
failed=0
total=0
for program in "$@"; do
	for input in tests/"$program"/*.in; do
		total=$((total + 1))
		expected=0
		case "$input" in */invalid_*) expected=1 ;; esac
		# shellcheck disable=SC2086
		$RUNNER ./build/"$program" < "$input" > build/actual.out 2> build/errors.out
		code=$?
		if [ "$code" -ne "$expected" ] ||
		   ! diff -u "${input%.in}.out" build/actual.out; then
			echo "FAIL $input (exit code $code)"
			failed=$((failed + 1))
		fi
	done
done
echo "$((total - failed)) of $total cases passed"
[ "$failed" -eq 0 ]
