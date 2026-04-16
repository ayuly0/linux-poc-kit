#ifndef BASE_UTILS_H
#define BASE_UTILS_H

#include "logger.h"
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

namespace Base::Utils
{
    using u8  = uint8_t;
    using u16 = uint16_t;
    using u32 = uint32_t;
    using u64 = uint64_t;

    using i8  = int8_t;
    using i16 = int16_t;
    using i32 = int32_t;
    using i64 = int64_t;

    using f32 = float;
    using f64 = double;

    using addr_t = uintptr_t;
    using ptr_t  = void *;
    using byte_t = unsigned char;

    // RAII for Linux File Descriptors
    struct FdDeleter
    {
        void operator()( int *fd ) const
        {
            if ( fd && *fd != -1 )
            {
                close( *fd );
                delete fd;
            }
        }
    };
    using SafeFd = std::unique_ptr<int, FdDeleter>;

    inline SafeFd MakeSafeFd( int fd )
    {
        return SafeFd( new int( fd ) );
    }

// Memory Access Macros
#define MEM_READ( addr, type )       ( *( type * )( addr ) )
#define MEM_WRITE( addr, type, val ) ( *( type * )( addr ) = ( val ) )

// Memory Allocation Helpers (requires size for munmap)
inline ptr_t M_ALLOC( size_t size )
{
    return mmap( NULL, size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0 );
}

inline void M_FREE( ptr_t ptr, size_t size )
{
    munmap( ptr, size );
}

// Error Checking Macros
#define EXPECT( cond, comp, ... )                                                                                      \
    do                                                                                                                 \
    {                                                                                                                  \
        if ( !( cond ) )                                                                                               \
        {                                                                                                              \
            LOG_FATAL( comp, "Expectation failed: " __VA_ARGS__ );                                                     \
            return;                                                                                                    \
        }                                                                                                              \
    } while ( 0 )

#define CHECK_OS( call, comp )                                                                                         \
    do                                                                                                                 \
    {                                                                                                                  \
        if ( ( call ) == -1 )                                                                                          \
        {                                                                                                              \
            LOG_ERROR( comp, "{} failed with error: {}", #call, strerror( errno ) );                                  \
        }                                                                                                              \
    } while ( 0 )

    // Helpers
    pid_t GetProcessIdByName( std::string_view name );
    addr_t GetModuleBase( pid_t pid, std::string_view name );
} // namespace Base::Utils

#endif
