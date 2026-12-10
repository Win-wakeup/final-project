#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int id;
    int rem;
    int cost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char id[20];
    char name[36];
    int price;
    struct Batch *head;
    struct Batch *tail;
    struct Product *next;
} Product;

typedef struct CartItem {
    char id[20];
    int quantity;
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char id[20];
    struct CartItem *head;
    struct Cart *next;
} Cart;

typedef struct Promotion {
    char A[20];
    int N;
    char B[20];
    int P;
    struct Promotion *next;
} Promotion;

extern Product *products;
extern Cart *carts;
extern int next_batch_id;
extern int revenue;
extern int cogs;
extern int gift_cost;
extern Promotion *promo;

Product *find_product(const char *pid);
Product *create_product(const char *pid, const char *name);
int product_stock(Product *p);
int product_value(Product *p);
void free_products(void);

void append_batch(Product *p, int qty, int cost);
int take_fifo(Product *p, int qty);
void free_batches(Product *p);

Cart *find_cart(const char *cid);
Cart *create_cart(const char *cid);
int cart_add(Cart *c, const char *pid, int qty);
int cart_qty(Cart *c, const char *pid);
void cart_close(Cart *c);
void free_carts(void);

void do_import(const char *file);
void do_price(const char *pid, int price);
void do_query(const char *pid);
void do_report(void);
void do_promo(const char *A, int N, const char *B, int P);
void do_cart(const char *cid);
void do_add(const char *cid, const char *pid, int qty);
void do_checkout(const char *cid);
void do_save(const char *file);
void do_load(const char *file);
void free_all(void);

#endif
