#ifndef DYNAMICARRAYDEFS_H
#define DYNAMICARRAYDEFS_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DYNAMIC_ARRAY_LOG(Name, message) \
    fprintf(stderr, "[\x1b[93mLOG\x1b[0m] \x1b[91m%s\x1b[0m: %s\n", #Name, message)

#define DYNAMIC_ARRAY_DECLARE(Name, Type)                                      \
    typedef struct {                                                         \
        Type *data;                                                           \
        size_t size;                                                          \
        size_t reserve;                                                       \
    } Name;                                                                   \
                                                                              \
    Name Name##_new(void);                                                    \
    int Name##_reserve(Name *arr, size_t capacity);                           \
    int Name##_push(Name *arr, Type value);                                   \
    int Name##_pop(Name *arr, Type *out_value);                               \
    int Name##_get(const Name *arr, size_t index, Type *out_value);            \
    int Name##_set(Name *arr, size_t index, Type value);                      \
    int Name##_insert(Name *arr, size_t index, Type value);                   \
    int Name##_remove(Name *arr, size_t index, Type *out_value);              \
    void Name##_clear(Name *arr);                                             \
    void Name##_free(Name *arr);

/* Invoke once per declared vector type in one .c file. */
#define DYNAMIC_ARRAY_IMPLEMENT(Name, Type)                                   \
    Name Name##_new(void) {                                                   \
        return (Name){ .data = NULL, .size = 0, .reserve = 0 };               \
    }                                                                         \
                                                                              \
    int Name##_reserve(Name *arr, size_t capacity) {                          \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "reserve: array is NULL");                \
            return -1;                                                        \
        }                                                                     \
        if (capacity <= arr->reserve)                                         \
            return 0;                                                         \
        if (capacity > SIZE_MAX / sizeof(Type)) {                             \
            DYNAMIC_ARRAY_LOG(Name, "reserve: capacity overflow");            \
            return -1;                                                        \
        }                                                                     \
        void *tmp = realloc(arr->data, capacity * sizeof(Type));              \
        if (!tmp) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "reserve: allocation failed");            \
            return -1;                                                        \
        }                                                                     \
        arr->data = (Type *)tmp;                                              \
        arr->reserve = capacity;                                              \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_push(Name *arr, Type value) {                                  \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "push: array is NULL");                   \
            return -1;                                                        \
        }                                                                     \
        if (arr->size == arr->reserve) {                                      \
            size_t capacity = arr->reserve ? arr->reserve : 1;                \
            if (arr->reserve) {                                               \
                if (arr->reserve > SIZE_MAX / 2) {                            \
                    DYNAMIC_ARRAY_LOG(Name, "push: capacity overflow");      \
                    return -1;                                                \
                }                                                             \
                capacity = arr->reserve * 2;                                  \
            }                                                                 \
            if (Name##_reserve(arr, capacity) != 0)                           \
                return -1;                                                    \
        }                                                                     \
        arr->data[arr->size++] = value;                                       \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_pop(Name *arr, Type *out_value) {                              \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "pop: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (arr->size == 0) {                                                 \
            DYNAMIC_ARRAY_LOG(Name, "pop: array is empty");                  \
            return -1;                                                        \
        }                                                                     \
        Type value = arr->data[--arr->size];                                  \
        if (out_value)                                                        \
            *out_value = value;                                               \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {              \
            size_t capacity = arr->reserve / 2;                               \
            if (capacity < 1)                                                 \
                capacity = 1;                                                 \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));          \
            if (tmp) {                                                        \
                arr->data = (Type *)tmp;                                      \
                arr->reserve = capacity;                                      \
            }                                                                 \
        }                                                                     \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_get(const Name *arr, size_t index, Type *out_value) {          \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "get: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (!out_value) {                                                     \
            DYNAMIC_ARRAY_LOG(Name, "get: output pointer is NULL");           \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "get: index out of range");               \
            return -1;                                                        \
        }                                                                     \
        *out_value = arr->data[index];                                        \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_set(Name *arr, size_t index, Type value) {                     \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "set: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "set: index out of range");               \
            return -1;                                                        \
        }                                                                     \
        arr->data[index] = value;                                             \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_insert(Name *arr, size_t index, Type value) {                  \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "insert: array is NULL");                 \
            return -1;                                                        \
        }                                                                     \
        if (index > arr->size) {                                               \
            DYNAMIC_ARRAY_LOG(Name, "insert: index out of range");             \
            return -1;                                                        \
        }                                                                     \
        if (Name##_push(arr, value) != 0)                                     \
            return -1;                                                        \
        memmove(&arr->data[index + 1], &arr->data[index],                     \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->data[index] = value;                                             \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_remove(Name *arr, size_t index, Type *out_value) {             \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "remove: array is NULL");                 \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "remove: index out of range");            \
            return -1;                                                        \
        }                                                                     \
        if (out_value)                                                        \
            *out_value = arr->data[index];                                    \
        memmove(&arr->data[index], &arr->data[index + 1],                     \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->size--;                                                          \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {              \
            size_t capacity = arr->reserve / 2;                               \
            if (capacity < 1)                                                 \
                capacity = 1;                                                 \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));          \
            if (tmp) {                                                        \
                arr->data = (Type *)tmp;                                      \
                arr->reserve = capacity;                                      \
            }                                                                 \
        }                                                                     \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    void Name##_clear(Name *arr) {                                            \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "clear: array is NULL");                  \
            return;                                                           \
        }                                                                     \
        arr->size = 0;                                                        \
    }                                                                         \
                                                                              \
    void Name##_free(Name *arr) {                                             \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "free: array is NULL");                   \
            return;                                                           \
        }                                                                     \
        free(arr->data);                                                      \
        *arr = Name##_new();                                                  \
    }

#define DYNAMIC_ARRAY_IMPLEMENT_STATIC(Name, Type)                                   \
    typedef struct {                                                         \
        Type *data;                                                           \
        size_t size;                                                          \
        size_t reserve;                                                       \
    } Name;                                                                   \
    Name Name##_new(void) {                                                   \
        return (Name){ .data = NULL, .size = 0, .reserve = 0 };               \
    }                                                                         \
                                                                              \
    int Name##_reserve(Name *arr, size_t capacity) {                          \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "reserve: array is NULL");                \
            return -1;                                                        \
        }                                                                     \
        if (capacity <= arr->reserve)                                         \
            return 0;                                                         \
        if (capacity > SIZE_MAX / sizeof(Type)) {                             \
            DYNAMIC_ARRAY_LOG(Name, "reserve: capacity overflow");            \
            return -1;                                                        \
        }                                                                     \
        void *tmp = realloc(arr->data, capacity * sizeof(Type));              \
        if (!tmp) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "reserve: allocation failed");            \
            return -1;                                                        \
        }                                                                     \
        arr->data = (Type *)tmp;                                              \
        arr->reserve = capacity;                                              \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_push(Name *arr, Type value) {                                  \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "push: array is NULL");                   \
            return -1;                                                        \
        }                                                                     \
        if (arr->size == arr->reserve) {                                      \
            size_t capacity = arr->reserve ? arr->reserve : 1;                \
            if (arr->reserve) {                                               \
                if (arr->reserve > SIZE_MAX / 2) {                            \
                    DYNAMIC_ARRAY_LOG(Name, "push: capacity overflow");      \
                    return -1;                                                \
                }                                                             \
                capacity = arr->reserve * 2;                                  \
            }                                                                 \
            if (Name##_reserve(arr, capacity) != 0)                           \
                return -1;                                                    \
        }                                                                     \
        arr->data[arr->size++] = value;                                       \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_pop(Name *arr, Type *out_value) {                              \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "pop: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (arr->size == 0) {                                                 \
            DYNAMIC_ARRAY_LOG(Name, "pop: array is empty");                  \
            return -1;                                                        \
        }                                                                     \
        Type value = arr->data[--arr->size];                                  \
        if (out_value)                                                        \
            *out_value = value;                                               \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {              \
            size_t capacity = arr->reserve / 2;                               \
            if (capacity < 1)                                                 \
                capacity = 1;                                                 \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));          \
            if (tmp) {                                                        \
                arr->data = (Type *)tmp;                                      \
                arr->reserve = capacity;                                      \
            }                                                                 \
        }                                                                     \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_get(const Name *arr, size_t index, Type *out_value) {          \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "get: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (!out_value) {                                                     \
            DYNAMIC_ARRAY_LOG(Name, "get: output pointer is NULL");           \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "get: index out of range");               \
            return -1;                                                        \
        }                                                                     \
        *out_value = arr->data[index];                                        \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_set(Name *arr, size_t index, Type value) {                     \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "set: array is NULL");                    \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "set: index out of range");               \
            return -1;                                                        \
        }                                                                     \
        arr->data[index] = value;                                             \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_insert(Name *arr, size_t index, Type value) {                  \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "insert: array is NULL");                 \
            return -1;                                                        \
        }                                                                     \
        if (index > arr->size) {                                               \
            DYNAMIC_ARRAY_LOG(Name, "insert: index out of range");             \
            return -1;                                                        \
        }                                                                     \
        if (Name##_push(arr, value) != 0)                                     \
            return -1;                                                        \
        memmove(&arr->data[index + 1], &arr->data[index],                     \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->data[index] = value;                                             \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    int Name##_remove(Name *arr, size_t index, Type *out_value) {             \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "remove: array is NULL");                 \
            return -1;                                                        \
        }                                                                     \
        if (index >= arr->size) {                                             \
            DYNAMIC_ARRAY_LOG(Name, "remove: index out of range");            \
            return -1;                                                        \
        }                                                                     \
        if (out_value)                                                        \
            *out_value = arr->data[index];                                    \
        memmove(&arr->data[index], &arr->data[index + 1],                     \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->size--;                                                          \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {              \
            size_t capacity = arr->reserve / 2;                               \
            if (capacity < 1)                                                 \
                capacity = 1;                                                 \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));          \
            if (tmp) {                                                        \
                arr->data = (Type *)tmp;                                      \
                arr->reserve = capacity;                                      \
            }                                                                 \
        }                                                                     \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    void Name##_clear(Name *arr) {                                            \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "clear: array is NULL");                  \
            return;                                                           \
        }                                                                     \
        arr->size = 0;                                                        \
    }                                                                         \
                                                                              \
    void Name##_free(Name *arr) {                                             \
        if (!arr) {                                                           \
            DYNAMIC_ARRAY_LOG(Name, "free: array is NULL");                   \
            return;                                                           \
        }                                                                     \
        free(arr->data);                                                      \
        *arr = Name##_new();                                                  \
    }

#endif /* DYNAMICARRAYDEFS_H */
