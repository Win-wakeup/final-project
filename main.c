#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int main(void){
	char line[256];
	while(fgets(line, sizeof(line), stdin) != NULL){
		char *cmd = strtok(line, " \t\r\n");
		if(cmd == NULL){
			continue;
		}
		if(strcmp(cmd, "QUIT") == 0){
			printf("BYE\n");
			free_all();
			break;
		}
		else if(strcmp(cmd, "IMPORT") == 0){
			char *file = strtok(NULL, " \t\r\n");
			if(file != NULL){
				do_import(file);
			}
		}   
		else if(strcmp(cmd, "PRICE") == 0){
			char *pid = strtok(NULL, " \t\r\n");
			char *price_str = strtok(NULL, " \t\r\n");
			if(pid != NULL && price_str != NULL){
				do_price(pid, atoi(price_str));
			}
		}
		else if(strcmp(cmd, "QUERY") == 0){
			char *pid = strtok(NULL, " \t\r\n");
			if(pid != NULL){
				do_query(pid);
			}
		}
		else if(strcmp(cmd, "CART") == 0){
			char *cid = strtok(NULL, " \t\r\n");
			if(cid != NULL){
				do_cart(cid);
			}
		}
		else if(strcmp(cmd, "ADD") == 0){
			char *cid = strtok(NULL, " \t\r\n");
			char *pid = strtok(NULL, " \t\r\n");
			char *qty_str = strtok(NULL, " \t\r\n");
			if(cid != NULL && pid != NULL && qty_str != NULL){
				do_add(cid, pid, atoi(qty_str));
			}
		}
		else if(strcmp(cmd, "CHECKOUT") == 0){
			char *cid = strtok(NULL, " \t\r\n");
			if(cid != NULL){
				do_checkout(cid);
			}
		}
		else if(strcmp(cmd, "REPORT") == 0){
			do_report();
		}
		else if(strcmp(cmd, "SAVE") == 0){
			char *file = strtok(NULL, " \t\r\n");
			if(file != NULL){
				do_save(file);
			}
		}
		else if(strcmp(cmd, "LOAD") == 0){
			char *file = strtok(NULL, " \t\r\n");
			if(file != NULL){
				do_load(file);
			}
		}
		else if(strcmp(cmd, "PROMO") == 0){
			char *A = strtok(NULL, " \t\r\n");
			char *N_str = strtok(NULL, " \t\r\n");
			char *B = strtok(NULL, " \t\r\n");
			char *P_str = strtok(NULL, " \t\r\n");
			if(A != NULL && N_str != NULL && B != NULL && P_str != NULL){
				do_promo(A, atoi(N_str), B, atoi(P_str));
			}
		}
	}
	return 0;
}