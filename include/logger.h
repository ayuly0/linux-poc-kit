#ifndef BASE_LOGGER_H
#define BASE_LOGGER_H

#include <chrono>
#include <format>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
#include <execinfo.h>
#include <cctype>
#include <cstring>

namespace Base
{
    enum class LogLevel : int
    {
        DEBUG    = 0,
        INFO     = 1,
        SUCCESS  = 2,
        WARN     = 3,
        ERR      = 4,
        CRITICAL = 5,
        NONE     = 6
    };

#ifdef NDEBUG
    static constexpr LogLevel CURRENT_LOG_LEVEL = LogLevel::INFO;
#else
    static constexpr LogLevel CURRENT_LOG_LEVEL = LogLevel::DEBUG;
#endif

    namespace Logger
    {
        namespace color
        {
            using namespace std::string_view_literals;

            constexpr auto RESET = "\033[0m"sv;
            constexpr auto BOLD  = "\033[1m"sv;
            constexpr auto DIM   = "\033[2m"sv;
            constexpr auto GREY  = "\033[90m"sv;

            constexpr auto YELLOW     = "\033[38;5;180m"sv;          // Muted Sand
            constexpr auto GREEN      = "\033[38;5;108m"sv;          // Sage
            constexpr auto BLUE       = "\033[38;5;103m"sv;          // Steel Blue
            constexpr auto CYAN       = "\033[38;5;109m"sv;          // Grey-Cyan
            constexpr auto PURPLE     = "\033[38;5;146m"sv;          // Dusty Lavender
            constexpr auto ORANGE     = "\033[38;5;173m"sv;          // Muted Clay
            constexpr auto DARK_GREEN = "\033[38;5;65m"sv;           // Moss
            constexpr auto BRIGHT_RED = "\033[38;5;131m"sv;          // Muted Rose
            constexpr auto BG_RED     = "\033[48;5;236;38;5;210m"sv; // Darker background with soft red text

            // UI Elements
            constexpr auto SEP = "\033[2m\033[90m │ \033[0m"sv; // Dim Grey Pipe
        } // namespace color

        inline std::string timestamp()
        {
            auto now = std::chrono::floor<std::chrono::seconds>( std::chrono::system_clock::now() );
            return std::format( "{:%H:%M:%S}", now );
        }

        inline std::string_view getLevelStr( LogLevel level )
        {
            switch ( level )
            {
            case LogLevel::DEBUG   : return "DEBUG";
            case LogLevel::INFO    : return "INFO ";
            case LogLevel::SUCCESS : return "OK   ";
            case LogLevel::WARN    : return "WARN ";
            case LogLevel::ERR     : return "ERROR";
            case LogLevel::CRITICAL: return "FATAL";
            default                : return "LOG  ";
            }
        }

        inline std::string_view getLevelColor( LogLevel level )
        {
            switch ( level )
            {
            case LogLevel::DEBUG   : return color::PURPLE;
            case LogLevel::INFO    : return color::BLUE;
            case LogLevel::SUCCESS : return color::GREEN;
            case LogLevel::WARN    : return color::YELLOW;
            case LogLevel::ERR     : return color::BRIGHT_RED;
            case LogLevel::CRITICAL: return color::BOLD;
            default                : return color::RESET;
            }
        }

        inline void internal_log( LogLevel level, std::string_view component, std::string_view message )
        {
            if ( level < CURRENT_LOG_LEVEL )
            {
                return;
            }

            // 1. Format Component (Strict 10-char Gutter)
            std::string comp = std::string( component );
            for ( auto &c : comp )
            {
                c = ( char )std::toupper( ( unsigned char )c );
            }
            if ( comp.length() > 10 )
            {
                comp = comp.substr( 0, 10 );
            }
            else
            {
                comp.append( 10 - comp.length(), ' ' );
            }

            // 2. Assemble Tactical HUD
            std::cout << color::GREY << timestamp() << color::SEP;

            if ( level == LogLevel::CRITICAL )
            {
                std::cout << color::BG_RED << color::BOLD << getLevelStr( level ) << color::RESET << color::SEP;
            }
            else
            {
                std::cout << color::BOLD << getLevelColor( level ) << getLevelStr( level ) << color::RESET
                          << color::SEP;
            }

            std::cout << color::BOLD << comp << color::SEP << message << "\n";
        }

