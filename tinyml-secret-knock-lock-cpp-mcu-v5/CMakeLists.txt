cmake_minimum_required(VERSION 3.13.1)
project(secret-knock-inference CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create the executable target
add_executable(app main.cpp)

# Include Edge Impulse SDK utilities
include(edge-impulse-sdk/cmake/utils.cmake)

# Add Edge Impulse SDK includes
target_include_directories(app PRIVATE .)
target_include_directories(app PRIVATE edge-impulse-sdk)
target_include_directories(app PRIVATE edge-impulse-sdk/classifier)
target_include_directories(app PRIVATE edge-impulse-sdk/porting)
target_include_directories(app PRIVATE model-parameters)

# Find and add all TFLite model source files
RECURSIVE_FIND_FILE_APPEND(MODEL_SOURCE "tflite-model" "*.cpp")
target_sources(app PRIVATE ${MODEL_SOURCE})

# Add Edge Impulse DSP sources
RECURSIVE_FIND_FILE_APPEND(EI_DSP_SOURCE "edge-impulse-sdk/dsp" "*.cpp")
target_sources(app PRIVATE ${EI_DSP_SOURCE})

# Add classifier C implementation
target_sources(app PRIVATE edge-impulse-sdk/classifier/ei_run_classifier_c.cpp)

# Add CMSIS-NN sources
RECURSIVE_FIND_FILE_APPEND(CMSIS_NN_SOURCE "edge-impulse-sdk/CMSIS/NN/Source" "*.c")
target_sources(app PRIVATE ${CMSIS_NN_SOURCE})

# Add CMSIS-DSP sources  
RECURSIVE_FIND_FILE_APPEND(CMSIS_DSP_SOURCE "edge-impulse-sdk/CMSIS/DSP/Source" "*.c")
target_sources(app PRIVATE ${CMSIS_DSP_SOURCE})

# Add TensorFlow Lite Micro sources
RECURSIVE_FIND_FILE_APPEND(TFLITE_SOURCE "edge-impulse-sdk/tensorflow/lite" "*.cc" "*.cpp" "*.c")
target_sources(app PRIVATE ${TFLITE_SOURCE})

# Add porting layer for POSIX/macOS
target_sources(app PRIVATE 
    edge-impulse-sdk/porting/posix/ei_classifier_porting.cpp
)

# Compiler flags for macOS
if(APPLE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -Wno-narrowing")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
endif()

# Suppress unused parameter warnings in Edge Impulse headers
target_compile_options(app PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-unused-variable)

# Link math library
target_link_libraries(app PRIVATE m)
