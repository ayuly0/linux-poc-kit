#include "base_utils.h"
#include <algorithm>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <sstream>

namespace Base::Utils
{
    pid_t GetProcessIdByName( std::string_view name )
    {
        DIR *dir = opendir( "/proc" );
        if ( !dir )
            return -1;

        struct dirent *entry;
        while ( ( entry = readdir( dir ) ) != nullptr )
        {
            if ( entry->d_type != DT_DIR )
                continue;

            std::string pid_str = entry->d_name;
            if ( !std::all_of( pid_str.begin(), pid_str.end(), ::isdigit ) )
                continue;

            std::ifstream comm_file( "/proc/" + pid_str + "/comm" );
            std::string comm;
            if ( std::getline( comm_file, comm ) )
            {
                if ( comm == name )
                {
                    closedir( dir );
                    return std::stoi( pid_str );
                }
            }
        }

        closedir( dir );
        return -1;
    }

    addr_t GetModuleBase( pid_t pid, std::string_view name )
    {
        std::string maps_path = "/proc/" + ( pid == 0 ? "self" : std::to_string( pid ) ) + "/maps";
        std::ifstream maps_file( maps_path );
        std::string line;

        while ( std::getline( maps_file, line ) )
        {
            if ( line.find( name ) != std::string::npos )
            {
                std::stringstream ss( line );
                std::string addr_range;
                ss >> addr_range;
                size_t dash_pos = addr_range.find( '-' );
                if ( dash_pos != std::string::npos )
                {
                    return std::stoull( addr_range.substr( 0, dash_pos ), nullptr, 16 );
                }
            }
        }

        return 0;
    }
} // namespace Base::Utils
