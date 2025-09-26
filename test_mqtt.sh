#!/bin/bash

echo "Testing MQTT JSON Client Setup"
echo "================================"

# Check if mosquitto is installed
if command -v mosquitto &> /dev/null; then
    echo "✓ Mosquitto broker found"
else
    echo "✗ Mosquitto broker not found. Please install it:"
    echo "  Ubuntu/Debian: sudo apt-get install mosquitto mosquitto-clients"
    echo "  macOS: brew install mosquitto"
    exit 1
fi

# Check if libmosquitto-dev is installed
if pkg-config --exists libmosquitto; then
    echo "✓ libmosquitto development files found"
else
    echo "✗ libmosquitto development files not found"
    echo "  Ubuntu/Debian: sudo apt-get install libmosquitto-dev"
    exit 1
fi

# Check build system
echo "Building project..."
cd build
cmake .. && make

if [ $? -eq 0 ]; then
    echo "✓ Build successful"
    echo ""
    echo "To test the MQTT client:"
    echo "1. Start mosquitto broker: mosquitto -d"
    echo "2. Subscribe to messages: mosquitto_sub -t 'sensors/temperature' -v"
    echo "3. Run the client: ./mqtt_json_client"
else
    echo "✗ Build failed"
    exit 1
fi