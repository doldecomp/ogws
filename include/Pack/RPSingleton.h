#ifndef RP_SINGLETON_H
#define RP_SINGLETON_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>

#include <egg/core.h>
#include <egg/prim.h>

/**
 * @brief Accesses a singleton instance by its type name
 */
#ifndef RP_GET_INSTANCE
#define RP_GET_INSTANCE(T) T::GetInstance()
#endif

/**
 * @brief Declarations for a singleton class
 */
#define RP_SINGLETON_DECL(T)                                                   \
public:                                                                        \
    /* Creates the class instance */                                           \
    static void CreateInstance();                                              \
                                                                               \
    /* Destroys the class instance */                                          \
    static void DestroyInstance();                                             \
                                                                               \
    /* Accesses the class instance (RP_GET_INSTANCE(T)) */                     \
    static T* GetInstance() {                                                  \
        return spInstance;                                                     \
    };                                                                         \
                                                                               \
private:                                                                       \
    /* Constructor (must be user-defined) */                                   \
    T();                                                                       \
                                                                               \
    /* Destructor (must be user-defined) */                                    \
    virtual ~T();                                                              \
                                                                               \
private:                                                                       \
    /* Class singleton instance */                                             \
    static T* spInstance;

/**
 * @brief Implementation for a singleton class
 */
#define RP_SINGLETON_IMPL(T)                                                   \
    /* Class singleton instance */                                             \
    T* T::spInstance = NULL;                                                   \
                                                                               \
    /* Creates the class instance */                                           \
    void T::CreateInstance() {                                                 \
        RP_ASSERT(spInstance == NULL);                                           \
        spInstance = new T();                                                  \
        RP_ASSERT(spInstance != NULL);                                           \
    }                                                                          \
                                                                               \
    /* Destroys the class instance */                                          \
    void T::DestroyInstance() {                                                \
        RP_ASSERT(spInstance != NULL);                                           \
        delete spInstance;                                                     \
        spInstance = NULL;                                                     \
    }

/**
 * @brief Declarations for a singleton class contained within a heap
 */
#define RP_SINGLETON_DECL_EX(T)                                                \
public:                                                                        \
    /* Creates the class instance from the specified heap (not NULL) */        \
    static T* CreateInstance(EGG::Heap* pHeap);                                \
                                                                               \
    /* Destroys the class instance */                                          \
    static void DestroyInstance();                                             \
                                                                               \
    /* Accesses the class instance (RP_GET_INSTANCE(T)) */                     \
    static T* GetInstance() {                                                  \
        return spInstance;                                                     \
    }                                                                          \
                                                                               \
private:                                                                       \
    /* Constructor (must be user-defined) */                                   \
    T(EGG::Heap* pHeap);                                                       \
                                                                               \
    /* Destructor (must be user-defined) */                                    \
    virtual ~T();                                                              \
                                                                               \
private:                                                                       \
    /* Heap in which this object was allocated */                              \
    EGG::Heap* mpParentHeap;                                                   \
                                                                               \
private:                                                                       \
    /* Class singleton instance */                                             \
    static T* spInstance;

/**
 * @brief Implementation for a singleton class contained within a heap
 */
#define RP_SINGLETON_IMPL_EX(T)                                                \
    /* Class singleton instance */                                             \
    T* T::spInstance = NULL;                                                   \
                                                                               \
    /* Creates the class instance from the specified heap (not NULL) */        \
    T* T::CreateInstance(EGG::Heap* pHeap) {                                   \
        RP_ASSERT(spInstance == NULL);                                           \
        RP_ASSERT(pHeap != NULL);                                                \
                                                                               \
        if (spInstance == NULL) {                                              \
            spInstance = new (pHeap) T(pHeap);                                 \
            return spInstance;                                                 \
        }                                                                      \
                                                                               \
        return NULL;                                                           \
    }                                                                          \
                                                                               \
    /* Destroys the class instance */                                          \
    void T::DestroyInstance() {                                                \
        RP_ASSERT(spInstance != NULL);                                           \
        delete spInstance;                                                     \
        spInstance = NULL;                                                     \
    }

#endif
