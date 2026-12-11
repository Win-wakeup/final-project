#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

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
	if(find_cart(cid)==NULL){
		create_cart(cid);
	}
	printf("OK CART %s\n", cid);
}

void do_add(const char *cid, const char *pid, int qty){
	Cart *find = find_cart(cid);
	if(find == NULL){
		printf("ERR NO_CART\n");
		return;
	}
	if(find_product(pid) == NULL){
		printf("ERR NO_PRODUCT\n");
		return;
	}
	int total = cart_add(find, pid, qty);
	printf("OK ADD %s %s %d\n", cid, pid, total);
}

void do_checkout(const char *cid){
	Cart *find = find_cart(cid);
	if(find == NULL){
		printf("ERR NO_CART\n");
		return;
	}
	CartItem *item = find -> head;
	while(item != NULL){
		Product *p = find_product(item->id);
		if(p->price < 0){
			printf("ERR NO_PRICE\n");
			cart_close(find);
			return;
		}
		if(product_stock(p) < item->quantity){
			printf("ERR INSUFFICIENT %s\n", item->id);
			cart_close(find);
			return;
		}
		item = item -> next;
	}
	int total = 0,cost = 0;
	bool promo_applies = false;
	if(promo != NULL && cart_qty(find, promo->A) >= promo->N){
		promo_applies = true;
	}
	printf("RECEIPT %s\n", cid);
	item = find -> head;
	while(item != NULL){
		int percent=100;;
		bool discount =false;
		Product *p = find_product(item->id);
		if(promo_applies && strcmp(item->id, promo -> B) == 0){
			percent = promo->P;
			discount = true;
		}
		int subtotal = (p -> price * item->quantity * percent + 50) / 100;
		cost += take_fifo(p, item->quantity);
		total += subtotal;
		if(discount){
			printf("  %s x%d @%d *%d%% = %d\n", p->id, item->quantity, p->price, percent, subtotal);
		}
		else{
			printf("  %s x%d @%d = %d\n", p->id, item->quantity, p->price, subtotal);
		}
		item = item -> next;
	}
	int gift = 0,gift_spend = 0;
	bool gift_find = false;
	bool gift_give = false;
	char min_id[20];
	int min_profit = INT_MAX;
	gift = total/1000;
	printf("TOTAL %d\n", total);
	printf("COST %d\n", cost);
	if(gift > 0){
		while(gift > 0){
			Product *gift_product = products;
			gift_find = false;
			min_profit = INT_MAX;
			while(gift_product != NULL){
				if(gift_product -> price >=0 && product_stock(gift_product) > 0 && gift_product ->price - gift_product -> head -> cost < min_profit){
					min_profit = gift_product -> price - gift_product -> head -> cost;
					strcpy(min_id, gift_product -> id);
					gift_find = true;
					gift_give = true;
				}
				gift_product = gift_product -> next;
			}
			if(gift_find == false){
				if(gift_give == false){
					printf("GIFT none\n");
				}
				printf("GIFT_SHORT %d\n", gift);
				break;
			}
			int score = take_fifo(find_product(min_id),1);	
			printf("GIFT %s @%d\n", min_id, score);
			gift_spend += score;
			gift--;
		}
	}
	else{
		printf("GIFT none\n");
	}
	printf("PROFIT %d\n", total-cost-gift_spend);
	revenue += total;
	cogs += cost;
	gift_cost += gift_spend;
	cart_close(find);
}

void do_promo(const char *A, int N, const char *B, int P){
	if(promo == NULL){
		promo = (Promotion *)malloc(sizeof(Promotion));
		if(promo == NULL){
			fprintf(stderr, "malloc failed\n");
			exit(1);
		}
	}
	strcpy(promo -> A , A);
	promo -> N = N;
	strcpy(promo -> B , B);
	promo -> P = P;
	printf("OK PROMO\n");
}

