#include "huff.h"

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
	if (my_pq->size +1 > my_pq->capacity) {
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
	my_pq->size--;
	heapDown(my_pq, 0);

	return res;
}

int get_size(pq* my_pq) {
	return my_pq->size;
}
node* get_top(pq *my_pq) {
	if (get_size(my_pq)==0) return NULL;
	return &my_pq->arr[0];
} 

// map - {char: freq} -> hash(char) = asccii int value of it 
// arr[i] -> freq of char with ascii value i
// we won't evrything in the arr[] into the pq, only put non zero freq into pq

void preorder(node *root, char** ans, char* curr, int depth, pq* my_pq, int* id) {
	if (root == NULL) return;

	if (root->l == NULL && root->r==NULL) {
		curr[depth] = '\0';
		strcpy(ans[*id], curr);
		printf("%c : %s\n", root->ch, ans[*id]);
		(*id)++;
		return;
	}

	curr[depth] = '0';
	preorder(root->l, ans, curr, depth+1, my_pq, id);
	curr[depth] = '1';
	preorder(root->r, ans, curr, depth+1, my_pq, id);
}


char** huffman_code(int *freqs, char* str, int len) {
	int i;
	node a, nnd;
	pq my_pq = init_pq(len);

	for (i = 0; i < len; i++) {
		a.freq = freqs[i];
		a.ch = str[i];
		a.l = NULL;
		a.r = NULL;
		push(&my_pq, a);
	}

	while(get_size(&my_pq) > 1)  {
		node *l = (node*)malloc(sizeof(node));
		node *r = (node*)malloc(sizeof(node));

		*l = pop(&my_pq);
		*r = pop(&my_pq);
		
		nnd.freq = l->freq + r->freq;
		nnd.ch = (l->ch < r->ch) ? l->ch : r->ch;
		nnd.l = l;
		nnd.r = r;
		push(&my_pq, nnd);
	}

	node* root = get_top(&my_pq);
	
	char** ans = (char**)malloc(sizeof(char*) * len);
	for (i = 0; i < len; i++) {
		// 2. Allocate each string buffer
		ans[i] = (char*)malloc(sizeof(char) * 100);
	}

	char curr[100];
	int id = 0;
	preorder(root, ans, curr, 0, &my_pq, &id);
	free(my_pq.arr);
	return ans;
}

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
	free(p.arr);

	char chars[] = { 'a', 'b', 'c', 'd', 'e', 'f' };
	int freqs[]  = {  5,   9,   12,  13,  16,  45 };
	int len = sizeof(chars) / sizeof(chars[0]);
	
	char** codes;
	codes = huffman_code(freqs, chars, len);
	for (int i = 0; i < len; i++) {
		printf("Code %d: %s\n", i, codes[i]);
		free(codes[i]); 
	}
	free(codes); // free the pointer array
	return 0;
}	
