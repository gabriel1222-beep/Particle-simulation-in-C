#ifndef DEFER_H
#define DEFER_H

#define DEFER_CONCAT_(a, b) a##b
#define DEFER_CONCAT(a, b) DEFER_CONCAT_(a, b)

#if defined(__clang__)
    #if !__has_extension(blocks)
        #error "Clang requires -fblocks to use block-based defer"
    #endif

    static inline void _defer_cleanup_block(void (^*b)(void)) { (*b)(); }

    #define _DEFER_IMPL(id) \
        void (^DEFER_CONCAT(_defer_var_, id))(void) \
        __attribute__((cleanup(_defer_cleanup_block), unused)) = ^

#elif defined(__GNUC__)

    #define _DEFER_IMPL(id) \
        auto void DEFER_CONCAT(_defer_fn_, id)(int *); \
        int DEFER_CONCAT(_defer_var_, id) \
            __attribute__((cleanup(DEFER_CONCAT(_defer_fn_, id)), unused)); \
        void DEFER_CONCAT(_defer_fn_, id)(int *_)

#else
    #error "defer requires GCC or Clang"
#endif

#define _DEFER_HELPER(id) _DEFER_IMPL(id)
#define defer _DEFER_HELPER(__COUNTER__)

#endif // DEFER_H
