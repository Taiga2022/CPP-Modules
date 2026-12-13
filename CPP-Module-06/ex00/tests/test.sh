#!/bin/sh

set -eu

program=${1:-./convert}
failed=0

check() {
    name=$1
    input=$2
    expected=$3
    actual=$("$program" "$input")
    if [ "$actual" = "$expected" ]; then
        printf 'ok - %s\n' "$name"
    else
        printf 'not ok - %s\nexpected:\n%s\nactual:\n%s\n' "$name" "$expected" "$actual"
        failed=$((failed + 1))
    fi
}

check 'zero' '0' 'char: Non displayable
int: 0
float: 0.0f
double: 0.0'
check 'float literal' '42.0f' "char: '*'
int: 42
float: 42.0f
double: 42.0"
check 'character literal' "'a'" "char: 'a'
int: 97
float: 97.0f
double: 97.0"
check 'not a number' 'nan' 'char: impossible
int: impossible
float: nanf
double: nan'
check 'fraction truncates toward zero' '-42.9' 'char: Non displayable
int: -42
float: -42.9f
double: -42.9'
check 'integer upper boundary' '2147483647' 'char: impossible
int: 2147483647
float: 2.1474836e+09f
double: 2147483647.0'
check 'integer overflow' '2147483648' 'char: impossible
int: impossible
float: impossible
double: impossible'
check 'float overflow from double' '3.5e38' 'char: impossible
int: impossible
float: impossible
double: 3.5e+38'
check 'invalid literal' '42xyz' 'char: impossible
int: impossible
float: impossible
double: impossible'

exit "$failed"
