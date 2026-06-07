// =============================================
// LAB 22 & LAB 23 - Combined Native Code
// Native Computation Engine with Anti-Debug Protection
// =============================================

// =============================================
// STANDARD LIBRARY INCLUDES
// =============================================
// JNI header for Java-Native communication
#include <jni.h>
// String manipulation utilities for C++
#include <string>
// Standard algorithms (reverse, etc.)
#include <algorithm>
// Integer limits for overflow detection
#include <climits>
// Android native logging system
#include <android/log.h>

// =============================================
// LAB 23: ANTI-DEBUG SPECIFIC INCLUDES
// =============================================
// File operations for reading /proc/self/maps
#include <cstdio>
// String operations for pattern matching
#include <cstring>
// Process tracing system call
#include <sys/ptrace.h>
// POSIX standard definitions
#include <unistd.h>

// =============================================
// LOGGING CONFIGURATION
// =============================================
// Tag for computation engine logs (Lab22)
#define COMPUTE_TAG "COMPUTE_ENGINE"
// Tag for security monitoring logs (Lab23)
#define SECURITY_TAG "SECURITY_CHECK"

// Info-level logging macro
#define LOG_INFO(tag, ...) __android_log_print(ANDROID_LOG_INFO, tag, __VA_ARGS__)
// Warning-level logging macro
#define LOG_WARN(tag, ...) __android_log_print(ANDROID_LOG_WARN, tag, __VA_ARGS__)
// Error-level logging macro
#define LOG_ERROR(tag, ...) __android_log_print(ANDROID_LOG_ERROR, tag, __VA_ARGS__)

// =============================================
// LAB 23: ANTI-DEBUG PROTECTION FUNCTIONS
// =============================================

// --------------------------------------------------
// Defense Mechanism 1: Debugger Detection via ptrace
//
// How it works:
// ptrace(PTRACE_TRACEME, ...) tells the kernel that
// this process wants to be traced by its parent.
// If a debugger is ALREADY attached, this call fails
// and returns -1, indicating suspicious activity.
// --------------------------------------------------
static bool checkForDebugger() {
    // Attempt to set traceme flag
    // Returns 0 on success, -1 if already being traced
    long ptrace_result = ptrace(PTRACE_TRACEME, 0, 0, 0);

    if (ptrace_result == -1) {
        LOG_ERROR(SECURITY_TAG, "!!! ALERT: Debugger attachment detected via ptrace !!!");
        return true;  // Debugger found - security threat
    }

    LOG_INFO(SECURITY_TAG, "Ptrace check passed - no debugger detected");
    return false;  // No debugger - environment is clean
}

// --------------------------------------------------
// Defense Mechanism 2: Memory Map Inspection
//
// How it works:
// Reads /proc/self/maps which shows all memory regions
// and loaded libraries in the current process.
// Searches for known instrumentation/hooking framework
// signatures that indicate analysis tools are present.
// --------------------------------------------------
static bool scanMemoryMap() {
    // Open the process memory map file
    // /proc/self/maps contains all loaded libraries and memory regions
    FILE* maps_file = fopen("/proc/self/maps", "r");

    if (maps_file == nullptr) {
        LOG_WARN(SECURITY_TAG, "Cannot access /proc/self/maps - permission denied?");
        return false;
    }

    // Buffer to hold each line from the maps file
    char line_buffer[512];

    // List of suspicious framework signatures to detect
    // These are common dynamic analysis and hooking tools
    const char* suspicious_patterns[] = {
            "frida",           // Frida dynamic instrumentation framework
            "libfrida",        // Frida native library component
            "xposed",          // Xposed framework for method hooking
            "substrate",       // Cydia Substrate hooking engine
            "gdbserver",       // GNU Debugger server (remote debugging)
            "libgdb",          // GDB client library
            "magisk",          // Magisk root solution with hiding capabilities
            "libhook",         // Generic hooking library indicator
            "libinject",       // Library injection tool signature
            "libcydia"         // Alternative Cydia substrate name
    };

    // Calculate number of patterns to check
    int pattern_count = sizeof(suspicious_patterns) / sizeof(suspicious_patterns[0]);

    // Read the memory map line by line
    while (fgets(line_buffer, sizeof(line_buffer), maps_file)) {
        // Check current line against each suspicious pattern
        for (int i = 0; i < pattern_count; i++) {
            // strstr returns pointer to match or NULL if not found
            if (strstr(line_buffer, suspicious_patterns[i]) != nullptr) {
                LOG_ERROR(SECURITY_TAG,
                          "!!! THREAT FOUND: '%s' detected in memory map",
                          suspicious_patterns[i]);
                LOG_ERROR(SECURITY_TAG, "Line content: %s", line_buffer);
                fclose(maps_file);
                return true;  // Threat detected
            }
        }
    }

    fclose(maps_file);
    LOG_INFO(SECURITY_TAG, "Memory map scan complete - no threats identified");
    return false;  // No threats found
}

