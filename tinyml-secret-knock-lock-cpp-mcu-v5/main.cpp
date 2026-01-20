#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// Edge Impulse SDK includes
#include "edge-impulse-sdk/classifier/ei_run_classifier.h"
#include "edge-impulse-sdk/dsp/numpy.hpp"
#include "model-parameters/model_metadata.h"

// Function to read 100 samples (2-second window) from CSV timestamp file
// CSV format: timestamp,button (where button is 0.0 or 1.0)
// Each row is 20ms apart, so 100 rows = 2000ms = 2 seconds
std::vector<float> read_csv_window(const std::string& csv_file, int window_number) {
    std::vector<float> input;
    std::ifstream file(csv_file);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << csv_file << std::endl;
        return std::vector<float>();
    }
    
    std::string line;
    int line_count = 0;
    int start_line = 2 + (window_number * EI_CLASSIFIER_NN_INPUT_FRAME_SIZE); // Line 2 = first data row (skip header)
    int end_line = start_line + EI_CLASSIFIER_NN_INPUT_FRAME_SIZE;
    
    while (std::getline(file, line)) {
        line_count++;
        
        if (line_count < start_line) continue;
        if (line_count >= end_line) break;
        
        // Parse CSV line: timestamp,button
        size_t comma_pos = line.find(',');
        if (comma_pos == std::string::npos) {
            std::cerr << "Error parsing CSV line " << line_count << std::endl;
            return std::vector<float>();
        }
        
        try {
            float button_value = std::stof(line.substr(comma_pos + 1));
            input.push_back(button_value);
        } catch (...) {
            std::cerr << "Error parsing float at line " << line_count << std::endl;
            return std::vector<float>();
        }
    }
    
    file.close();
    
    if (input.size() != EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
        std::cerr << "Error: Expected " << EI_CLASSIFIER_NN_INPUT_FRAME_SIZE 
                  << " samples, got " << input.size() << std::endl;
        return std::vector<float>();
    }
    
    return input;
}

// Function to read 100 button values directly from stdin
std::vector<float> read_direct_input() {
    std::vector<float> input;
    float value;
    
    std::cout << "Enter 100 button values (0.0=no press, 1.0=press, space or newline separated):" << std::endl;
    
    while (input.size() < EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
        if (!(std::cin >> value)) {
            std::cerr << "Error reading input. Please enter valid float values." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return std::vector<float>();
        }
        if (value != 0.0f && value != 1.0f) {
            std::cerr << "Error: Button values must be 0.0 or 1.0" << std::endl;
            return std::vector<float>();
        }
        input.push_back(value);
    }
    
    return input;
}

