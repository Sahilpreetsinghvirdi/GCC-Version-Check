#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Architectural Definitions & Constraints --- */
#define BUFFER_SIZE 128
#define SUCCESS_CODE 0
#define FAILURE_CODE 1

// Compile-time guard: Enforce minimum GCC 4.6 requirement if using static asserts
#if defined(__GNUC__) && ((__GNUC__ < 4) || (__GNUC__ == 4 && __GNUC_MINOR__ < 6))
    #error "Legacy compiler detected! This code requires at least GCC 4.6."
#endif

/* --- Structured Types --- */
typedef struct {
    int major;
    int minor;
    int patch;
    char raw_string[BUFFER_SIZE];
    char c_standard[BUFFER_SIZE];
} CompilerProfile;

/* --- Core Logic Functions --- */

/**
 * Maps the standard version macro to a human-readable C Standard profile.
 */
void resolve_c_standard(char *dest_buffer, size_t max_len) {
#if defined(__STDC_VERSION__)
    long std_ver = __STDC_VERSION__;
    if (std_ver >= 202311L) {
        snprintf(dest_buffer, max_len, "C23 (ISO/IEC 9899:2024)");
    } else if (std_ver >= 201710L) {
        snprintf(dest_buffer, max_len, "C17 (ISO/IEC 9899:2018)");
    } else if (std_ver >= 201112L) {
        snprintf(dest_buffer, max_len, "C11 (ISO/IEC 9899:2011)");
    } else if (std_ver >= 199901L) {
        snprintf(dest_buffer, max_len, "C99 (ISO/IEC 9899:1999)");
    } else {
        snprintf(dest_buffer, max_len, "C94 / Amendment 1");
    }
#else
    snprintf(dest_buffer, max_len, "C89 / C90 (Legacy ANSI C)");
#endif
}

/**
 * Extracts and maps compiler details safely into the engine structure.
 */
int probe_compiler_metrics(CompilerProfile *profile) {
    if (!profile) return FAILURE_CODE;

    // Clear structure safely
    memset(profile, 0, sizeof(CompilerProfile));

#if defined(__GNUC__) && !defined(__clang__) && !defined(__INTEL_COMPILER)
    // Populate raw integers from GNU macros
    profile->major = __GNUC__;
    profile->minor = __GNUC_MINOR__;
    
    #ifdef __GNUC_PATCHLEVEL__
        profile->patch = __GNUC_PATCHLEVEL__;
    #else
        profile->patch = 0;
    #endif

    // Format safe identifier string 
    snprintf(profile->raw_string, BUFFER_SIZE, "GNU GCC %d.%d.%d", 
             profile->major, profile->minor, profile->patch);
             
    // Capture environment compliance profile
    resolve_c_standard(profile->c_standard, BUFFER_SIZE);
    return SUCCESS_CODE;
#else
    // Fallback block if compiled on non-GCC system 
    snprintf(profile->raw_string, BUFFER_SIZE, "Unknown Non-GCC Compiler Engine");
    snprintf(profile->c_standard, BUFFER_SIZE, "Undetermined");
    return FAILURE_CODE;
#endif
}

/* --- Orchestration Entry Point --- */
int main(void) {
    CompilerProfile host_env;
    
    printf("[*] Initializing High-Fidelity Compiler Profiler...\n");
    
    int status = probe_compiler_metrics(&host_env);
    
    printf("\n=========================================\n");
    printf("        ENVIRONMENT ENVIRONMENT REPORT   \n");
    printf("=========================================\n");
    printf("Compiler Subsystem : %s\n", host_env.raw_string);
    printf("Major Revision     : %d\n", host_env.major);
    printf("Minor Revision     : %d\n", host_env.minor);
    printf("Patch Level        : %d\n", host_env.patch);
    printf("Active C Dialect   : %s\n", host_env.c_standard);
    printf("=========================================\n");

    if (status == SUCCESS_CODE) {
        printf("[+] Execution Status: Valid GNU Engine Profiled Successfully.\n");
        return EXIT_SUCCESS;
    } else {
        printf("[-] Execution Status: Target is not native GCC compiler.\n");
        return EXIT_FAILURE;
    }
}