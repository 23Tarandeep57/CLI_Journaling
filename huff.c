#include<stdio.h>
#include<stdlib.h>


// node struct,  we need pq struct
// node -> char, freq;
// pq -> elements -> nodes, size, capacity 

typedef struct node {
	char ch;
	int freq;
} node;

typedef struct pq {
	node* arr;
	int size;
	int capacity;
} pq;

pq init_pq(int cap) {
	pq my_pq;
	my_pq.arr = (node*)malloc(sizeof(node) * cap);
	my_pq.size = 0;
	my_pq.capacity = cap;
	return my_pq;
}


void swap(node* nd1, node* nd2) {
	node tmp = *nd1;
	*nd1 = *nd2;
	*nd2 = tmp;
} 

void heapUp(pq* my_pq) {
	int id = my_pq->size-1;

	while(id > 0) {
		if (my_pq->arr[id].freq < my_pq->arr[(id-1)/2].freq) {
			swap(&my_pq->arr[id], &my_pq->arr[(id-1)/2]);
			id = (id-1)/2;
			continue;
		}
		break;
	}
}

void heapDown(pq* my_pq, int id) {
	int smallest = id;
	int left = 2*id+1;
	int right = 2*id+2;

	if (my_pq->size > left && my_pq->arr[left].freq < my_pq->arr[smallest].freq) {
		smallest = left;
	}
	if (my_pq->size > right && my_pq->arr[right].freq < my_pq->arr[smallest].freq) {
		smallest = right;
	}
	if (smallest != id) {
		swap(&my_pq->arr[id], &my_pq->arr[smallest]);
		heapDown(my_pq, smallest);
	}
}

void push(pq* my_pq, node nd) {
	if (my_pq->size + 1 >= my_pq->capacity) {
		printf("heap is full\n");
		return;
	} 

	my_pq->arr[my_pq->size]= nd;
	my_pq->size++;
	heapUp(my_pq);
	printf("Node has been added!!\n");
}
// parent at index  i -> the children are at 2*i+1 and 2*i+2 

node pop(pq* my_pq) {
	if (my_pq->size == 0) {
		printf("Heap is empty!!");
		node nd;
		nd.ch= '\0';
		nd.freq = -1;
		return nd;
	}
	node res = my_pq->arr[0];
//	printf("res-> %d : %c\n", res.freq, res.ch);
	my_pq->arr[0] = my_pq->arr[my_pq->size-1];
	heapDown(my_pq, 0);
	my_pq->size--;

	return res;
}

// map - {char: freq} -> hash(char) = asccii int value of it 
// arr[i] -> freq of char with ascii value i
// we won't evrything in the arr[] into the pq, only put non zero freq into pq

int main() {
	pq p = init_pq(5);
	node a, b, c;
	a.ch = 'a';
	a.freq = 9;
	b.ch = 'b';
	b.freq = 8;
	c.ch = 'c';
	c.freq = 2;
	
	push(&p, a);
	push(&p, b);
	push(&p, c);

	node node = pop(&p);
	printf("%c : %d\n", node.ch, node.freq);
	node = pop(&p);
	printf("%c : %d\n", node.ch, node.freq);
	node = pop(&p);
	printf("%c : %d\n", node.ch, node.freq);
}	
