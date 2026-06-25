#include "print_help.h"

#include <stdio.h>

void print_help() {
    printf("Usage: speedtest-c [options]\n");
    printf("Options:\n");
    printf("  -h,\t\t\tPrint this help message\n");
    printf("  -l,\t\t\tShow location\n");
    printf("  -s [arg],\t\t\t Fetch a specific server\n");
    printf("  -b,\t\t\tShow best server\n");
    printf("  -t,\t\t\tShow test results\n");
    printf("  -v,\t\t\tVerbose, display everything\n");
}
