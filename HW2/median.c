#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{

    char *path;
    int fsize =100;
    if (argc >= 2 && argv[1] != "-") {
        path = argv[1];
    } else {     
        getline(&path, &fsize, stdin);
        path[strlen(path) - 1] = '\0'; // remove the newline character
    }

    FILE *file = fopen(path, "r");
    return 0;
}