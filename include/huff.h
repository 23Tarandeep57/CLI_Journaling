#include <inttypes.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<errno.h>
#include<limits.h>
#include<fcntl.h>
#include<stdint.h>
#define public __attribute__((visibility("default")))
#define private static

// node struct,  we need pq struct
// node -> char, freq;
// pq -> elements -> nodes, size, capacity 

typedef struct node {
	unsigned char ch;
	int freq;
	struct node *l, *r;
} node;

typedef struct pq {
	node* arr;
	int size;
	int capacity;
} pq;

int write_bin_file(const char*);
int read_bin_file(const char*, const char*);
