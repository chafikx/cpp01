#!/bin/sh
# Tests for ./replace. Expected outputs are written by hand (no sed involved).
# Usage: make && sh test.sh

BIN="$(pwd)/replace"
DIR="$(mktemp -d)"
PASS=0
FAIL=0
trap 'rm -rf "$DIR"' EXIT

if [ ! -x "$BIN" ]; then
	echo "build first: make"
	exit 1
fi

# check <name> <input> <s1> <s2> <expected>   (all contents given as printf formats)
check()
{
	name="$1"; input="$2"; s1="$3"; s2="$4"; expected="$5"
	printf "$input" > "$DIR/in.txt"
	printf "$expected" > "$DIR/expected.txt"
	rm -f "$DIR/in.txt.replace"
	"$BIN" "$DIR/in.txt" "$s1" "$s2"
	rc=$?
	if [ $rc -eq 0 ] && cmp -s "$DIR/in.txt.replace" "$DIR/expected.txt"; then
		PASS=$((PASS + 1)); echo "ok   $name"
	else
		FAIL=$((FAIL + 1)); echo "FAIL $name (rc=$rc)"
	fi
}

# expect_error <name> <command...>: must exit 1, print on stderr only, create no output
expect_error()
{
	name="$1"; shift
	out="$("$@" 2>"$DIR/err.txt")"
	rc=$?
	if [ $rc -eq 1 ] && [ -z "$out" ] && [ -s "$DIR/err.txt" ]; then
		PASS=$((PASS + 1)); echo "ok   $name"
	else
		FAIL=$((FAIL + 1)); echo "FAIL $name (rc=$rc)"
	fi
}

check "simple"              'hello world\n'            world  there  'hello there\n'
check "several occurrences" 'a b a b a\n'              a      xyz    'xyz b xyz b xyz\n'
check "match at start"      'cat dog\n'                cat    bird   'bird dog\n'
check "match at end"        'dog cat'                  cat    bird   'dog bird'
check "no match"            'nothing here\n'           zzz    y      'nothing here\n'
check "empty s2 deletes"    'a-b-c\n'                  -      ''     'abc\n'
check "s2 contains s1"      'a a\n'                    a      aa     'aa aa\n'
check "overlapping"         'aaa\n'                    aa     b      'ba\n'
check "s1 longer than file" 'ab'                       abcdef x      'ab'
check "whole file"          'abc'                      abc    X      'X'
check "multi line"          'one\ntwo\none\n'          one    1      '1\ntwo\n1\n'
check "newline in s1"       'a\nb\n'                   'a
b'                          'a b' 'a b\n'
check "spaces and symbols"  'x $HOME *.c y\n'          '$HOME *.c' '[ok]' 'x [ok] y\n'
check "empty file"          ''                         a      b      ''
check "no trailing newline" 'end'                      end    fin    'fin'

# large file: 20000 lines "foo bar" -> every foo replaced
: > "$DIR/big.txt"
i=0
while [ $i -lt 20000 ]; do echo "foo bar" >> "$DIR/big.txt"; i=$((i + 1)); done
: > "$DIR/big.expected"
i=0
while [ $i -lt 20000 ]; do echo "FOOFOO bar" >> "$DIR/big.expected"; i=$((i + 1)); done
"$BIN" "$DIR/big.txt" foo FOOFOO
if cmp -s "$DIR/big.txt.replace" "$DIR/big.expected"; then
	PASS=$((PASS + 1)); echo "ok   large file"
else
	FAIL=$((FAIL + 1)); echo "FAIL large file"
fi

# the input file must never be modified
printf 'keep me\n' > "$DIR/orig.txt"
"$BIN" "$DIR/orig.txt" keep drop
if [ "$(cat "$DIR/orig.txt")" = "keep me" ]; then
	PASS=$((PASS + 1)); echo "ok   input untouched"
else
	FAIL=$((FAIL + 1)); echo "FAIL input untouched"
fi

# an existing .replace file is overwritten, not appended to
printf 'old junk that is long\n' > "$DIR/ow.txt.replace"
printf 'abc\n' > "$DIR/ow.txt"
"$BIN" "$DIR/ow.txt" b B
if [ "$(cat "$DIR/ow.txt.replace")" = "aBc" ]; then
	PASS=$((PASS + 1)); echo "ok   output overwritten"
else
	FAIL=$((FAIL + 1)); echo "FAIL output overwritten"
fi

printf 'data\n' > "$DIR/f.txt"
expect_error "no arguments"        "$BIN"
expect_error "two arguments"       "$BIN" "$DIR/f.txt" a
expect_error "four arguments"      "$BIN" "$DIR/f.txt" a b c
expect_error "missing file"        "$BIN" "$DIR/nope.txt" a b
expect_error "empty s1"            "$BIN" "$DIR/f.txt" "" b
mkdir "$DIR/adir"
expect_error "directory as input"  "$BIN" "$DIR/adir" a b
if [ "$(id -u)" -ne 0 ]; then
	printf 'secret\n' > "$DIR/noread.txt"
	chmod 000 "$DIR/noread.txt"
	expect_error "unreadable file" "$BIN" "$DIR/noread.txt" a b
else
	echo "skip unreadable file (running as root)"
fi
mkdir "$DIR/ro"
printf 'x\n' > "$DIR/ro/f.txt"
chmod 555 "$DIR/ro"
if [ "$(id -u)" -ne 0 ]; then
	expect_error "unwritable output dir" "$BIN" "$DIR/ro/f.txt" x y
	[ ! -e "$DIR/ro/f.txt.replace" ] || { FAIL=$((FAIL + 1)); echo "FAIL output created in read-only dir"; }
fi
chmod 755 "$DIR/ro"

echo "passed: $PASS, failed: $FAIL"
[ $FAIL -eq 0 ]
