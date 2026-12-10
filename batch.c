#include "store.h"
#include <stdio.h>
#include <stdlib.h>

void append_batch(Product *p,int qty,int cost){
	Batch *new_batch = (Batch*)malloc(sizeof(Batch));
	if(new_batch == NULL){
		fprintf(stderr, "malloc failed\n");
		exit(1);
	}
	new_batch->id = next_batch_id++;
	new_batch->rem = qty;
	new_batch->cost = cost;
	new_batch->next = NULL;
	if(p->head==NULL){
		p->head = new_batch;
		p->tail = new_batch;
	}
	else{
		p->tail->next = new_batch;
		p->tail = new_batch;
	}
}

int take_fifo(Product *p,int qty){
	int cost=0;
	while(qty>0 && p->head !=NULL){
		int take = p->head->rem;
		if(take>qty){
			take = qty;
		}
		cost += take * p->head->cost;
		p ->head ->rem -=take;
		qty-=take;
		if(p->head->rem==0){
			Batch *tmp= p->head;
			p->head= tmp->next;
			if(p->head==NULL){
				p->tail=NULL;
			}
			free(tmp);
		}
	}
	return cost;
}

void free_batches(Product *p){
	Batch *clear,*next;
	clear = p->head;
	while(clear!=NULL){
		next =clear->next;
		free(clear);
		clear=next;
	}
	p->head=NULL;
	p->tail=NULL;
}
