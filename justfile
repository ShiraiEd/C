# Passa os argumentos da receita como $1, $2... para o sh,
# sem reinterpretar as barras invertidas (\n, \t) do texto.
set positional-arguments

build projeto:
    mkdir -p builds
    gcc -Wall -Wextra -Werror -o builds/{{projeto}} {{projeto}}/main.c

run projeto *args: (build projeto)
    # shift: descarta $1 (o nome do projeto), sobrando so os args do programa.
    # "$@": repassa cada argumento separado e intacto (mantem flags e \n).
    # @: impede o just de imprimir a linha do comando antes de rodar.
    @shift; ./builds/{{projeto}} "$@"
