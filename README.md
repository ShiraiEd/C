# Projetos em C para aprender low level

Guia de projetos, recursos e dicas para estudar programação de baixo nível em C.

## Iniciante → intermediário

| Projeto | O que você aprende |
|---|---|
| **Shell** (tipo `sh` simples) | `fork`, `execvp`, `waitpid`, `pipe`, `dup2`, redirecionamento, sinais, parsing |
| **Servidor web (HTTP/1.0)** | `socket`, `bind`, `listen`, `accept`, parsing de request, arquivos estáticos, MIME types |
| **`cat`, `ls`, `grep`, `wc` próprios** | syscalls (`open`, `read`, `write`, `stat`, `opendir`), buffers, flags |
| **malloc próprio** | `sbrk`/`mmap`, free list, alinhamento, fragmentação |
| **Estruturas de dados** (vetor dinâmico, hash table, lista, árvore) | ponteiros, gerenciamento de memória, valgrind/ASan |
| **Editor de texto (kilo)** | terminal raw mode, escape codes, I/O sem biblioteca |

## Intermediário → avançado

| Projeto | O que você aprende |
|---|---|
| **Servidor com `epoll`/`kqueue`** (no Mac, `kqueue`) | I/O não bloqueante, event loop, C10K |
| **Thread pool** | `pthreads`, mutex, condvars, race conditions |
| **Redis clone** (protocolo RESP, KV store) | rede, hash tables, event loop, persistência |
| **Banco de dados key-value / SQLite clone** | B-tree, paginação, I/O em disco, serialização |
| **Interpretador / VM** (Lox, Brainfuck, bytecode) | lexer, parser, AST, GC |
| **Debugger com `ptrace`** | processos, registradores, breakpoints (no Mac é mais restrito) |
| **Container simples** (`namespaces`, `cgroups`) | Linux apenas, precisa de VM ou Docker |
| **Kernel/OS mínimo** | boot, memória, interrupções (com QEMU) |
| **Stack TCP/IP ou DNS client** | protocolos, raw sockets, endianness |

## Ordem recomendada

1. `cat` / `ls` / `wc`: te acostuma com syscalls
2. Shell (com pipes e redirecionamento)
3. Servidor HTTP (iterativo → `fork` → `kqueue`/`epoll`)
4. malloc
5. Redis clone ou KV store
6. Interpretador / VM

## Recursos

- [Build Your Own X](https://github.com/codecrafters-io/build-your-own-x): lista enorme de tutoriais "construa seu próprio X"
- [CodeCrafters](https://codecrafters.io): desafios guiados (Shell, Redis, HTTP server, SQLite, Git)
- [kilo](https://github.com/antirez/kilo) (antirez): editor em ~1000 linhas, com o tutorial "Build Your Own Text Editor"
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/): referência para sockets
- **CS:APP** (Bryant & O'Hallaron): livro + labs (Shell Lab, Malloc Lab, Proxy Lab)
- [OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/) (Operating Systems: Three Easy Pieces): grátis, com projetos
- [Crafting Interpreters](https://craftinginterpreters.com): a segunda parte usa C (clox)
- [xv6](https://pdos.csail.mit.edu/6.S081/) (MIT 6.S081): OS didático pequeno

## Dicas

- Compile sempre com `-Wall -Wextra -fsanitize=address,undefined -g`
- Use `valgrind` (Linux) ou `leaks` (macOS) para achar vazamentos
- Leia as man pages (`man 2 fork`, `man 2 socket`)
- No macOS, algumas coisas diferem do Linux (`epoll` → `kqueue`, `ptrace` restrito). Para kernel, containers e debugger, use uma VM Linux.
