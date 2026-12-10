#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Product *find_product(const char *pid){
	Product *serch = products;
	while(serch != NULL){
		if(strcmp(serch -> id,pid)==0){
			return serch;
		}
		serch = serch -> next;
	}
	return NULL;
}

Product *create_product(const char *pid, const char *name)
{
    	Product *new_product = (Product*)malloc(sizeof(Product));
	if(new_product == NULL){
		fprintf(stderr, "malloc failed\n");
		exit(1);
	}
    	strcpy(new_product -> id, pid);
    	strcpy(new_product -> name, name);
    	new_product -> price = -1;
    	new_product -> head = NULL;
    	new_product -> tail = NULL;
    	if (products == NULL || strcmp(pid, products->id) < 0) {
        	new_product -> next = products;
        	products = new_product;
    	}
	else {
        	Product *cur = products;
        	while (cur -> next != NULL && strcmp(cur -> next -> id, pid) < 0){
            		cur = cur -> next;
		}
        	new_product -> next = cur -> next;
        	cur -> next = new_product;
    	}
    	return new_product;
}

int product_stock(Product *p){
	int total=0;
	Batch *serch = p -> head;
        while(serch != NULL){
		total += serch -> rem;
		serch = serch -> next;
        }
	return total;
}

int product_value(Product *p){
	int total=0;
        Batch *serch = p -> head;
        while(serch != NULL){
                total += serch -> rem * serch -> cost;
                serch = serch -> next;
        }
        return total;

}

void free_products(void){
	Product *p=products;
	while(p!=NULL){
		Product *next = p->next;
		free_batches(p);
		free(p);
		p=next;
	}
	products=NULL;
}
