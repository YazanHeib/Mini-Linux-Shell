
#!/usr/bin/env bash

# Integration tests for Mini Linux Shell.

PROJECT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
SHELL_APP="$PROJECT_DIR/build/MyShellApp"

passed=0
failed=0

if [[ ! -x "$SHELL_APP" ]]; then
    echo "Error: Build the project before running tests."
    exit 1
fi

# Run tests in a temporary directory.
TEST_DIR="$(mktemp -d)"
trap 'rm -rf "$TEST_DIR"' EXIT

# Start a new shell for each test.
run_shell()
{
    local commands="$1"

    (
        cd "$TEST_DIR" || exit 1
        printf '%s\nexit\n' "$commands" | "$SHELL_APP"
    ) 2>&1
}

# Print PASS or FAIL.
print_result()
{
    local name="$1"
    local success="$2"

    if [[ "$success" == "true" ]]; then
        echo "[PASS] $name"
        ((passed+=1))
    else
        echo "[FAIL] $name"
        ((failed+=1))
    fi
}

# Check command output after the shell prompt.
test_output()
{
    local name="$1"
    local commands="$2"
    local expected="$3"
    local output

    output="$(run_shell "$commands")"

    if grep -Fq -- "\$ $expected" <<< "$output"; then
        print_result "$name" true
    else
        print_result "$name" false
        printf '%s\n' "$output"
    fi
}

# Check messages such as errors and job information.
test_message()
{
    local name="$1"
    local commands="$2"
    local expected="$3"
    local output

    output="$(run_shell "$commands")"

    if grep -Fq -- "$expected" <<< "$output"; then
        print_result "$name" true
    else
        print_result "$name" false
        printf '%s\n' "$output"
    fi
}

# Check the contents of a generated file.
test_file()
{
    local name="$1"
    local commands="$2"
    local filename="$3"
    local expected="$4"
    local output

    rm -f "$TEST_DIR/$filename"
    output="$(run_shell "$commands")"

    if [[ -f "$TEST_DIR/$filename" ]] &&
       [[ "$(cat "$TEST_DIR/$filename")" == "$expected" ]]; then
        print_result "$name" true
    else
        print_result "$name" false
        printf '%s\n' "$output"
    fi
}

echo "=================================="
echo " Mini Linux Shell - Tests"
echo "=================================="

# 1. Basic Commands

test_output "01 - PWD" \
    "pwd" "$TEST_DIR"

test_output "02 - Echo" \
    "echo Hello123" "Hello123"

test_output "03 - Multiple Arguments" \
    "echo Hello World" "Hello World"

test_message "04 - Unknown Command" \
    "unknown_command_123" "Command not found"

# 2. Built-in Commands

test_output "05 - CD Parent Directory" \
    $'cd ..\npwd' "$(dirname "$TEST_DIR")"

test_output "06 - CD Current Directory" \
    $'cd .\npwd' "$TEST_DIR"

test_message "07 - Invalid CD" \
    "cd missing_directory_123" "cd failed"

# 3. Pipelines

test_output "08 - Two-Stage Pipeline" \
    "echo Hello | wc -c" "6"

test_output "09 - Three-Stage Pipeline" \
    "printf abc | cat | wc -c" "3"

test_output "10 - Pipeline With Grep" \
    "echo Hello | grep Hello" "Hello"

test_output "11 - Pipeline With No Match" \
    "echo Hello | grep Goodbye | wc -l" "0"

test_message "12 - Missing Pipeline Stage" \
    "echo Hello |" "Illegal Syntax"

test_message "13 - Empty Pipeline Stage" \
    "echo Hello | | wc -c" "Illegal Syntax"

# 4. File Redirections

test_file "14 - Output Redirection" \
    "echo Hello > output.txt" "output.txt" "Hello"

test_output "15 - Input Redirection" \
    "cat < output.txt" "Hello"

test_file "16 - Input And Output Redirection" \
    "cat < output.txt > copy.txt" "copy.txt" "Hello"

test_message "17 - Missing Input File" \
    "cat < missing_file_123.txt" "Couldn't Open"

test_message "18 - Missing Output Filename" \
    "echo Hello >" "Missing File Name"

# 5. Background Jobs

test_message "19 - Background Execution" \
    "sleep 1 &" "Is Running In Background"

# 6. History

test_message "20 - Command History" \
    $'echo HistoryTest\nmyhistory' "1 echo"

# Final Results

echo
echo "=================================="
echo "Passed: $passed"
echo "Failed: $failed"
echo "Total:  $((passed + failed))"
echo "=================================="

if (( failed > 0 )); then
    exit 1
fi

exit 0