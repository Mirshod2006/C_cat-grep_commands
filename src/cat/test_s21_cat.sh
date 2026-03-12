#!/bin/bash

S21_CAT="./s21_cat"
PASSED=0
FAILED=0

differ_cat_and_s21_cat() {
    local files=$1
    local options=$2

    echo "Testing: $S21_CAT $options $files"

    $S21_CAT $options $files > s21_cat_output.txt
    cat $options $files > cat_output.txt

    if diff -q s21_cat_output.txt cat_output.txt > /dev/null; then
        echo "Test passed: Outputs are identical"
        ((PASSED+=1))
    else
        echo "Test failed: Outputs differ"
        echo "s21_cat output:"
        cat s21_cat_output.txt
        echo "cat output:"
        cat cat_output.txt
        ((FAILED+=1))
    fi
    echo "----------------------------------------"
}

TEST_FILE="test_file.txt"
TEST_FILE2="test_file2.txt"

echo "This just line nothing else
    In order process I need also        tabs
As you know this is pretty seperated text
I have flags also to work with empty lines

I need more empty lines




Last line" > $TEST_FILE

echo "Second test file content" > $TEST_FILE2

flags=(b e n s t)

gnu_flags=(--number-nonblank --number --squeeze-blank -T -E)

echo "Starting exhaustive flag testing..."


for flag1 in "" ${flags[@]}; do
    for flag2 in "" ${flags[@]}; do
        if [ "$flag1" != "$flag2" ] || [ -z "$flag1" ]; then
            for flag3 in "" ${flags[@]}; do
                if [ "$flag3" != "$flag1" ] && [ "$flag3" != "$flag2" ] || [ -z "$flag3" ]; then
                    options=""
                    [ -n "$flag1" ] && options="-$flag1"
                    [ -n "$flag2" ] && options="$options -$flag2"
                    [ -n "$flag3" ] && options="$options -$flag3"
                    differ_cat_and_s21_cat "$options" "$TEST_FILE"
                fi
            done
        fi
    done
done

for flag1 in "" ${gnu_flags[@]}; do
    for flag2 in "" ${gnu_flags[@]}; do
        if [ "$flag1" != "$flag2" ] || [ -z "$flag1" ]; then
            for flag3 in "" ${gnu_flags[@]}; do
                if [ "$flag3" != "$flag1" ] && [ "$flag3" != "$flag2" ] || [ -z "$flag3" ]; then
                    options=""
                    [ -n "$flag1" ] && options="$flag1"
                    [ -n "$flag2" ] && options="$options $flag2"
                    [ -n "$flag3" ] && options="$options $flag3"
                    differ_cat_and_s21_cat "$options" "$test_file"
                fi
            done
        fi
    done
done

rm -f s21_cat_output.txt cat_output.txt test_file.txt test_file2.txt
echo "PASSED : $PASSED"
echo "FAILED : $FAILED"
echo "All tests completed."

