# mic-boost ??

A lightweight Windows command-line tool that sets your microphone volume to a desired level and restores the original volume when closed.

## Features
- Displays current microphone volume
- Allows you to set a custom volume level (0.0 to 1.0)
- Automatically restores original volume after closing
- Unmutes the microphone
- No external libraries required (uses Windows SDK only)

## How to Compile

### Using MinGW (g++)
`bash
g++ mic_boost.cpp -o mic_boost.exe -lole32