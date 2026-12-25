#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include<fcntl.h>
#include<ctype.h>

int count(int fd, char *path, size_t *t_bytes, size_t *t_words, size_t *t_lines);

int main(int argc, char **argv) {
    int falha = 0;
    size_t t_bytes = 0, t_words = 0 , t_lines = 0;
    if (argc > 1) {
        for (int input = 1; input < argc; input++) {
            int fd = open(argv[input], O_RDONLY);
            if (fd == -1) {
                fprintf(stderr, "wc: %s: %s\n", argv[input], strerror(errno));
                falha =  1;
                continue;
            } 
            if (count(fd, argv[input], &t_bytes, &t_words, &t_lines)) falha = 1;
            close(fd);
        }
        if (argc >2) fprintf(stdout, "      %8zu      %8zu     %8zu  total\n", t_lines, t_words, t_bytes);
    }
    else {
       falha = count(0, "", &t_bytes, &t_words, &t_lines); 
    }
    return falha;
}


int count(int fd, char *path, size_t *t_bytes, size_t *t_words, size_t *t_lines) {
    int err = 0;

    char buff[1024];
    size_t bytes = 0;
    size_t words = 0;
    size_t lines = 0;
    int is_word = 0;
    ssize_t b_read;
    while (b_read = read(fd, buff, sizeof(buff)), b_read != 0) {
        if (b_read == -1) {
            if (errno == EINTR) {
                continue;
            }
            else {
                fprintf(stderr, "wc: %s: %s\n", path[0] ? path : "stdin", strerror(errno));
                err = 1;
                break;
            }
        }
        else {

            for (ssize_t c = 0; c < b_read; c++){
                unsigned char ch = buff[c];
                if (ch == '\n') {
                    lines++;
                    is_word = 0;
                    continue;
                }
                else if (isspace(ch)) {
                   is_word = 0;
                   continue;
                } 
                else {
                    if (is_word == 0) {
                        words ++;
                        is_word = 1;
                        continue;
                    }
                    else continue;
                }
            }
            bytes += b_read;
        }
    }
    if (!err) { 
        fprintf(stdout, "      %8zu      %8zu     %8zu  %s\n", lines, words, bytes, path);
        *t_bytes += bytes;
        *t_lines += lines;
        *t_words += words;
    }
    return err;
}
