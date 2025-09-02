#include <iostream>
#include <string>
#include <vector>
#include <immintrin.h>
#include <cstring>
#include <cstdint>
#include <cpuid.h>

bool check_cpu_support() {
    unsigned int eax, ebx, ecx, edx;
    
    // Check if CPUID is supported
    if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
        return false;
    }
    
    // Check for both SSE4.2 and required alignment support
    bool has_sse42 = (ecx & bit_SSE4_2) != 0;
    bool has_alignment = (ecx & bit_SSSE3) != 0;
    
    return has_sse42 && has_alignment;
}

using namespace std;

// SIMD data structure

struct AlignedPasswords {
    alignas(16) uint8_t current[16];
    alignas(16) uint8_t target[16];
};

// SIMD comparison function

// Modify comparePasswords_SIMD to handle alignment more safely
bool comparePasswords_SIMD(const string& attempt, const string& target) {
    AlignedPasswords aligned;
    
    try {
        // Zero out buffers
        memset(aligned.current, 0, 16);
        memset(aligned.target, 0, 16);
        
        // Safe copy with bounds checking
        size_t attempt_len = min(size_t(16), attempt.length());
        size_t target_len = min(size_t(16), target.length());
        
        if (attempt_len != target_len) return false;
        
        memcpy(aligned.current, attempt.c_str(), attempt_len);
        memcpy(aligned.target, target.c_str(), target_len);
        
        // Use unaligned loads to be safer
        __m128i current_simd = _mm_loadu_si128((__m128i*)aligned.current);
        __m128i target_simd = _mm_loadu_si128((__m128i*)aligned.target);
        
        __m128i result = _mm_cmpeq_epi8(current_simd, target_simd);
        return _mm_movemask_epi8(result) == 0xFFFF;
        
    } catch (...) {
        // Fall back to regular comparison if SIMD fails
        return false;
    }
}

bool increment(vector<int>& indices, int base) {
    for (int i = indices.size() - 1; i >= 0; --i) {
        if (indices[i] + 1 < base) {
            indices[i]++;
            return true;
        } else {
            indices[i] = 0;
        }
    }
    return false;
}


int crack() {
    string characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string target;
    bool use_simd = check_cpu_support();

    cout << "Enter the password to crack (any length): ";
    cin >> target;

    if (target.empty()) {
        cerr << "Error: Password cannot be empty\n";
        return 1;
    }

    int base = characters.size();
    int length = target.size();
    vector<int> indices(length, 0);
    long long attempts = 0;

    // Print SIMD status
    cout << "SIMD support: " << (use_simd ? "enabled" : "disabled") << "\n";
    
    while (true) {
        // Convert indices to string
        string attempt;
        attempt.reserve(length);
        for (int idx : indices) {
            attempt += characters[idx];
        }

        attempts++;
        
        // Use SIMD comparison only if supported and password length <= 16
        if (use_simd && length <= 16) {
            if (comparePasswords_SIMD(attempt, target)) {
                cout << "Password found: " << attempt << " in " << attempts << " attempts\n";
                break;
            }
        } else {
            if (attempt == target) {
                cout << "Password found: " << attempt << " in " << attempts << " attempts\n";
                break;
            }
        }

        if (!increment(indices, base)) {
            cout << "Password not found after trying all combinations.\n";
            break;
        }

        // Optional: Print progress every million attempts
        if (attempts % 1000000 == 0) {
            cout << "Attempts: " << attempts << "\r" << flush;
        }
    }

    return 0;
}

int main() {
    return crack();
}