// --------------------------------------------------
// Main Security Evaluation (Called from Java)
//
// Combines both detection methods and returns
// overall security assessment as boolean.
// TRUE = security issue detected (unsafe)
// FALSE = environment is clean (safe)
// --------------------------------------------------
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_lab23_1nativecalculator_MainActivity_evaluateEnvironmentSecurity(
        JNIEnv* jni_env,
        jobject /* caller_object */) {

    LOG_INFO(SECURITY_TAG, "========================================");
    LOG_INFO(SECURITY_TAG, "Starting environment security evaluation");
    LOG_INFO(SECURITY_TAG, "========================================");

    // Run both detection checks
    bool debugger_found = checkForDebugger();
    bool memory_threats_found = scanMemoryMap();

    // Determine overall security status
    if (debugger_found || memory_threats_found) {
        LOG_ERROR(SECURITY_TAG, "========================================");
        LOG_ERROR(SECURITY_TAG, "SECURITY VERDICT: ENVIRONMENT COMPROMISED");
        LOG_ERROR(SECURITY_TAG, "  - Debugger detected: %s", debugger_found ? "YES" : "NO");
        LOG_ERROR(SECURITY_TAG, "  - Memory threats: %s", memory_threats_found ? "YES" : "NO");
        LOG_ERROR(SECURITY_TAG, "========================================");
        return JNI_TRUE;  // Return TRUE = security problem exists
    }

    LOG_INFO(SECURITY_TAG, "========================================");
    LOG_INFO(SECURITY_TAG, "SECURITY VERDICT: ENVIRONMENT CLEAN");
    LOG_INFO(SECURITY_TAG, "========================================");
    return JNI_FALSE;  // Return FALSE = no security issues
}

// =============================================
// LAB 22: COMPUTATION FUNCTIONS
// =============================================

// --------------------------------------------------
// Function 1: Engine Status Message
// Simple demonstration of returning a string from C++
// --------------------------------------------------
extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_lab23_1nativecalculator_MainActivity_getEngineStatus(
        JNIEnv* jni_env,
        jobject /* caller_object */) {

    LOG_INFO(COMPUTE_TAG, "Engine status requested from application");
    return jni_env->NewStringUTF("Native Compute Engine Active v2.0");
}

