#!/bin/bash

# Run all tests

echo "========================================="
echo "Running Test Suite"
echo "========================================="

./test_aes
echo ""

./test_des
echo ""

./test_rsa
echo ""

echo "========================================="
echo "All Tests Complete"
echo "========================================="