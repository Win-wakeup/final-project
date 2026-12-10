#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Product *products = NULL;
Cart *carts = NULL;
int next_batch_id = 1;
int revenue = 0;
int cogs = 0;
int gift_cost = 0;
Promotion *promo = NULL;

void do_price(const char *pid, int price){
	Product *find=find_product(pid);
	if(find!=NULL){
		find -> price = price;
		printf("OK PRICE %s %d\n",pid,price);
	}
	else{
		printf("ERR NO_PRODUCT\n");
	}
	return;
}

void do_report(void){
	printf("REPORT\n");
	Product *p = products;
	while(p!=NULL){
		if(product_stock(p) > 0){
			printf("  %s stock=%d value=%d\n", p->id, product_stock(p), product_value(p));
		}
		p = p->next;
	}
	printf("REVENUE %d\n", revenue);
	printf("COGS %d\n", cogs);
	printf("GIFTCOST %d\n", gift_cost);
	printf("PROFIT %d\n", revenue-cogs-gift_cost);
}

void do_query(const char *pid){
	Product *find=find_product(pid);
	if(find == NULL){
		printf("ERR NO_PRODUCT\n");
		return;
	}
	if(find->price <0){
		printf("QUERY %s %s price=none stock=%d\n", find->id, find->name, product_stock(find));
	}
	else{
		printf("QUERY %s %s price=%d stock=%d\n", find->id, find->name, find->price, product_stock(find));
	}
	Batch *tmp = find->head;
	while(tmp!=NULL){
		printf("  #%d qty=%d cost=%d\n", tmp->id, tmp->rem, tmp->cost);
		tmp = tmp->next;
	}
	return;
}

void do_import(const char *file){
	FILE *fp = fopen(file, "r");
	if(fp == NULL){
		printf("ERR FILE_OPEN\n");
		return;
	}
	char line[256];
	int count = 0;
	while(fgets(line, sizeof(line), fp) != NULL){
		size_t len = strlen(line);
		while(len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')){
			line[--len] = '\0';
		}
		char *str1 = strstr(line, "###");
		char *str2 = strstr(str1 + 3, "@@@");
		char *str3 = strstr(str2 + 3, "&&&");
		char pid[20];
		char name[36];
		size_t pid_len = (size_t)(str1 - line);
		size_t name_len = (size_t)(str2 - (str1 + 3));
		for(size_t i = 0; i < pid_len; i++){
			pid[i] = line[i];
		}
		pid[pid_len] = '\0';
		for(size_t i = 0; i < name_len; i++){
			name[i] = str1[3 + i];
		}
		name[name_len] = '\0';
		int qty = atoi(str2 + 3);
		int cost = atoi(str3 + 3);
		Product *p = find_product(pid);
		if(p == NULL){
			p = create_product(pid, name);
		}
		append_batch(p, qty, cost);
		count++;
	}
	fclose(fp);
	printf("OK IMPORT %d\n", count);
}

void do_cart(const char *cid){
	(void)cid;
}

void do_add(const char *cid, const char *pid, int qty){
	(void)cid;
	(void)pid;
	(void)qty;
}

void do_checkout(const char *cid){
	(void)cid;
}

void do_promo(const char *A, int N, const char *B, int P){
	(void)A;
	(void)N;
	(void)B;
	(void)P;
}

void do_save(const char *file){
	(void)file;
}

void do_load(const char *file){
	(void)file;
}
