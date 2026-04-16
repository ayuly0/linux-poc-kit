#include "base_utils.h"
#include <iostream>

using namespace Base::Utils;

// Linux Shared Object Initialization
// Similar to DllMain DLL_PROCESS_ATTACH
__attribute__( ( constructor ) ) void so_init()
{
    LOG_SUCCESS( "SO-MAIN", "PoC Shared Object Loaded" );
}

// Optional: Initialization logic that runs when the library is unloaded
__attribute__( ( destructor ) ) void so_fini()
{
    LOG_INFO( "SO-MAIN", "PoC Shared Object Unloaded" );
}
