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

## Progresso

Passo 1 da ordem recomendada (`cat` / `ls` / `wc`, mais o `echo`): concluído em 2026-12-29.

| Projeto | Estado | Usou | Falta (opcional) |
|---|---|---|---|
| **`echo`** (`/echo`) | feito: `-n`, `-g` (repete a 1ª letra), escapes `\n` `\t` `\\` | `argv`, `strcmp`, `printf`/`putchar`, leitura caractere a caractere | extrair função de escape, renomear variáveis de uma letra |
| **`cat`** (`/cat`) | feito: arquivos e stdin, erros `cat: nome: motivo`, código de saída | `open`/`read`/`write`/`close`, `errno`, `EINTR`, `strerror`, loop de *short write* | usar `-` como stdin, buffer maior (64 KB) |
| **`wc`** (`/wc`) | feito: linhas, palavras, bytes, stdin, linha de `total` | `read` em blocos, `isspace`, estado `is_word` entre blocos, parâmetros de saída por ponteiro | flags `-l`, `-w`, `-c`, formato de colunas igual ao do sistema |
| **`ls`** (`/ls`) | feito: vários diretórios, ordenado, sem ocultos, arquivo como argumento | `opendir`/`readdir`/`closedir`, `qsort`, vetor dinâmico (`malloc`/`realloc`/`strdup`/`free`) | `-a`, `-1`, `-l` (`stat`), colunas pela largura do terminal |

Como rodar (a partir da raiz): `just run <projeto> <args>`, por exemplo `just run echo -n 'oi\nmundo'`.

### O que ficou aprendido

- **Syscalls:** `read` devolve `0` no EOF e `-1` em erro; `read` e `write` podem transferir **menos** bytes que o pedido, então precisam de loop; o stdin é o descritor `0`.
- **Erros:** conferir o retorno primeiro, e só então o `errno`; `EINTR` pede nova tentativa (`continue`); continuar para o próximo arquivo depois de uma falha e devolver código de saída 1 no fim.
- **Shell vs programa:** o `\n` é tratado pelo `echo` embutido do zsh, não pelo `/bin/echo`; o `just` roda a receita num `sh` novo que consome a `\` (por isso `set positional-arguments` e `"$@"`).
- **Buffer:** um bloco de leitura não deve acumular; estado entre blocos (como `is_word`) fica fora do loop.
- **Ponteiros:** `buffer + usado` aponta para o primeiro byte não escrito; o `qsort` entrega ponteiros para os elementos (`*(const char * const *)a`); `const char *` (dado fixo) é diferente de `char * const` (ponteiro fixo).
- **Memória dinâmica:** `realloc` recebe o **tamanho total em bytes** e o resultado vai para uma variável temporária; o `d_name` do `readdir` pertence ao `DIR`, então é preciso `strdup`; libera-se cada string, depois o vetor; struct na pilha, devolvida por valor.
- **Testar:** comparar com o programa real (`cmp`, `diff`, `LC_ALL=C`), casos de borda (vazio, inexistente, diretório, stdin, arquivo maior que o buffer, binário) e vazamentos com `leaks`.

### Próximos passos

1. Commitar `ls/` e `wc/` e decidir o destino de `testdir/` e do arquivo `ls/]` (cópia antiga do `ls`).
2. Rodar tudo no Linux com `strace -c` e `-fsanitize=address,undefined` (o `dtruss` não funciona com o SIP ativo; no Mac, `leaks` cobre vazamentos).
3. `grep` simples (leitura por linhas, onde um buffer interno persistente faz sentido).
4. Shell (`fork`, `execvp`, `waitpid`, `pipe`, `dup2`); depois, como projeto extra no Linux, um `strace` próprio com `ptrace`.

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
