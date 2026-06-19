#if !defined(__NC_RING_H__)
#define __NC_RING_H__

// @defines____________________________________________________________________
#if !defined(NCRING_DEF)
    #if defined(NCRING_STATIC)
        #define NCRING_DEF static
    #else
        #define NCRING_DEF extern
    #endif
#endif

#if !defined(FALSE)
    #define FALSE 0
#endif

#if !defined(TRUE)
    #define TRUE 1
#endif

#if !defined(NULL)
    #define NULL 0
#endif

#if !defined(IN)
    #define IN
#endif

#if !defined(OUT)
    #define OUT
#endif

#if defined(__clang__)
    #define NC_CC_CLANG
#elif defined(__GNUC__)
    #define NC_CC_GNU
#endif

#if defined(__arm__) || defined(__TARGET_ARCH_ARM) || defined(_ARM) || defined(_M_ARM) || defined(_M_ARM64) || defined(__arm) || defined(__aarch64__) || defined(__ARM64__) || defined(__arm64__) || defined(__arm64)
    #if defined(__aarch64__) || defined(_M_ARM64) || defined(__ARM64__) || defined(__arm64__) || defined(__arm64)
        #define NC_CPU_ARM64
        #define NC_CPU_CACHE_LINE_SIZE 64
    #else
        #define NC_CPU_ARM32
        #define NC_CPU_CACHE_LINE_SIZE 32
    #endif
    #if defined(__ARM_ARCH) && __ARM_ARCH > 1
        #define NC_CPU_ARM __ARM_ARCH
    #elif defined(__TARGET_ARCH_ARM) && __TARGET_ARCH_ARM > 1
        #define NC_CPU_ARM __TARGET_ARCH_ARM
    #elif defined(_M_ARM) && _M_ARM > 1
        #define NC_CPU_ARM _M_ARM
    #elif defined(__ARM_ARCH_9__)
        #define NC_CPU_ARM 9
    #elif defined(__ARM64_ARCH_8__) || defined(__ARM_ARCH_8__) || defined(__ARM_ARCH_8A__) || defined(__aarch64__) || defined(__ARMv8__) || defined(__ARMv8_A__) || defined(_M_ARM64) || defined(__CORE_CORTEXAV8__)
        #define NC_CPU_ARM 8
    #elif defined(__ARM_ARCH_7__) || defined(__ARM_ARCH_7A__) || defined(__ARM_ARCH_7R__) || defined(__ARM_ARCH_7M__) || defined(__ARM_ARCH_7S__) || defined(_ARM_ARCH_7) || defined(__CORE_CORTEXA__)
        #define NC_CPU_ARM 7
    #elif defined(__ARM_ARCH_6__) || defined(__ARM_ARCH_6J__) || defined(__ARM_ARCH_6T2__) || defined(__ARM_ARCH_6Z__) || defined(__ARM_ARCH_6K__) || defined(__ARM_ARCH_6ZK__) || defined(__ARM_ARCH_6M__)
        #define NC_CPU_ARM 6
    #elif defined(__ARM_ARCH_5__) || defined(__ARM_ARCH_5E__) || defined(__ARM_ARCH_5T__) || defined(__ARM_ARCH_5TE__) || defined(__ARM_ARCH_5TEJ__)
        #define NC_CPU_ARM 5
    #elif defined(__ARM_ARCH_4__) || defined(__ARM_ARCH_4T__)
        #define NC_CPU_ARM 4
    #elif defined(__ARM_ARCH_3__) || defined(__ARM_ARCH_3M__)
        #define NC_CPU_ARM 3
    #elif defined(__ARM_ARCH_2__)
        #define NC_CPU_ARM 2
    #else
        #define NC_CPU_ARM 0
    #endif
    #if NC_CPU_ARM == 9
        #define NC_CPU_ARM_V9
    #elif NC_CPU_ARM == 8
        #define NC_CPU_ARM_V8
    #elif NC_CPU_ARM == 7
        #define NC_CPU_ARM_V7
    #elif NC_CPU_ARM == 6
        #define NC_CPU_ARM_V6
    #elif NC_CPU_ARM == 5
        #define NC_CPU_ARM_V5
    #elif NC_CPU_ARM == 4
        #define NC_CPU_ARM_V4
    #elif NC_CPU_ARM == 3
        #define NC_CPU_ARM_V3
    #elif NC_CPU_ARM == 2
        #define NC_CPU_ARM_V2
    #else
        #error "ARM architecture is unknown or too old"
    #endif
