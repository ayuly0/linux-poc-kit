#include "base_utils.h"
#include <iostream>

using namespace Base::Utils;

int main( int argc, char **argv )
{
    const char *comp = "CORE";
    LOG_INFO( comp, "PoC Initialized." );

    // TODO: Implement PoC logic here

    std::cout << "\nPress Enter to exit..." << std::endl;
    std::cin.get();

    return 0;
}
