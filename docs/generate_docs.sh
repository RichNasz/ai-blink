#!/bin/bash

# AI-Blink Documentation Generator
# This script generates comprehensive documentation for the AI-Blink ESP32 project

echo "🎯 AI-Blink Documentation Generator"
echo "==================================="

# Check if doxygen is installed
if ! command -v doxygen &> /dev/null; then
    echo "❌ Doxygen not found. Installing..."
    # On macOS with Homebrew
    if command -v brew &> /dev/null; then
        brew install doxygen
    # On Ubuntu/Debian
    elif command -v apt-get &> /dev/null; then
        sudo apt-get update && sudo apt-get install -y doxygen
    else
        echo "Please install Doxygen manually: https://www.doxygen.nl/download.html"
        exit 1
    fi
fi

echo "📚 Generating Doxygen documentation..."
cd "$(dirname "$0")"

# Generate documentation
doxygen Doxyfile

if [ $? -eq 0 ]; then
    echo "✅ Documentation generated successfully!"
    echo "📁 Output location: $(pwd)/doxygen/html/index.html"
    echo ""
    echo "🌐 To view documentation:"
    echo "   open doxygen/html/index.html"
    echo ""
    echo "📊 Documentation includes:"
    echo "   • Complete API reference"
    echo "   • Function documentation"
    echo "   • Configuration details"
    echo "   • Hardware specifications"
    echo "   • AI development insights"
else
    echo "❌ Documentation generation failed!"
    echo "Check doxygen_warnings.log for details"
    exit 1
fi

echo ""
echo "🎉 Documentation generation complete!"
