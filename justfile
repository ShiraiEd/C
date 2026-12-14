build projeto:
    mkdir -p builds
    gcc -Wall -Wextra -Werror -o builds/{{projeto}} {{projeto}}/main.c

run projeto *args: (build projeto)
    ./builds/{{projeto}} {{args}}