        template <typename... Args> void debug( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::DEBUG, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        template <typename... Args> void info( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::INFO, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        template <typename... Args> void success( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::SUCCESS, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        template <typename... Args> void warn( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::WARN, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        template <typename... Args> void error( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::ERR, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        template <typename... Args> void critical( std::string_view comp, std::string_view fmt, Args &&...args )
        {
            internal_log( LogLevel::CRITICAL, comp, std::vformat( fmt, std::make_format_args( args... ) ) );
        }

        // Overloads for no arguments
        inline void debug( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::DEBUG, comp, msg );
        }
        inline void info( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::INFO, comp, msg );
        }
        inline void success( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::SUCCESS, comp, msg );
        }
        inline void warn( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::WARN, comp, msg );
        }
        inline void error( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::ERR, comp, msg );
        }
        inline void critical( std::string_view comp, std::string_view msg )
        {
            internal_log( LogLevel::CRITICAL, comp, msg );
        }

        // ─── Research Utilities ───

        inline void hex_dump( std::string_view component, const void *data, size_t size )
        {
            if ( !data || size == 0 )
            {
                return;
            }
            const unsigned char *byte_data = static_cast<const unsigned char *>( data );

            info( component, "Hex Dump of {:p} ({} bytes):", data, size );

            for ( size_t i = 0; i < size; i += 16 )
            {
                std::stringstream ss;
                ss << color::GREY << std::format( "{:08x}", ( uint32_t )i ) << color::RESET << "  ";

                for ( size_t j = 0; j < 16; ++j )
                {
                    if ( i + j < size )
                    {
                        ss << std::format( "{:02x} ", byte_data[ i + j ] );
                    }
                    else
                    {
                        ss << "   ";
                    }
                }

                ss << " ";

                for ( size_t j = 0; j < 16; ++j )
                {
                    if ( i + j < size )
                    {
                        char c = ( char )byte_data[ i + j ];
                        ss << ( std::isprint( ( unsigned char )c ) ? c : '.' );
                    }
                }

                std::cout << color::GREY << timestamp() << color::SEP << color::BOLD << color::PURPLE << "DUMP "
                          << color::RESET << color::SEP << ss.str() << "\n";
            }
        }

        struct RegContext
        {
#if defined( __x86_64__ ) || defined( _M_X64 )
            uint64_t rax, rbx, rcx, rdx, rsi, rdi, rbp, rsp, rip, rflags;
            uint64_t r8, r9, r10, r11, r12, r13, r14, r15;
#else
            uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp, eip, eflags;
#endif
        };

