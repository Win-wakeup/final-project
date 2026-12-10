#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

Cart *find_cart(const char *cid){
    Cart *node = carts;
    while(node != NULL){
        if(strcmp(node->id, cid) == 0){
            return node;
        }
        node = node->next;
    }
    return NULL;
}

Cart *create_cart(const char *cid){
    Cart *new_cart = (Cart *)malloc(sizeof(Cart));
    if(new_cart == NULL){
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    strcpy(new_cart->id, cid);
    new_cart->head = NULL;
    new_cart->next = NULL;
    if(carts == NULL){
        carts = new_cart;
    }
    else{
        Cart *tail = carts;
        while(tail->next != NULL){
            tail = tail->next;
        }
        tail->next = new_cart;
    }
    return new_cart;
}

int cart_add(Cart *c, const char *pid, int qty){
    CartItem *item = c->head;
    CartItem *prev = NULL;
    if(item == NULL){
        CartItem *new_item = (CartItem *)malloc(sizeof(CartItem));
        if(new_item == NULL){
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        strcpy(new_item->id, pid);
        new_item->quantity = qty;
        new_item->next = NULL;
        c->head = new_item;
        return qty;
    }
    while(item != NULL){
        if(strcmp(item->id, pid) == 0){
            item->quantity += qty;
            return item->quantity;
        }
        if(strcmp(item->id,pid) > 0){
            break;
        }
        prev = item;
        item = item->next;
    }
    CartItem *new_item = (CartItem *)malloc(sizeof(CartItem));
    if(new_item == NULL){
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    strcpy(new_item->id, pid);
    new_item->quantity = qty;
    if(prev == NULL){
        new_item->next = c->head;
        c->head = new_item;
        return qty;
    }
    else{
        new_item->next = prev->next;
        prev->next = new_item;
        return qty;
    }
}

int cart_qty(Cart *c, const char *pid){
    CartItem *item = c->head;
    int total=0;
    while(item != NULL){
        if(strcmp(item->id,pid) == 0){
            total += item->quantity;
        }
        item = item->next;
    }
    return total;
}

void cart_close(Cart *c){
    Cart *prev = NULL;
    Cart *curr = carts;
    while(curr != NULL){
        if(curr == c){
            CartItem *item = curr->head;
            while(item != NULL){
                CartItem *temp = item -> next;
                free(item);
                item = temp;
            }
            if(prev == NULL){
                carts = curr->next;
            }
            else{
                prev->next = curr->next;
            }
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    return;
}

void  free_carts(void){
    Cart *prev = NULL;
    Cart *curr = carts;
    while(curr != NULL){
        CartItem *item = curr->head;
        while(item != NULL){
            CartItem *temp = item -> next;
            free(item);
            item = temp;
        }
        prev = curr;
        curr = curr->next;
        free(prev);
    }
    carts = NULL;
    return;
}
