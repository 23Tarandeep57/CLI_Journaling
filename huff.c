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


char** huffman_code(int *freqs, int len) {
	int i;
	node a, nnd;
	pq my_pq = init_pq(len);

	for (i = 0; i < 128; i++) {
		if (freqs[i] != 0) {
			a.freq = freqs[i];
			a.ch = (char)i;
			a.l = NULL;
			a.r = NULL;
			push(&my_pq, a);
		}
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
		ans[i] = (char*)malloc(sizeof(char) * 128);
	}

	char curr[128];
	int id = 0;
	preorder(root, ans, curr, 0, &my_pq, &id);
	free(my_pq.arr);
	return ans;
}

int bin_write(char *bin_str, char* fn, int freqs[], char* chars, int len) {
	char* codes_str;
	size_t off;
	size_t bin_str_len = strlen(bin_str);
	int n_bytes = (bin_str_len + 7) / 8;
	uint8_t* buff = calloc(n_bytes, sizeof(uint8_t));
	
	size_t header_len;
	header_len = (sizeof(char) + sizeof(int)) * len + sizeof(int16_t);

	char* header;
	header = malloc(header_len);
	snprintf(header, sizeof(int16_t), "%"PRIu16, (int16_t)len);

	off = sizeof(int16_t);
	for (size_t i = 0, id = 0; i < 128 && id < len; i++) {
		if (freqs[i] != 0) {
			snprintf(header+off, sizeof(int)+sizeof(char),"%c%d" , chars[id], freqs[i]);
			id++;
			off += sizeof(int) + sizeof(char);
		}
	}

	for (int i = 0; i < bin_str_len; i++) {
		if (bin_str[i]=='1')
			buff[i/8] |= (1 << (7 - (i%8)));
	}
	// CAVEAT I think ending of file may get mangled
	
	int fd = open(fn, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0) {
		perror("compression wopen");
		return -1;
    } 
	write(fd, header, header_len);
	write(fd, buff, n_bytes);
	close(fd);
	free(buff);
	return 0;
}

char* bin_str_fn(char** codes, int freqs[], char* fn) {
	int fd = open(fn, O_RDONLY);
	if (fd < 0 ) {
		perror("File opeing issue during huff coding\n");
		return NULL;
	}
	int tot_sz = 0;
	for(int i=0; i < 128; i++) tot_sz += freqs[i];

	char* buff;
	size_t sz = 20*tot_sz * sizeof(char);
	buff = malloc(sz);
	char c;
	int off = 0;
	while(read(fd, &c, 1) == 1) {
		snprintf(buff+off, sz-off, "%c", c);
		off++;
	}
	return buff;
} 

int write_bin_file(char* fn) {
	int fd;
	int freqs[128];
	int len;
	char** codes;
	char* chars;
	int id= 0;

	for(int i = 0; i < 128; i++) freqs[i] = 0;
	
	fd = open(fn, O_RDONLY);
	if (fd < 0) {
		printf("Compression rdfile open\n");
		return -1;
	}
	
	while(read(fd, &c, 1) == 1) {
		freqs[int(c)]++;
	}
	close(fd);
	
	len= 0;
	for (int i = 0; i < 128; i++) {
		if (freqs[i]!=0) {
			len++;
		}
	} 

	chars = malloc(sizeof(char)*len);
	for(int i= 0; i < 128 && id < len; i++) {
		if (freqs[i]!=0)  {
			chars[id] = (char)i;
			id++;
		}
	}

	codes = huffman_code(freqs, len);
	
	char* bin_str = bin_str_fn(codes, freqs, fn);
	if (bin_str == NULL) return -1;
	if (bin_write(bin_str, fn, freqs, chars, len) != 0) return -1;
	return 0;
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		printf("Usage: %s <file_Name>\n", argv[0]);
		return 1;
	}
	
	char* fn;
	fn = argv[1];
	
	if(write_bin_file(fn) != 0) return -1;
	return 0;
}
