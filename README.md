# Linux PoC Research Starter

**FOR AUTHORIZED SECURITY RESEARCH ONLY.**

A minimalist C++/ASM framework for rapid multi-architecture Linux PoC development with folder-isolated payload targets.

## Payload Targets
Projects are isolated by folder to prevent logic leakage between delivery formats:
- **`src/elf/`**: Standalone research executable (ELF binary).
- **`src/so/`**: Payload Shared Object (using `__attribute__((constructor))` for autoload logic).
- **`src/loader/`**: Minimal `dlopen` utility to test shared object payloads.
- **`src/common/`**: Shared utilities (process research, memory management).

## Logging / Stack / Memory
- `LOG_MEM(comp, addr, sz, name)`: Memory region hex dump with boxed header.
- `LOG_CALLS(comp, depth)`: Captures return address backtrace (via `execinfo.h`).
- `LOG_REGS(comp, ctx)`: Serialized CPU register state dump (supports x86_64 and i386).
- `LOG_DUMP(comp, ptr, sz)`: Multi-line hex dump with ASCII representation.

## Utilities / Types
- `u8`, `u16`, `u32`, `u64`: Shorthand technical types (within `Base::Utils`).
- `addr_t`, `ptr_t`, `byte_t`: Technical aliases for pointers and bytes.
- `SafeFd`: RAII management for file descriptors.
- `MEM_READ` / `MEM_WRITE`: Macros for direct memory access.
- `M_ALLOC` / `M_FREE`: Virtual memory allocation shortcuts (`mmap` based).

## Build System

| Task | Command | Optional Flags |
| :--- | :--- | :--- |
| **Build** | `make build` | `PROJECT_TYPE=EXE\|SO\|LOADER NAME=poc ARCH=x64\|x86 CONFIG=Debug\|Release` |
| **Run** | `make run-elf` | `ARCH=x64 CONFIG=Debug NAME=poc` |
| **Run Loader** | `make run-loader` | `ARCH=x64 CONFIG=Debug NAME=poc` |
| **Clean** | `make clean` | — |

*Note: Ninja generator is used to provide `compile_commands.json` in the root for LSP synchronization. Ensure `nasm` and `g++-multilib` (for x86) are installed.*
