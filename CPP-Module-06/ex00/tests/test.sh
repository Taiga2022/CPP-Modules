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
check 'float maximum rounding' '3.4028235e38f' 'char: impossible
int: impossible
float: 3.4028235e+38f
double: 3.4028234663852886e+38'
check 'float double rounding boundary' '1.0000000596046448f' 'char: Non displayable
int: 1
float: 1.0000001f
double: 1.0000001192092896'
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
check 'integer lower boundary' '-2147483648' 'char: impossible
int: -2147483648
float: -2.1474836e+09f
double: -2147483648.0'
check 'integer underflow' '-2147483649' 'char: impossible
int: impossible
float: impossible
double: impossible'
check 'float underflow to zero' '1e-999f' 'char: impossible
int: impossible
float: impossible
double: impossible'
check 'double underflow to zero' '1e-9999' 'char: impossible
int: impossible
float: impossible
double: impossible'
check 'zero with small exponent' '0e-999f' 'char: Non displayable
int: 0
float: 0.0f
double: 0.0'
check 'float overflow from double' '3.5e38' 'char: impossible
int: impossible
float: impossible
double: 3.5e+38'
check 'invalid literal' '42xyz' 'char: impossible
int: impossible
float: impossible
double: impossible'

exit "$failed"
