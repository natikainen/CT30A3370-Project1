#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>


/* A single stored input line in the linked list. */
typedef struct Node {
    char       *line;
    struct Node *next;
} Node;


/* Allocate a new node holding a copy of 'line' and push it to the front of
 * the list. Prepending each line means the list ends up reversed for free. */
static Node *prepend(Node *head, char *line) {
    Node *n = malloc(sizeof(Node));
    if (!n) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    n->line = strdup(line);
    if (!n->line) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    n->next = head;
    return n;
}


/* Free every node and its duplicated line string. */
static void free_list(Node *head) {
    while (head) {
        Node *tmp = head->next;
        free(head->line);
        free(head);
        head = tmp;
    }
}


int main(int argc, char *argv[]) {
    /* Too many arguments */
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    FILE *in  = stdin;
    FILE *out = stdout;


    /* Open the input file if one was given. */
    if (argc >= 2) {
        in = fopen(argv[1], "r");
        if (!in) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }


    if (argc == 3) {

        /* Reject the case where input and output are the same file: compare
         * the inode and device numbers, which uniquely identify a file even
         * across different path names (e.g. symlinks or "./out" vs "out"). */
        struct stat si, so_stat;
        if (stat(argv[1], &si) == 0) {

            if (stat(argv[2], &so_stat) == 0) {
                if (si.st_ino == so_stat.st_ino && si.st_dev == so_stat.st_dev) {
                    fprintf(stderr, "Input and output file must differ\n");
                    fclose(in);
                    exit(1);
                }
            }
        }

        out = fopen(argv[2], "w");
        if (!out) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(in);
            exit(1);
        }
    }


    /* Read all lines, building the (already reversed) list. */
    Node *head = NULL;
    char  *line = NULL;
    size_t cap  = 0;
    ssize_t len;

    while ((len = getline(&line, &cap, in)) != -1) {
        head = prepend(head, line);
    }
    free(line);


    /* Emit lines in reversed order. */
    for (Node *cur = head; cur; cur = cur->next) {
        fprintf(out, "%s", cur->line);
    }


    free_list(head);
    if (in  != stdin)  fclose(in);
    if (out != stdout) fclose(out);

    return 0;
}
