#include <stdio.h>
#include <string.h>
#include "store.h"

int main(void)
{
    char line[256];

    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t len;

        /* 去掉行尾的換行（含 Windows 的 \r），否則 "QUIT\n" 永遠不等於 "QUIT" */
        len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        if (strcmp(line, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }

        /* Parse command */
        char cmd[64];
        if (sscanf(line, "%63s", cmd) != 1)
            continue;

        if (strcmp(cmd, "IMPORT") == 0) {
            char filename[256];
            if (sscanf(line, "IMPORT %255s", filename) == 1) {
                do_import(filename);
            }
        } else if (strcmp(cmd, "PRICE") == 0) {
            char pid[20];
            int price;
            if (sscanf(line, "PRICE %19s %d", pid, &price) == 2) {
                do_price(pid, price);
            }
        } else if (strcmp(cmd, "QUERY") == 0) {
            char pid[20];
            if (sscanf(line, "QUERY %19s", pid) == 1) {
                do_query(pid);
            }
        } else if (strcmp(cmd, "CART") == 0) {
            char cid[20];
            if (sscanf(line, "CART %19s", cid) == 1) {
                do_cart(cid);
            }
        } else if (strcmp(cmd, "ADD") == 0) {
            char cid[20], pid[20];
            int qty;
            if (sscanf(line, "ADD %19s %19s %d", cid, pid, &qty) == 3) {
                do_add(cid, pid, qty);
            } else {
                printf("ERR ADD_PARSE\n");
            }
        } else if (strcmp(cmd, "CHECKOUT") == 0) {
            char cid[20];
            if (sscanf(line, "CHECKOUT %19s", cid) == 1) {
                do_checkout(cid);
            }
        } else if (strcmp(cmd, "REPORT") == 0) {
            do_report();
        } else if (strcmp(cmd, "SAVE") == 0) {
            char filename[256];
            if (sscanf(line, "SAVE %255s", filename) == 1) {
                do_save(filename);
            }
        } else if (strcmp(cmd, "LOAD") == 0) {
            char filename[256];
            if (sscanf(line, "LOAD %255s", filename) == 1) {
                do_load(filename);
            }
        } else if (strcmp(cmd, "PROMO") == 0) {
            char A[20], B[20];
            int N, P;
            if (sscanf(line, "PROMO %19s %d %19s %d", A, &N, B, &P) == 4) {
                do_promo(A, N, B, P);
            }
        }
    }

    return 0;
}