# Secret Knock Detector - macOS Build Instructions

## Overview
This is a CMake-based C++ application that runs Edge Impulse's secret knock detection model on macOS (Apple Silicon). It accepts keyboard input in two formats and runs neural network inference.

## Build Requirements
- macOS (Apple Silicon or Intel)
- CMake 3.13.1+
- Apple Clang compiler (included with Xcode)
- Standard C++17 support

## Quick Start

```bash
cd /path/to/project
mkdir build
cd build
cmake ..
make
./app
```

## Project Structure
```
project-root/
├── CMakeLists.txt           # Main build configuration
├── main.cpp                 # Application source (single file)
├── edge-impulse-sdk/        # Edge Impulse C++ SDK
├── model-parameters/        # Model metadata & variables
└── tflite-model/           # TensorFlow Lite compiled model
```

## How It Works

### Input Modes
The application supports two input modes:

**Mode 1: 100 Float Values**
- Enter 100 space or newline-separated float values
- Values are directly used as classifier input
- Example: `0.5 0.3 0.2 ... (100 values total)`

**Mode 2: Binary Pattern**
- Enter a binary string like "10110"
- Pattern is repeated cyclically to fill 100 samples
- Each `1` becomes 1.0f, each `0` becomes 0.0f
- Useful for testing knock patterns

### Classification Output
The app runs inference and displays:
- Per-class probabilities (RANDOM, SECRET)
- Timing information (DSP, NN, Anomaly detection)
- Special message when SECRET detected with >80% confidence

**Secret Knock Detection:**
```
🟢 SECRET KNOCK DETECTED → DOOR OPENED
```

## Build Details

### CMakeLists.txt Features
- **Automatic source discovery** using recursive file finding
- **Full TensorFlow Lite integration** with all microkernel operators
- **CMSIS DSP/NN support** for optimized operations
- **POSIX porting layer** for macOS compatibility
- **C++17 standard** with optimizations
- **Math library linking** (libm)

### Key Compilation Flags
```cmake
-Wno-unused-parameter      # Suppress Edge Impulse header warnings
-Wno-sign-compare          # Suppress comparison warnings
-Wno-unused-variable       # Suppress unused variable warnings
-fPIC                      # Position independent code
```

## Usage Example

```bash
$ ./app
========================================
   Secret Knock Detector - Host Version
========================================
Input frame size: 100 samples
Number of classes: 2

Select input mode:
  1) Enter 100 float values
  2) Enter binary pattern (e.g., '10110')
>> 2
Enter binary pattern (e.g., '10110'):
>> 10110

=== Classification Results ===
Timing:
  DSP: X ms
  NN: Y ms
  Anomaly: 0 ms

Class Probabilities:
  RANDOM:     XX.XXXXXX%
  SECRET:     XX.XXXXXX%

🟢 SECRET KNOCK DETECTED → DOOR OPENED
```

## Model Information
- **Input size:** 100 samples (from EI_CLASSIFIER_NN_INPUT_FRAME_SIZE)
- **Classes:** RANDOM, SECRET
- **Engine:** TensorFlow Lite compiled with Edge Impulse
- **Confidence threshold:** 0.8 (80%) for SECRET class

## Troubleshooting

### Build Fails with Missing Symbols
Ensure all Edge Impulse SDK sources are included in CMakeLists.txt. The build includes:
- TensorFlow Lite Micro kernels
- CMSIS DSP/NN operations
- Edge Impulse classifier runtime
- POSIX porting layer

### Slow Compile Times
The first build may take 1-2 minutes due to:
- Large TensorFlow Lite library (~500+ kernel implementations)
- Full CMSIS-DSP compilation
- Recursive source discovery

Subsequent builds are much faster (cached compilation).

### macOS-Specific Issues
- Requires AppleClang (Xcode Command Line Tools)
- ARM64 (Apple Silicon) and x86_64 (Intel) both supported
- Math library (-lm) automatically linked

## Deployment
For production use:
1. The executable can run standalone on any macOS system with compatible architecture
2. No runtime dependencies beyond system libraries
3. Binary size: ~2.3 MB (includes full TensorFlow Lite and DSP libraries)

## College TinyML Demo Notes
This solution is ideal for:
- Real-time inference demonstrations
- Interactive classroom examples
- Model validation without embedded hardware
- Batch testing with various input patterns
- Integration into larger systems (stdin/stdout compatible)

The single main.cpp file keeps the project simple and maintainable, while the CMakeLists.txt handles all complex SDK integration automatically.