// --------------------------------------------------
// Function 2: Power Calculation with Error Handling
// Demonstrates integer parameters and overflow detection
// --------------------------------------------------
extern "C"
JNIEXPORT jint JNICALL
Java_com_example_lab23_1nativecalculator_MainActivity_computePower(
        JNIEnv* jni_env,
        jobject /* caller_object */,
        jint base_value,
        jint exponent_value) {

    // Input validation: reject negative exponents
    if (exponent_value < 0) {
        LOG_ERROR(COMPUTE_TAG, "Invalid input: negative exponent %d", exponent_value);
        return -1;  // Error code: negative exponent
    }

    // Input validation: handle mathematically undefined 0^0
    if (base_value == 0 && exponent_value == 0) {
        LOG_ERROR(COMPUTE_TAG, "Invalid input: 0^0 is mathematically undefined");
        return -2;  // Error code: undefined operation
    }

    // Calculate power with overflow protection
    long long result = 1;
    for (int step = 0; step < exponent_value; step++) {
        result *= base_value;

        // Check if result exceeds integer maximum
        if (result > INT_MAX) {
            LOG_ERROR(COMPUTE_TAG, "Overflow: %d^%d exceeds INT_MAX",
                      base_value, exponent_value);
            return -3;  // Error code: integer overflow
        }
    }

    LOG_INFO(COMPUTE_TAG, "Successfully computed: %d^%d = %lld",
             base_value, exponent_value, result);
    return static_cast<jint>(result);
}

// --------------------------------------------------
// Function 3: String Reversal
// Demonstrates Java String to C++ string conversion
// --------------------------------------------------
extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_lab23_1nativecalculator_MainActivity_reverseText(
        JNIEnv* jni_env,
        jobject /* caller_object */,
        jstring input_string) {

    // Null check: prevent crash from null input
    if (input_string == nullptr) {
        LOG_ERROR(COMPUTE_TAG, "Received null string pointer");
        return jni_env->NewStringUTF("ERROR: Null input provided");
    }

    // Convert Java string to C-style string
    const char* native_chars = jni_env->GetStringUTFChars(input_string, nullptr);

    if (native_chars == nullptr) {
        LOG_ERROR(COMPUTE_TAG, "Failed to convert Java string to native");
        return jni_env->NewStringUTF("ERROR: String conversion failed");
    }

    // Create C++ string for manipulation
    std::string working_copy(native_chars);

    // Release Java string resources (prevents memory leak)
    jni_env->ReleaseStringUTFChars(input_string, native_chars);

    // Apply reverse transformation
    std::reverse(working_copy.begin(), working_copy.end());

    LOG_INFO(COMPUTE_TAG, "String reversal completed successfully");
    return jni_env->NewStringUTF(working_copy.c_str());
}

// --------------------------------------------------
// Function 4: Array Average Calculation
// Demonstrates Java int array handling in C++
// --------------------------------------------------
extern "C"
JNIEXPORT jint JNICALL
Java_com_example_lab23_1nativecalculator_MainActivity_calculateArrayAverage(
        JNIEnv* jni_env,
        jobject /* caller_object */,
        jintArray data_array) {

    // Null check: prevent crash from null array
    if (data_array == nullptr) {
        LOG_ERROR(COMPUTE_TAG, "Received null array reference");
        return -1;  // Error code: null array
    }

    // Get the number of elements in the array
    jsize array_length = jni_env->GetArrayLength(data_array);

    // Handle empty array edge case
    if (array_length == 0) {
        LOG_INFO(COMPUTE_TAG, "Empty array received, returning 0");
        return 0;
    }

    // Get direct access to array elements in memory
    jint* elements = jni_env->GetIntArrayElements(data_array, nullptr);

    if (elements == nullptr) {
        LOG_ERROR(COMPUTE_TAG, "Failed to access array memory");
        return -2;  // Error code: memory access failure
    }

    // Calculate sum of all elements
    long long sum = 0;
    for (jsize i = 0; i < array_length; i++) {
        sum += elements[i];
    }

    // Release array memory back to Java VM
    // JNI_ABORT means don't copy changes back to Java (we only read)
    jni_env->ReleaseIntArrayElements(data_array, elements, JNI_ABORT);

    // Calculate integer average
    jint average = static_cast<jint>(sum / array_length);

    LOG_INFO(COMPUTE_TAG, "Array average calculated: %d (from %d elements, total: %lld)",
             average, array_length, sum);
    return average;
}