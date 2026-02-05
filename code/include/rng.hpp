// 独立实现
#pragma once
#include <random>
#include <omp.h>

// 返回线程安全的 ID，即使不在并行区域也返回 0
inline int getSafeThreadID() {
    return omp_in_parallel() ? omp_get_thread_num() : 0;
}

// 每个线程独立的 RNG 和分布，串行时也安全
inline thread_local std::mt19937 rng(std::random_device{}() + getSafeThreadID());
inline thread_local std::uniform_real_distribution<float> uniform01(0.0f, 1.0f);

inline float getUniform01() {
    return uniform01(rng);
}