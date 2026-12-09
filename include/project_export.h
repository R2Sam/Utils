#pragma once

#if defined(_WIN32) || defined(__CYGWIN__)
#ifdef PROJECT_STATIC
#define PROJECT_EXPORT
#elif defined(PROJECT_EXPORTS)
#define PROJECT_EXPORT __declspec(dllexport)
#else
#define PROJECT_EXPORT __declspec(dllimport)
#endif
#else
#if defined(__GNUC__) && __GNUC__ >= 4
#define PROJECT_EXPORT __attribute__((visibility("default")))
#else
#define PROJECT_EXPORT
#endif
#endif