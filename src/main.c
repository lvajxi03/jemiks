/* Here be dragons */
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

int main(int argc, char **argv)
{
    int opt;
    int verbose = 0;
    const char *config = NULL;

    static const struct option options[] = {
        {"help",    no_argument,       NULL, 'h'},
        {"verbose", no_argument,       NULL, 'v'},
        {"config",  required_argument, NULL, 'c'},
        {"version", no_argument,       NULL, 'V'},
        {NULL,      0,                 NULL,  0 }
    };

    while ((opt = getopt_long(argc, argv, "hvc:V",
                              options, NULL)) != -1) {
        switch (opt) {
        case 'h':
            printf("Usage: %s [OPTIONS]\n", argv[0]);
            printf("  -h, --help         Show help\n");
            printf("  -v, --verbose      Increase verbosity\n");
            printf("  -c, --config FILE  Configuration file\n");
            printf("  -V, --version      Show version\n");
            return EXIT_SUCCESS;

        case 'v':
            verbose++;
            break;

        case 'c':
            config = optarg;
            break;

        case 'V':
            puts("program 0.1.0");
            return EXIT_SUCCESS;

        default:
            return EXIT_FAILURE;
        }
    }

    printf("Verbose: %d\n", verbose);
    printf("Config: %s\n", config ? config : "default");

    return EXIT_SUCCESS;
}
