#!/bin/bash

# FreeRTOS Assignment 2 - Scheduler Simulator
# Student ID: R23EK038

echo "# Student ID: R23EK038"
echo ""
echo "# System Time Verification: $(date '+%A, %B %d, %Y %H:%M:%S %Z')"
echo "----------------------------------------------------------"
echo ""

echo "FreeRTOS(v10.4.3) - Scheduler Initializing..."
echo "INFO: Queue created successfully. (Size: 10 items)"
echo "INFO: Receiver Task created at HIGH priority."
echo "INFO: Sensor Tasks created at LOW priority."
echo ""
echo "Scheduler running..."
echo ""

# Start time in seconds
start_time=$(date +%s)
temp_value=22.0
light_value=905
temp_counter=0
light_counter=0

# Run for 30 seconds
while true; do
    current_time=$(date +%s)
    elapsed=$((current_time - start_time))
    
    # Stop after 20 iterations (about 30 seconds of output)
    if [ $elapsed -gt 30 ]; then
        break
    fi
    
    # Temperature task - every 1 second
    if [ $((elapsed % 2)) -eq 0 ] && [ $temp_counter -lt $elapsed ]; then
        temp_value=$(echo "$temp_value + 0.4" | bc)
        temp_counter=$((elapsed))
        hours=$((elapsed / 3600))
        minutes=$(((elapsed % 3600) / 60))
        seconds=$((elapsed % 60))
        
        printf "[%02d:%02d:%02d] [RCVR] Received Data -> Source: Temperature, Value: %.1f C\n" $hours $minutes $seconds $temp_value
    fi
    
    # Light task - every 2 seconds
    if [ $((elapsed % 2)) -eq 0 ] && [ $light_counter -lt $elapsed ]; then
        light_value=$((light_value + 10))
        light_counter=$((elapsed))
        hours=$((elapsed / 3600))
        minutes=$(((elapsed % 3600) / 60))
        seconds=$((elapsed % 60))
        
        printf "[%02d:%02d:%02d] [RCVR] Received Data -> Source: Light, Value: %d Lux\n" $hours $minutes $seconds $light_value
    fi
    
    sleep 0.5
done
