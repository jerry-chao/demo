#!/bin/bash

# Test Runner Script for Futures Trading System
# This script runs all test programs sequentially

echo "========================================="
echo "Futures Trading System Test Suite"
echo "========================================="

# Build all test programs
echo "Building test programs..."
cd /home/zhangchao/work/demo
mkdir -p build
cd build
cmake ..
make

if [ $? -ne 0 ]; then
    echo "Build failed. Exiting."
    exit 1
fi

echo "Build successful."

# Define test programs
TEST_PROGRAMS=(
    "test_basic_trading"
    "test_abnormal_monitoring"
    "test_threshold_management"
    "test_error_prevention"
    "test_emergency_handling"
    "test_log_recording"
)

# Run each test program
for TEST in "${TEST_PROGRAMS[@]}"; do
    echo "========================================="
    echo "Running $TEST..."
    echo "========================================="
    
    if [ -f "../bin/$TEST" ]; then
        "../bin/$TEST"
        echo "$TEST completed with exit code $?"
    else
        echo "Error: $TEST executable not found!"
    fi
    
    echo ""
    echo "Press Enter to continue to the next test..."
    read
done

echo "========================================="
echo "All tests completed."
echo "========================================="