#elif defined(__riscv) || defined(__riscv__)
    #define NC_CPU_RISCV
    #if defined(__riscv64) || (defined(__riscv_xlen) && (__riscv_xlen == 64))
        #define NC_CPU_RISCV_64
        #define NC_CPU_CACHE_LINE_SIZE 64
    #else
        #define NC_CPU_RISCV_32
        #define NC_CPU_CACHE_LINE_SIZE 32
    #endif
#elif defined(__XTENSA__)
    #define NC_CPU_XTENSA
    #define NC_CPU_CACHE_LINE_SIZE 32
#elif defined(__x86_64__) || defined(__x86_64) || defined(__amd64__) || defined(__amd64) || defined(_M_X64) || defined(_M_AMD64)
    #define NC_CPU_X86_64
    #define NC_CPU_CACHE_LINE_SIZE 64
    #define NC_CPU_X86 6
#endif

#if defined(__has_builtin)
    #define IS_BUILTIN(X) __has_builtin(__builtin_##X)
#else
    #define IS_BUILTIN(X) FALSE
#endif
#if IS_BUILTIN(trap)
    #define TRAP() __builtin_trap()
#elif defined(NC_CC_MSVC) && !defined(NC_CC_CLANG)
    #if defined(NC_CPU_X86)
        // #define TRAP() __ud2()
        #define TRAP() __debugbreak()
    #else
        #define TRAP() __fastfail(7)
    #endif
#elif defined(NC_CC_GNU) || defined(NC_CC_CLANG)
    #if defined(NC_CPU_ARM_32)
        #define TRAP() __asm__ __volatile__("udf #0xFE")
    #elif defined(NC_CPU_ARM_64)
        #define TRAP() __asm__ __volatile__("udf #0xFDEE")
    #elif defined(NC_CPU_POWER)
        #define TRAP() __asm__ __volatile__(".word 0x0")
    #elif defined(NC_CPU_MIPS)
        #define TRAP() __asm__ __volatile__(".word 0x3D")
    #elif defined(NC_CPU_RISCV)
        #define TRAP() __asm__ __volatile__("unimp")
    #elif defined(NC_CPU_S390X)
        #define TRAP() __asm__ __volatile__("j 0x2")
    #elif defined(NC_CPU_SPARC)
        #define TRAP() __asm__ __volatile__("illtrap")
    #elif defined(NC_CPU_X86)
        #define TRAP() __asm__ __volatile__("ud2")
    #endif
#else
    #define TRAP()
    STATIC_MSG("TRAP not defined for your machine");
#endif

#define ASSERT_ALWAYS(X) do { if (!(X)) { TRAP(); }} while (FALSE)
#define IS_POW2(X) ((X) != 0 && ((X) & ((X) - 1)) == 0)                         // NOTE(nc): X is ^2 => X should only have a single bit set
#define ASSERT_POW2(X) ASSERT_ALWAYS(IS_POW2(X))

#if !defined(NCRING_NO_STDLIB)
    #include <stdint.h>

    typedef uint8_t  u8;
    typedef uint16_t u16;
    typedef uint32_t u32;
    typedef uint64_t u64;
    typedef int8_t   i8;
    typedef int16_t  i16;
    typedef int32_t  i32;
    typedef int64_t  i64;
    typedef uint32_t b32;
    typedef uint8_t  b8;
    typedef float    f32;
    typedef double   f64;
#else
    typedef unsigned char      u8;
    typedef unsigned short     u16;
    typedef unsigned int       u32;
    typedef unsigned long long u64;
    typedef signed char        i8;
    typedef signed short       i16;
    typedef signed int         i32;
    typedef signed long long   i64;
    typedef u32                b32;
    typedef u8                 b8;
    typedef float              f32;
    typedef double             f64;
#endif

#if (defined(NC_CC_GNU) && __GNUC__ >= 4) || defined(NC_CC_CLANG)
    #define ALIGNAS(X) alignas(X)
#else
    #error "ALIGNAS not defined for compiler"
#endif

#if defined(NC_CPU_X86)
    #if defined(NC_CC_CLANG) || defined(NC_CC_GNU)
        #define CPUPause() asm volatile("pause\n": : :"memory")
    #endif
#elif defined(NC_CPU_ARM) && NC_CPU_ARM >= 6
    #define CPUPause() __asm volatile("yield": : :"memory")
