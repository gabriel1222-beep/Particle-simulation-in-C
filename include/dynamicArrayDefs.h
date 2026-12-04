#ifndef DYNAMICARRAYDEFS_H
#define DYNAMICARRAYDEFS_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define DYNAMIC_ARRAY_DECLARE(Name, Type)                                  \
    typedef struct {                                                       \
        Type *data;                                                        \
        size_t size;                                                       \
        size_t reserve;                                                    \
    } Name;                                                                \
                                                                           \
    Name Name##_new(void);                                                 \
    int Name##_reserve(Name *arr, size_t capacity);                        \
    int Name##_push(Name *arr, Type value);                                \
    int Name##_pop(Name *arr, Type *out_value);                            \
    int Name##_get(const Name *arr, size_t index, Type *out_value);        \
    int Name##_set(Name *arr, size_t index, Type value);                   \
    int Name##_insert(Name *arr, size_t index, Type value);                \
    int Name##_remove(Name *arr, size_t index, Type *out_value);           \
    void Name##_clear(Name *arr);                                          \
    int Name##_insert_unordered(Name *arr, size_t index, Type value);      \
    int Name##_remove_unordered(Name *arr, size_t index, Type *out_value); \
    void Name##_free(Name *arr);

/* Invoke once per declared vector type in one .c file. */
#define DYNAMIC_ARRAY_IMPLEMENT(Name, Type)                                  \
    Name Name##_new(void) {                                                  \
        return (Name){.data = NULL, .size = 0, .reserve = 0};                \
    }                                                                        \
                                                                             \
    int Name##_reserve(Name *arr, size_t capacity) {                         \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (capacity <= arr->reserve)                                        \
            return 0;                                                        \
        if (capacity > SIZE_MAX / sizeof(Type)) {                            \
            return -1;                                                       \
        }                                                                    \
        void *tmp = realloc(arr->data, capacity * sizeof(Type));             \
        if (!tmp) {                                                          \
            return -1;                                                       \
        }                                                                    \
        arr->data = (Type *)tmp;                                             \
        arr->reserve = capacity;                                             \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_push(Name *arr, Type value) {                                 \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (arr->size == arr->reserve) {                                     \
            size_t capacity = arr->reserve ? arr->reserve : 1;               \
            if (arr->reserve) {                                              \
                if (arr->reserve > SIZE_MAX / 2) {                           \
                    return -1;                                               \
                }                                                            \
                capacity = arr->reserve * 2;                                 \
            }                                                                \
            if (Name##_reserve(arr, capacity) != 0)                          \
                return -1;                                                   \
        }                                                                    \
        arr->data[arr->size++] = value;                                      \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_pop(Name *arr, Type *out_value) {                             \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (arr->size == 0) {                                                \
            return -1;                                                       \
        }                                                                    \
        Type value = arr->data[--arr->size];                                 \
        if (out_value)                                                       \
            *out_value = value;                                              \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_get(const Name *arr, size_t index, Type *out_value) {         \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (!out_value) {                                                    \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        *out_value = arr->data[index];                                       \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_set(Name *arr, size_t index, Type value) {                    \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_insert(Name *arr, size_t index, Type value) {                 \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index > arr->size) {                                             \
            return -1;                                                       \
        }                                                                    \
        if (Name##_push(arr, value) != 0)                                    \
            return -1;                                                       \
        memmove(&arr->data[index + 1], &arr->data[index],                    \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_remove(Name *arr, size_t index, Type *out_value) {            \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        if (out_value)                                                       \
            *out_value = arr->data[index];                                   \
        memmove(&arr->data[index], &arr->data[index + 1],                    \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->size--;                                                         \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    void Name##_clear(Name *arr) {                                           \
        if (!arr) {                                                          \
            return;                                                          \
        }                                                                    \
        arr->size = 0;                                                       \
    }                                                                        \
                                                                             \
    void Name##_free(Name *arr) {                                            \
        if (!arr) {                                                          \
            return;                                                          \
        }                                                                    \
        free(arr->data);                                                     \
        *arr = Name##_new();                                                 \
    }                                                                        \
    int Name##_insert_unordered(Name *arr, size_t index, Type value) {       \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index > arr->size) {                                             \
            return -1;                                                       \
        }                                                                    \
                                                                             \
        size_t old_size = arr->size;                                         \
        if (Name##_push(arr, value) != 0)                                    \
            return -1;                                                       \
                                                                             \
        if (index < old_size)                                                \
            arr->data[old_size] = arr->data[index];                          \
                                                                             \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_remove_unordered(Name *arr, size_t index, Type *out_value) {  \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
                                                                             \
        size_t last = arr->size - 1;                                         \
        if (out_value)                                                       \
            *out_value = arr->data[index];                                   \
                                                                             \
        if (index != last)                                                   \
            arr->data[index] = arr->data[last];                              \
                                                                             \
        arr->size--;                                                         \
                                                                             \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
                                                                             \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
                                                                             \
        return 0;                                                            \
    }

#define DYNAMIC_ARRAY_IMPLEMENT_STATIC(Name, Type)                           \
    typedef struct {                                                         \
        Type *data;                                                          \
        size_t size;                                                         \
        size_t reserve;                                                      \
    } Name;                                                                  \
    Name Name##_new(void) {                                                  \
        return (Name){.data = NULL, .size = 0, .reserve = 0};                \
    }                                                                        \
                                                                             \
    int Name##_reserve(Name *arr, size_t capacity) {                         \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (capacity <= arr->reserve)                                        \
            return 0;                                                        \
        if (capacity > SIZE_MAX / sizeof(Type)) {                            \
            return -1;                                                       \
        }                                                                    \
        void *tmp = realloc(arr->data, capacity * sizeof(Type));             \
        if (!tmp) {                                                          \
            return -1;                                                       \
        }                                                                    \
        arr->data = (Type *)tmp;                                             \
        arr->reserve = capacity;                                             \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_push(Name *arr, Type value) {                                 \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (arr->size == arr->reserve) {                                     \
            size_t capacity = arr->reserve ? arr->reserve : 1;               \
            if (arr->reserve) {                                              \
                if (arr->reserve > SIZE_MAX / 2) {                           \
                    return -1;                                               \
                }                                                            \
                capacity = arr->reserve * 2;                                 \
            }                                                                \
            if (Name##_reserve(arr, capacity) != 0)                          \
                return -1;                                                   \
        }                                                                    \
        arr->data[arr->size++] = value;                                      \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_pop(Name *arr, Type *out_value) {                             \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (arr->size == 0) {                                                \
            return -1;                                                       \
        }                                                                    \
        Type value = arr->data[--arr->size];                                 \
        if (out_value)                                                       \
            *out_value = value;                                              \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_get(const Name *arr, size_t index, Type *out_value) {         \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (!out_value) {                                                    \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        *out_value = arr->data[index];                                       \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_set(Name *arr, size_t index, Type value) {                    \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_insert(Name *arr, size_t index, Type value) {                 \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index > arr->size) {                                             \
            return -1;                                                       \
        }                                                                    \
        if (Name##_push(arr, value) != 0)                                    \
            return -1;                                                       \
        memmove(&arr->data[index + 1], &arr->data[index],                    \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_remove(Name *arr, size_t index, Type *out_value) {            \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
        if (out_value)                                                       \
            *out_value = arr->data[index];                                   \
        memmove(&arr->data[index], &arr->data[index + 1],                    \
                (arr->size - index - 1) * sizeof(Type));                     \
        arr->size--;                                                         \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    void Name##_clear(Name *arr) {                                           \
        if (!arr) {                                                          \
            return;                                                          \
        }                                                                    \
        arr->size = 0;                                                       \
    }                                                                        \
                                                                             \
    void Name##_free(Name *arr) {                                            \
        if (!arr) {                                                          \
            return;                                                          \
        }                                                                    \
        free(arr->data);                                                     \
        *arr = Name##_new();                                                 \
    }                                                                        \
    int Name##_insert_unordered(Name *arr, size_t index, Type value) {       \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index > arr->size) {                                             \
            return -1;                                                       \
        }                                                                    \
                                                                             \
        size_t old_size = arr->size;                                         \
        if (Name##_push(arr, value) != 0)                                    \
            return -1;                                                       \
                                                                             \
        if (index < old_size)                                                \
            arr->data[old_size] = arr->data[index];                          \
                                                                             \
        arr->data[index] = value;                                            \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    int Name##_remove_unordered(Name *arr, size_t index, Type *out_value) {  \
        if (!arr) {                                                          \
            return -1;                                                       \
        }                                                                    \
        if (index >= arr->size) {                                            \
            return -1;                                                       \
        }                                                                    \
                                                                             \
        size_t last = arr->size - 1;                                         \
        if (out_value)                                                       \
            *out_value = arr->data[index];                                   \
                                                                             \
        if (index != last)                                                   \
            arr->data[index] = arr->data[last];                              \
                                                                             \
        arr->size--;                                                         \
                                                                             \
        if (arr->reserve > 1 && arr->size <= arr->reserve / 4) {             \
            size_t capacity = arr->reserve / 2;                              \
            if (capacity < 1)                                                \
                capacity = 1;                                                \
                                                                             \
            void *tmp = realloc(arr->data, capacity * sizeof(Type));         \
            if (tmp) {                                                       \
                arr->data = (Type *)tmp;                                     \
                arr->reserve = capacity;                                     \
            }                                                                \
        }                                                                    \
                                                                             \
        return 0;                                                            \
    }

#endif /* DYNAMICARRAYDEFS_H */
