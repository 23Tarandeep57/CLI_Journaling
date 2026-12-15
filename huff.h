#include <inttypes.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#define public __attribute__((visibility("default")))
#define private static

// node struct,  we need pq struct
// node -> char, freq;
// pq -> elements -> nodes, size, capacity 

typedef struct node {
	char ch;
	int freq;
	struct node *l, *r;
} node;

typedef struct pq {
	node* arr;
	int size;
	int capacity;
} pq;

pq init_pq(int );
void swap(node*, node*);
void heapUp(pq*);
void heapDown(pq*, int);
node pop(pq*);
void push(pq*, node);
int get_size(pq*);
node* get_top(pq*);
void preorder(node*, char**, char*, int, pq*, int*);
char** huffman_code(int*, int);
int write_bin_file(const char*);