#elif defined(NC_CPU_RISCV)
    #if defined(__riscv_zihintpause)
        #define CPUPause() __asm volatile("pause": : :"memory")
    #else
        #define CPUPause() __asm volatile("": : :"memory")
    #endif
#else
    #define CPUPause() ((void) 0)
#endif

#if !defined(NCRING_MEMCPY)
    #if !defined(NCRING_NO_STDLIB)
        #include <string.h>

        #define NCRING_MEMCPY(X, Y, Z) memcpy(X, Y, Z)
    #else
        static inline void*
        MemCpy(void* _Dst, void const* _Src, u32 Count)
        {
            u8* Dst = (u8*) _Dst;
            u8 const* Src = (u8 const*) _Src;

            while (Count--)
                *Dst++ = *Src++;

            return _Dst;
        }

        #define NCRING_MEMCPY(X, Y, Z) MemCpy(X, Y, Z)
    #endif
#endif

#define nc_ring_write_struct(R, P) nc_ring_write((R), (P), sizeof(*(P)))
#define nc_ring_read_struct(R, P)  nc_ring_read((R), (P), sizeof(*(P)))

// @types______________________________________________________________________
struct nc_ring {
    u8*                                 Base;
    u32                                 Capacity;
    u32                                 Mask;
    ALIGNAS(NC_CPU_CACHE_LINE_SIZE) u32 Write;
    ALIGNAS(NC_CPU_CACHE_LINE_SIZE) u32 Read;
};

// @runtime____________________________________________________________________
#define RingLoadAcq(P)     __atomic_load_n((P), __ATOMIC_ACQUIRE)
#define RingLoadRlx(P)     __atomic_load_n((P), __ATOMIC_RELAXED)
#define RingStoreRel(P, V) __atomic_store_n((P), (V), __ATOMIC_RELEASE)

// @functions__________________________________________________________________
NCRING_DEF nc_ring nc_ring_init(void* Buffer, u32 BufferSize);
NCRING_DEF u32 nc_ring_write(nc_ring* Ring, void const* Src, u32 Size);
NCRING_DEF u32 nc_ring_read(nc_ring* Ring, OUT void* Dst, u32 Size);

#endif // __NC_RING_H__

#if defined(NCRING_IMPLEMENTATION)
    NCRING_DEF nc_ring 
    nc_ring_init(void* Buffer, u32 BufferSize)
    {
        nc_ring Ring = {};

        ASSERT_POW2(BufferSize);

        Ring.Base = (u8*) Buffer;
        Ring.Capacity = BufferSize;
        Ring.Mask = BufferSize - 1;
        Ring.Write = 0;
        Ring.Read = 0;

        return Ring;
    }

    NCRING_DEF u32 
    nc_ring_write(nc_ring* Ring, void const* Src, u32 Size)
    {
        u32 ReadPosition = RingLoadAcq(&Ring->Read);
        u32 WritePosition = RingLoadRlx(&Ring->Write);
        u32 Used = WritePosition - ReadPosition;
        u32 Free = Ring->Capacity - Used;

        if (Size > Free)
            return 0;

        u32 Offset = WritePosition & Ring->Mask;
        u32 First = Ring->Capacity - Offset;

        if (First > Size)
            First = Size;

        NCRING_MEMCPY(
            Ring->Base + Offset,
            Src,
            First
        );

        if (Size > First) {
            NCRING_MEMCPY(
                Ring->Base,
                (u8 const*) Src + First,
                Size - First
            );
        }

        RingStoreRel(&Ring->Write, WritePosition + Size);

        return Size;
    }

    NCRING_DEF u32 
    nc_ring_read(nc_ring* Ring, OUT void* Dst, u32 Size)
    {
        u32 WritePosition = RingLoadAcq(&Ring->Write);
        u32 ReadPosition = RingLoadRlx(&Ring->Read);
        u32 Used = WritePosition - ReadPosition;

        if (Size > Used)
            return 0;

        u32 Offset = ReadPosition & Ring->Mask;
        u32 First = Ring->Capacity - Offset;

        if (First > Size)
            First = Size;

        NCRING_MEMCPY(
            Dst,
            Ring->Base + Offset,
            First
        );

        if (Size > First) {
            NCRING_MEMCPY(
                (u8*) Dst + First,
                Ring->Base,
                Size - First
            );
        }

        RingStoreRel(&Ring->Read, ReadPosition + Size);

        return Size;
    }
#endif // NCRING_IMPLEMENTATION