void do_save(const char *file){
	FILE *old_file = fopen(file, "w");
	Product *serch = products;
	if(old_file == NULL){
		printf("ERR FILE_OPEN\n");
		return;
	}
	fprintf(old_file, "NEXT_BATCH %d\n", next_batch_id);
	int product_count =0;
	while(serch != NULL){
		product_count++;
		serch = serch -> next;
	}
	fprintf(old_file, "PRODUCTS %d\n", product_count);
	serch = products;
	while(serch != NULL){
		fprintf(old_file , "%s %d\n", serch->id , serch-> price);\
		fprintf(old_file , "%s\n", serch->name);
		serch = serch -> next;
	}
	if(promo == NULL){
		fprintf(old_file, "PROMO 0\n");
	}
	else{
		fprintf(old_file, "PROMO 1\n");
		fprintf(old_file, "%s %d %s %d\n", promo->A, promo->N, promo->B, promo->P);
	}
	fprintf(old_file, "TOTALS %d %d %d\n", revenue, cogs, gift_cost);
	int batch_count = 0;
	serch = products;
	while(serch != NULL){
		Batch *b = serch->head;
		while(b != NULL){
			if(b->rem > 0){
				batch_count++;
			}
			b = b->next;
		}
		serch = serch->next;
	}
	fprintf(old_file, "BATCHES %d\n", batch_count);
	serch = products;
	while(serch != NULL){
		Batch *b = serch->head;
		while(b != NULL){
			if(b->rem > 0){
				fprintf(old_file, "%s %d %d %d\n", serch->id, b->id, b->rem, b->cost);
			}
			b = b->next;
		}
		serch = serch->next;
	}
	fclose(old_file);
	printf("OK SAVE\n");
}
void do_load(const char *file){
	FILE *load_file = fopen(file, "r");
	if(load_file == NULL){
		printf("ERR FILE_OPEN\n");
		return;
	}
	free_products();
	free_carts();
	next_batch_id = 1;
	revenue = 0;
	cogs = 0;
	gift_cost = 0;
	free(promo);
	promo = NULL;
	char line[256];
	int save_next_batch_id;
	fgets(line, sizeof(line), load_file);
	sscanf(line, "NEXT_BATCH %d", &save_next_batch_id);
	
	int product_count=0;
	fgets(line, sizeof(line), load_file);
	sscanf(line, "PRODUCTS %d", &product_count);
	for(int i = 0; i < product_count; i++){
		char pid[20];
		int price = 0;
		fgets(line, sizeof(line), load_file);
		sscanf(line, "%19s %d", pid, &price);
		fgets(line, sizeof(line), load_file);
		size_t len = strlen(line);
		while(len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')){
			line[--len] = '\0';
		}
		Product *p = create_product(pid, line);
		p->price = price;
	}
	
	int promo_flag = 0;
	fgets(line, sizeof(line), load_file);
	sscanf(line, "PROMO %d", &promo_flag);
	if(promo_flag == 1){
		promo = (Promotion *)malloc(sizeof(Promotion));
		if(promo == NULL){
			fprintf(stderr, "malloc failed\n");
			exit(1);
		}
		fgets(line, sizeof(line), load_file);
		sscanf(line, "%19s %d %19s %d", promo->A, &promo->N, promo->B, &promo->P);
	}

	fgets(line, sizeof(line), load_file);
	sscanf(line, "TOTALS %d %d %d", &revenue, &cogs, &gift_cost);
	
	int batch_count = 0;
	fgets(line, sizeof(line), load_file);
	sscanf(line, "BATCHES %d", &batch_count);
	for(int i = 0; i < batch_count; i++){
		char pid[20];
		int batch_id, qty, cost;
		fgets(line, sizeof(line), load_file);
		sscanf(line, "%19s %d %d %d", pid, &batch_id, &qty, &cost);
		Product *p = find_product(pid);
		next_batch_id = batch_id;
		append_batch(p, qty, cost);
	}
	next_batch_id=save_next_batch_id;
	fclose(load_file);
	printf("OK LOAD\n");
}

void free_all(void){
	free_products();
	free_carts();
	free(promo);
	promo = NULL;
}