        inline void reg_dump( std::string_view component, const RegContext &ctx )
        {
            info( component, "Register State Dump:" );
            auto print_reg = [ & ]( std::string_view name, uint64_t val ) {
                std::cout << color::GREY << timestamp() << color::SEP << color::BOLD << color::CYAN << "REGS "
                          << color::RESET << color::SEP << color::BOLD << std::format( "{:4}", name ) << color::RESET
                          << ": " << color::YELLOW << std::format( "0x{:016x}", val ) << color::RESET << "\n";
            };

#if defined( __x86_64__ ) || defined( _M_X64 )
            print_reg( "RAX", ctx.rax );
            print_reg( "RBX", ctx.rbx );
            print_reg( "RCX", ctx.rcx );
            print_reg( "RDX", ctx.rdx );
            print_reg( "RSI", ctx.rsi );
            print_reg( "RDI", ctx.rdi );
            print_reg( "R8", ctx.r8 );
            print_reg( "R9", ctx.r9 );
            print_reg( "R10", ctx.r10 );
            print_reg( "R11", ctx.r11 );
            print_reg( "R12", ctx.r12 );
            print_reg( "R13", ctx.r13 );
            print_reg( "R14", ctx.r14 );
            print_reg( "R15", ctx.r15 );
            print_reg( "RIP", ctx.rip );
            print_reg( "RSP", ctx.rsp );
            print_reg( "RBP", ctx.rbp );
            print_reg( "RFL", ctx.rflags );
#else
            print_reg( "EAX", ctx.eax );
            print_reg( "EBX", ctx.ebx );
            print_reg( "ECX", ctx.ecx );
            print_reg( "EDX", ctx.edx );
            print_reg( "ESI", ctx.esi );
            print_reg( "EDI", ctx.edi );
            print_reg( "EIP", ctx.eip );
            print_reg( "ESP", ctx.esp );
            print_reg( "EBP", ctx.ebp );
            print_reg( "EFL", ctx.eflags );
#endif
        }

        // ─── Snapshots ───

        inline void memory_snapshot( std::string_view component, const void *addr, size_t size, std::string_view name )
        {
            if ( !addr || size == 0 )
            {
                return;
            }

            std::cout << color::GREY << timestamp() << color::SEP << color::BOLD << color::YELLOW << "SNAP "
                      << color::RESET << color::SEP << color::BOLD << std::format( "{:10}", component ) << color::RESET
                      << color::SEP << "Snapshot: " << color::BOLD << name << color::RESET << " @ " << addr << " ["
                      << size << " bytes]\n";
            hex_dump( component, addr, size );
        }

        inline void call_snapshot( std::string_view component, size_t depth )
        {
            void *buffer[ 64 ];
            int frames = backtrace( buffer, depth > 64 ? 64 : depth );
            char **symbols = backtrace_symbols( buffer, frames );

            std::cout << color::GREY << timestamp() << color::SEP << color::BOLD << color::ORANGE << "CALLS"
                      << color::RESET << color::SEP << color::BOLD << std::format( "{:10}", component ) << color::RESET
                      << color::SEP << "Backtrace (" << frames << " frames):\n";

            if ( symbols )
            {
                for ( int i = 0; i < frames; i++ )
                {
                    std::cout << color::GREY << timestamp() << color::SEP << "      " << color::DIM << "[" << i << "] "
                              << color::RESET << symbols[ i ] << "\n";
                }
                free( symbols );
            }
            else
            {
                for ( int i = 0; i < frames; i++ )
                {
                    std::cout << color::GREY << timestamp() << color::SEP << "      " << color::DIM << "[" << i << "] "
                              << color::RESET << buffer[ i ] << "\n";
                }
            }
        }

    } // namespace Logger
} // namespace Base

// ─── Fast Macros ───

#define LOG_DEBUG( comp, ... )    Base::Logger::debug( comp, __VA_ARGS__ )
#define LOG_INFO( comp, ... )     Base::Logger::info( comp, __VA_ARGS__ )
#define LOG_SUCCESS( comp, ... )  Base::Logger::success( comp, __VA_ARGS__ )
#define LOG_WARN( comp, ... )     Base::Logger::warn( comp, __VA_ARGS__ )
#define LOG_ERROR( comp, ... )    Base::Logger::error( comp, __VA_ARGS__ )
#define LOG_FATAL( comp, ... )    Base::Logger::critical( comp, __VA_ARGS__ )
#define LOG_DUMP( comp, ptr, sz ) Base::Logger::hex_dump( comp, ptr, sz )
#define LOG_REGS( comp, ctx )     Base::Logger::reg_dump( comp, ctx )

#define LOG_MEM( comp, addr, sz, name ) Base::Logger::memory_snapshot( comp, addr, sz, name )
#define LOG_CALLS( comp, depth )        Base::Logger::call_snapshot( comp, depth )

#endif
