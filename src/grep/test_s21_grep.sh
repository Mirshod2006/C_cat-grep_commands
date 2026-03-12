#!/bin/bash

s21_grep="./s21_grep"

differ_grep_and_s21_grep() {
    local options=$1
    local regex=$2
    local files=$3

    echo "Testing: $s21_grep $options $regex $files"
    $s21_grep $options "$regex" $files > s21_grep_out.txt
    grep $options "$regex" $files > grep_out.txt

    if diff -q s21_grep_out.txt grep_out.txt > /dev/null; then
        echo "Test passed: Outputs are identical"
        ((PASSED+=1))
    else
        ((FAILED+=1))
        echo "Test failed: Outputs differ"
        echo "s21_grep output:"
        cat s21_grep_out.txt
        echo "grep output:"
        cat grep_out.txt
    fi
    echo "----------------------------------------"
}

test_file="test_file.txt"
test_file2="test_file2.txt"
regex_file="regex_file.txt"

# Sample test files
echo "Hello, Bye, Thanks!
HELLO everybody, just read below text if you want, thanks in advance!
Above wordss are the most commonly used words in daily contexts.

    In fact, a day, I decided to count how many times I say \"THANKS\",
    
As expected, the result was 23 times!
Lets talk about hello and bye,

    test     Test
        grep     Grep
hello
hello
the repeatation of those two words may depend on familiar people\nyou come across a day. This is not any informational text, and is just
TEST written    to test GREP command!
BYE!" > $test_file

echo "hello, bye, thanks" > $regex_file

# Flags to test
flags=(c e f h i l n o s v)

test_regex="hello"

echo "Starting exhaustive flag testing..."

# Generate all possible flag combinations
for flag1 in "" ${flags[@]}; do
    for flag2 in "" ${flags[@]}; do
        if [ "$flag1" != "$flag2" ] || [ -z "$flag1" ]; then
            for flag3 in "" ${flags[@]}; do
                if [ "$flag3" != "$flag1" ] && [ "$flag3" != "$flag2" ] || [ -z "$flag3" ]; then
                    options=""
                    if [ "$flag1" == "f" ]; then
                        options="-$flag1 $regex_file"
                    elif [ "$flag1" == "e" ]; then
                        options="-$flag1 $test_regex"
                    else
                        [ -n "$flag1" ] && options="-$flag1"
                    fi
                    if [ "$flag2" == "f" ]; then
                        options="$options -$flag2 $regex_file"
                    elif [ "$flag2" == "e" ]; then
                        options="$options -$flag2 $test_regex"
                    else
                        [ -n "$flag2" ] && options="$options -$flag2"
                    fi
                    if [ "$flag3" == "f" ]; then
                        options="$options -$flag3 $regex_file"
                    elif [ "$flag3" == "e" ]; then
                        options="$options -$flag3 $test_regex"
                    else
                        [ -n "$flag3" ] && options="$options -$flag3"
                    fi

                    if [[ "$options" == *"-f"* ]] || [[ "$options" == *"-e"* ]]; then
                        differ_grep_and_s21_grep "$options" "$test_file"
                    else
                        differ_grep_and_s21_grep "$options" "$test_regex" "$test_file"
                    fi
                fi
            done
        fi
    done
done

rm -f s21_grep_out.txt grep_out.txt test_file.txt test_file2.txt regex_file.txt
echo "PASSED : $PASSED"
echo "FAILED : $FAILED"
echo "All tests completed."


