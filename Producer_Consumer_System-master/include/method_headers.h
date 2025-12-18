#ifndef METHOD_HEADERS_H
#define METHOD_HEADERS_H

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>    // for usleep

// ===== Shared global counter (unsafe) =====
extern int counter;

// ===== Thread argument structure =====
typedef struct thread_arg {
    int id;         // Thread ID number
    int ops;        // Number of operations (steps)
    int delay_us;   // Delay between steps (microseconds)
} thread_arg_t;

// ===== Safe print function (mutex protected) =====
void safe_printf(const char* fmt, ...);

// ===== Method 1 function prototype =====
void method1();
void method2();
void method3();
void method4();
void method6();
void method7();

#endif