// Function to read short binary pattern and distribute uniformly across 100 samples
// Identified SECRET pattern from training data analysis:
// - Samples 0-19: silence (20 samples)
// - Samples 20-23: TAP 1 (4 samples)
// - Samples 24-31: pause (8 samples)
// - Samples 32-35: TAP 2 (4 samples)
// - Samples 36-67: long pause (32 samples)
// - Samples 68-71: TAP 3 (4 samples)
// - Samples 72-99: silence (28 samples)
std::vector<float> read_short_pattern() {
    std::vector<float> input(EI_CLASSIFIER_NN_INPUT_FRAME_SIZE, 0.0f);
    std::string pattern;
    
    std::cout << "Enter binary pattern (or leave blank for SECRET):" << std::endl;
    std::cout << "  Learned from training data: TAP-TAP-PAUSE-TAP" << std::endl;
    std::cout << "  Format: Enter 4-5 digits (e.g., 1101)" << std::endl;
    std::cout << "  Leave blank to use learned pattern: ";
    std::cin.ignore(); // Clear newline from previous input
    std::getline(std::cin, pattern);
    
    // If empty, use the SECRET pattern extracted from training data
    if (pattern.empty()) {
        // Create exact pattern from training data analysis (verified from CSV)
        // Silence: 0-19 (20 samples)
        // TAP 1: 20-23 (4 samples of 1)
        // Pause: 24-27 (4 samples of 0)
        // TAP 2: 28-31 (4 samples of 1)
        // Long pause: 32-67 (36 samples of 0)
        // TAP 3: 68-71 (4 samples of 1)
        // Silence: 72-99 (28 samples of 0)
        
        std::vector<int> tap_positions = {20, 21, 22, 23, 28, 29, 30, 31, 68, 69, 70, 71};
        for (int pos : tap_positions) {
            input[pos] = 1.0f;
        }
        
        std::cout << "  Using learned SECRET pattern from training data" << std::endl;
        std::cout << "  Pattern: TAP(4ms) PAUSE(4ms) TAP(4ms) PAUSE(36ms) TAP(4ms)" << std::endl;
        
        return input;
    }
    
    // Validate pattern contains only 0s and 1s
    if (pattern.length() < 1 || pattern.length() > 20) {
        std::cerr << "Error: Pattern must be 1-20 digits" << std::endl;
        return std::vector<float>();
    }
    
    for (char c : pattern) {
        if (c != '0' && c != '1') {
            std::cerr << "Error: Pattern must contain only '0' and '1'" << std::endl;
            return std::vector<float>();
        }
    }
    
    // Calculate scaling factor: how many samples each pattern digit gets
    int samples_per_digit = EI_CLASSIFIER_NN_INPUT_FRAME_SIZE / pattern.length();
    int remainder = EI_CLASSIFIER_NN_INPUT_FRAME_SIZE % pattern.length();
    
    // Fill the array by scaling each digit uniformly
    size_t output_idx = 0;
    for (size_t i = 0; i < pattern.length(); i++) {
        // How many samples does this digit occupy?
        int digit_samples = samples_per_digit;
        if (i < remainder) {
            digit_samples++; // Distribute remainder across first digits
        }
        
        if (pattern[i] == '1') {
            // Create a block of 4 continuous ones (matching training data tap duration)
            int ones_count = 4;
            int padding_before = (digit_samples - ones_count) / 2;
            int padding_after = digit_samples - ones_count - padding_before;
            
            // Add padding before
            for (int j = 0; j < padding_before; j++) {
                if (output_idx < EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
                    input[output_idx++] = 0.0f;
                }
            }
            
            // Add continuous ones
            for (int j = 0; j < ones_count; j++) {
                if (output_idx < EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
                    input[output_idx++] = 1.0f;
                }
            }
            
            // Add padding after
            for (int j = 0; j < padding_after; j++) {
                if (output_idx < EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
                    input[output_idx++] = 0.0f;
                }
            }
        } else {
            // '0' digit: fill entire space with zeros
            for (int j = 0; j < digit_samples; j++) {
                if (output_idx < EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
                    input[output_idx++] = 0.0f;
                }
            }
        }
    }
    
    std::cout << "  Pattern: " << pattern << " (custom)" << std::endl;
    std::cout << "  Scaled uniformly (" << samples_per_digit << " per digit)" << std::endl;
    
    return input;
}
// Function to print all class probabilities
void print_classification_results(const ei_impulse_result_t& result) {
    std::cout << "\n=== Classification Results ===" << std::endl;
    std::cout << "Timing:" << std::endl;
    std::cout << "  DSP: " << result.timing.dsp << " ms" << std::endl;
    std::cout << "  NN: " << result.timing.classification << " ms" << std::endl;
    std::cout << "  Anomaly: " << result.timing.anomaly << " ms" << std::endl;
    
    std::cout << "\nClass Probabilities:" << std::endl;
    
    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        ei_impulse_result_classification_t classification = result.classification[i];
        std::cout << "  " << std::setw(12) << std::left << classification.label 
                  << ": " << std::fixed << std::setprecision(6) 
                  << (classification.value * 100.0f) << "%" << std::endl;
    }
}

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "   Secret Knock Detector - Host Version" << std::endl;
    std::cout << "   Input: 2-second button press windows" << std::endl;
    std::cout << "   Trained on: 100 samples @ 20ms intervals" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Input frame size: " << EI_CLASSIFIER_NN_INPUT_FRAME_SIZE << " samples" << std::endl;
    std::cout << "Number of classes: " << EI_CLASSIFIER_LABEL_COUNT << std::endl;
    std::cout << "\nSelect input mode:" << std::endl;
    std::cout << "  1) Extract window from SECRET training CSV" << std::endl;
    std::cout << "  2) Extract window from RANDOM training CSV" << std::endl;
    std::cout << "  3) Enter short binary pattern (4-5 digits, auto-pad)" << std::endl;
    std::cout << "  4) Enter 100 button values directly (0.0 or 1.0)" << std::endl;
    std::cout << ">> ";
    
    int mode = 0;
    std::cin >> mode;
    
    std::vector<float> input;
    
    if (mode == 1) {
        std::cout << "Which window to extract? (0, 1, 2, ..., 49 for first 50):" << std::endl;
        int window = 0;
        std::cin >> window;
        
        std::string csv_path = "EDGE_SECRET_TIMESTAMP.csv";
        std::cout << "Extracting window " << window << " from " << csv_path << "..." << std::endl;
        input = read_csv_window(csv_path, window);
        
    } else if (mode == 2) {
        std::cout << "Which window to extract? (0, 1, 2, ..., 49 for first 50):" << std::endl;
        int window = 0;
        std::cin >> window;
        
        std::string csv_path = "EDGE_RANDOM_TIMESTAMP.csv";
        std::cout << "Extracting window " << window << " from " << csv_path << "..." << std::endl;
        input = read_csv_window(csv_path, window);
        
    } else if (mode == 3) {
        input = read_short_pattern();
        
    } else if (mode == 4) {
        input = read_direct_input();
    } else {
        std::cerr << "Invalid mode selected." << std::endl;
        return 1;
    }
    
    if (input.empty() || input.size() != EI_CLASSIFIER_NN_INPUT_FRAME_SIZE) {
        std::cerr << "Failed to read input or incorrect size." << std::endl;
        return 1;
    }
    
    // Show input samples (first 20)
    std::cout << "\nFirst 20 samples: ";
    for (int i = 0; i < 20 && i < input.size(); i++) {
        std::cout << (input[i] == 1.0f ? "1" : "0");
    }
    std::cout << " ..." << std::endl;
    
    // Create signal from input buffer
    ei::signal_t signal;
    int ret = ei::numpy::signal_from_buffer(input.data(), EI_CLASSIFIER_NN_INPUT_FRAME_SIZE, &signal);
    
    if (ret != EIDSP_OK) {
        std::cerr << "Error creating signal from buffer: " << ret << std::endl;
        return 1;
    }
    
    // Run classifier
    ei_impulse_result_t result = { 0 };
    EI_IMPULSE_ERROR error = run_classifier(&signal, &result, false);
    
    if (error != EI_IMPULSE_OK) {
        std::cerr << "Error running classifier: " << static_cast<int>(error) << std::endl;
        return 1;
    }
    
    // Print results
    print_classification_results(result);
    
    // Check for SECRET knock detected
    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        ei_impulse_result_classification_t classification = result.classification[i];
        
        // Check if this is the SECRET class with confidence > 0.8
        if (std::string(classification.label) == "SECRET" && classification.value > 0.8f) {
            std::cout << "\n";
            std::cout << "🟢 SECRET KNOCK DETECTED → DOOR OPENED" << std::endl;
            std::cout << "   Confidence: " << std::fixed << std::setprecision(2) 
                      << (classification.value * 100.0f) << "%" << std::endl;
            std::cout << "\n";
            break;
        }
    }
    
    return 0;
}
