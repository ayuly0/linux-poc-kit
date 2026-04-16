#include "base_utils.h"
#include <dlfcn.h>
#include <iostream>

using namespace Base::Utils;

int main( int argc, char **argv )
{
    if ( argc < 2 )
    {
        LOG_ERROR( "LOADER", "Usage: {} <path_to_so>", argv[ 0 ] );
        return 1;
    }

    const char *so_path = argv[ 1 ];
    LOG_INFO( "LOADER", "Attempting to load: {}", so_path );

    void *handle = dlopen( so_path, RTLD_NOW );
    if ( !handle )
    {
        LOG_FATAL( "LOADER", "Failed to load SO: {}", dlerror() );
        return 1;
    }

    LOG_SUCCESS( "LOADER", "Successfully loaded SO at {:p}", handle );

    // Optional: Keep alive or wait for user input
    LOG_INFO( "LOADER", "Press Enter to unload and exit..." );
    std::cin.get();

    dlclose( handle );
    LOG_INFO( "LOADER", "SO unloaded." );

    return 0;
}
