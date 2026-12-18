#include "../include/huff.h"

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
	
}
// parent at index  i -> the children are at 2*i+1 and 2*i+2 

node pop(pq* my_pq) {
	if (my_pq->size == 0) {
		printf("Heap is empty!!");
		node nd = {0};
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
		if (depth == 0) curr[depth++] = '0';
		curr[depth] = '\0';
		strcpy(ans[(int)root->ch], curr);
		(*id)++;
		return;
	}

	curr[depth] = '0';
	preorder(root->l, ans, curr, depth+1, my_pq, id);
	curr[depth] = '1';
	preorder(root->r, ans, curr, depth+1, my_pq, id);
}

static void free_tree(node *root) {
	if (root == NULL) return;
	free_tree(root->l);
	free_tree(root->r);
	free(root);
}

static void free_codes(char **codes) {
	if (codes == NULL) return;
	for (int i = 0; i < 256; i++) free(codes[i]);
	free(codes);
}

char** huffman_code(int *freqs, int len) {
	int i;
	node a, nnd;
	pq my_pq = init_pq(len);
	if (len && !my_pq.arr) return NULL;

	for (i = 0; i < 256; i++) {
		if (freqs[i] != 0) {
			a.freq = freqs[i];
			a.ch = (unsigned char)i;
			a.l = NULL;
			a.r = NULL;
			push(&my_pq, a);
		}
	}

	while(get_size(&my_pq) > 1)  {
		node *l = (node*)malloc(sizeof(node));
		node *r = (node*)malloc(sizeof(node));
		if (!l || !r) {
			free(l); free(r);
			goto fail;
		}

		*l = pop(&my_pq);
		*r = pop(&my_pq);
		
		nnd.freq = l->freq + r->freq;
		nnd.ch = (l->ch < r->ch) ? l->ch : r->ch;
		nnd.l = l;
		nnd.r = r;
		push(&my_pq, nnd);
	}

	node* root = get_top(&my_pq);
	
	char** ans = (char**)calloc(256, sizeof(char*));
	if (!ans) goto fail;
	for (i = 0; i < 256; i++) {
		// 2. Allocate each string buffer
		if (freqs[i] == 0) continue;
		ans[i] = (char*)malloc(sizeof(char) * 256);
		if (!ans[i]) { free_codes(ans); goto fail; }
	}

	char curr[256];
	int id = 0;
	preorder(root, ans, curr, 0, &my_pq, &id);
	if (root) { free_tree(root->l); free_tree(root->r); }
	free(my_pq.arr);
	return ans;
fail:
	for (i = 0; i < my_pq.size; i++) {
		free_tree(my_pq.arr[i].l);
		free_tree(my_pq.arr[i].r);
	}
	free(my_pq.arr);
	return NULL;
}

// Just a more robust way than simple write sys call invocation
// in case of interuptions
static int write_all(int fd, const void *buf, size_t len) {
	const unsigned char *p = buf;
	while (len) {
		ssize_t n = write(fd, p, len);
		if (n < 0 && errno == EINTR) continue;
		if (n <= 0) return -1;
		p += n;
		len -= n;
	}
	return 0;
}

int bin_write(char *bin_str, const char* fn, int freqs[], char* chars, int len) {
	size_t off;
	size_t bin_str_len = strlen(bin_str);
	size_t n_bytes = bin_str_len / 8 + (bin_str_len % 8 != 0);
	uint8_t* buff = calloc(n_bytes ? n_bytes : 1, sizeof(uint8_t));
	if (!buff) return -1;

	size_t header_len;
	header_len = 5 * len + 2;

	unsigned char* header;
	header = malloc(header_len);
	if (!header) {
		free(buff);
		return -1;
	}
	// Store integers in little-endian(abitrary choice) byte order
	header[0] = (uint8_t)len;
	header[1] = (uint8_t)(len >> 8);

	off = 2;
	for (size_t i = 0, id = 0; i < 256 && id < (size_t)len; i++) {
		if (freqs[i] != 0) {
			uint32_t freq = (uint32_t)freqs[i];
			header[off] = (unsigned char)chars[id];
			for (int j = 0; j < 4; j++) header[off+1+j] = (uint8_t)(freq >> (8*j));
			id++;
			off += 5;
		}
	}

	for (size_t i = 0; i < bin_str_len; i++) {
		if (bin_str[i]=='1')
			buff[i/8] |= (1 << (7 - (i%8)));
	}
	// CAVEAT I think ending of file may get mangled
	// Decoder must stop after sum(freqs) decoded bytes
	
	int fd = open(fn, O_WRONLY | O_CREAT | O_EXCL, 0600);
	if (fd < 0) {
		perror("compression wopen");
		free(header); free(buff);
		return -1;
    } 
	int res = write_all(fd, header, header_len);
	if (res == 0) res = write_all(fd, buff, n_bytes);
	if (close(fd) < 0) res = -1;
	if (res != 0) unlink(fn);
	free(header);
	free(buff);
	return res;
}

char* bin_str_fn(char** codes, int freqs[], const char* fn) {
	int fd = open(fn, O_RDONLY);
	if (fd < 0 ) {
		perror("File opeing issue during huff coding\n");
		return NULL;
	}
	size_t sz = 1;
	for(int i=0; i < 256; i++) {
		if (!freqs[i]) continue;
		size_t n = strlen(codes[i]);
		if ((size_t)freqs[i] > (SIZE_MAX-sz)/n) { close(fd); return NULL; }
		sz += (size_t)freqs[i] * n;
	}

	char* buff;
	buff = malloc(sz);
	if (!buff) { close(fd); return NULL; }
	unsigned char c;
	size_t off = 0;
	ssize_t nread;
	while((nread = read(fd, &c, 1)) != 0) {
		if (nread < 0 && errno == EINTR) continue;
		if (nread < 0 || !codes[c]) { free(buff); close(fd); return NULL; }
		size_t n = strlen(codes[c]);
		if (n > sz-off-1) { free(buff); close(fd); return NULL; }
		memcpy(buff+off, codes[c], n);
		off += n;
	}
	close(fd);
	if (off != sz-1) { free(buff); return NULL; }
	buff[off] = '\0';
	return buff;
} 

int write_bin_file(const char* fn) {
	int fd;
	int freqs[256];
	int len;
	char** codes;
	char* chars;
	int id= 0;

	for(int i = 0; i < 256; i++) freqs[i] = 0;
	
	fd = open(fn, O_RDONLY);
	if (fd < 0) {
		printf("Compression rdfile open\n");
		return -1;
	}
	unsigned char c;
	int total = 0;
	ssize_t nread;
	while((nread = read(fd, &c, 1)) != 0) {
		if (nread < 0 && errno == EINTR) continue;
		if (nread < 0 || total == INT_MAX) { close(fd); return -1; }
		freqs[c]++;
		total++;
	}
	close(fd);
	
	len= 0;
	for (int i = 0; i < 256; i++) {
		if (freqs[i]!=0) {
			len++;
		}
	} 

	chars = malloc(sizeof(char)*(len ? len : 1));
	if (!chars) return -1;
	for(int i = 0; i < 256 && id < len; i++) {
		if (freqs[i]!=0)  {
			chars[id] = (char)i;
			id++;
		}
	}
	
	codes = huffman_code(freqs, len);
	if (!codes) { free(chars); return -1; }
	
	char* bin_str = bin_str_fn(codes, freqs, fn);
	if (bin_str == NULL) { free_codes(codes); free(chars); return -1; }
	char* out_fn = malloc(strlen(fn) + sizeof(".huff"));
	int res = -1;
	if (out_fn) {
		sprintf(out_fn, "%s.huff", fn);
		res = bin_write(bin_str, out_fn, freqs, chars, len);
	}
	free(out_fn);
	free(bin_str);
	free_codes(codes);
	free(chars);
	return res;
}


/* Decode the existing format: u16 symbol count, (u8 symbol, u32 LE
 * frequency) records, then MSB-first bits Reuse the encoder's exact
 * heap construction and tie behaviour, including the single symbol code */
int read_bin_file(const char *input, const char *output) {
	FILE *in = fopen(input, "rb");
	if (!in) { 
		perror(input); 
		return -1; 
	}

	int freq[256] = {0}, rem[256] = {0};
	char **codes = NULL;
	node *root = NULL;
	int fd = -1, result = -1;
	unsigned char header[2], rec[5];
	uint64_t total = 0, bits = 0;

	if (fread(header, 1, 2, in) != 2) goto invalid;
	unsigned int count = header[0] | ((unsigned int)header[1] << 8);
	if (count > 256) goto invalid; 

	for (unsigned int i = 0; i < count; ++i) {
		if (fread(rec, 1, 5, in) != 5) goto invalid;
		uint32_t n = 0;
		
		for (unsigned int j = 0; j < 4; ++j) 
			n |= (uint32_t)rec[j+1] << (8*j);
		
		if (!n || n > INT32_MAX ) goto invalid;
		total += n;
		if (total > INT32_MAX) goto invalid;
		freq[rec[0]] = rem[rec[0]] = (int)n;
	}

	codes = huffman_code(freq, (int)count);
	if (!codes) goto cleanup;
	root = calloc(1, sizeof(*root));
	if (!root) goto cleanup;

	//Build a decoding trie from the same codes the encoder generates
	for (unsigned int i = 0; i < 256; ++i) {
		if (!freq[i]) continue;
		bits += (uint64_t)freq[i] * strlen(codes[i]);
		node *cur = root;

		for (const char *p = codes[i]; *p; ++p) {
			node **next = (*p == '0') ? &cur->l : &cur->r;
			if (!*next) *next = calloc(1, sizeof(node));
			if (!*next) goto cleanup;
			cur = *next;
		}
		cur->ch = (unsigned char)i;
		cur->freq = freq[i];
	}

	fd = open(output, O_WRONLY | O_CREAT | O_EXCL, 0600);
	if (fd < 0) { 
		perror(output); 
		goto cleanup; 
	}
	
	node *cur = root;
	uint64_t produced = 0;
	unsigned char outbuf[8192];
	size_t used = 0;

	for (uint64_t pos = 0; pos < bits;) {
		int byte = fgetc(in);
		if (byte == EOF) goto invalid;

		for (int shift = 7; shift >= 0; --shift) {
			if (pos == bits) {
				if (byte & ((1u << (shift+1))-1)) goto invalid;
				break;
			}
			pos++;
			cur = (byte & (1u << shift)) ? cur->r : cur->l;
			if (!cur) goto invalid;
			if (!cur->l && !cur->r) {
				if (!cur->freq || rem[cur->ch] <= 0) goto invalid;
				rem[cur->ch]--;
				outbuf[used++] = cur->ch;
				produced++;
				cur = root;
				if (used == sizeof(outbuf)) {
					if (write_all(fd, outbuf, used)) goto cleanup;
					used = 0;
				}
			}
		}
	}
	if (cur != root || produced != total || fgetc(in) != EOF || ferror(in)) goto invalid;
	if (write_all(fd, outbuf, used)!=0) goto cleanup;
	result = 0;
	goto cleanup;
invalid:
	fprintf(stderr, "Invalid or truncated huffman file: %s\n", input);
cleanup:
	if (fd >= 0) {
		close(fd);
		if (result != 0) unlink(output);
	}
	free_tree(root);
	free_codes(codes);
	fclose(in);
	return result;
}
/*
int main(int argc, char *argv[]) {
	if (argc == 2) return write_bin_file(argv[1]) != 0;
	if (argc == 3 && strcmp(argv[1], "-c") == 0)
		return write_bin_file(argv[2]) != 0;
	if (argc == 4 && strcmp(argv[1], "-d") == 0)
		return read_bin_file(argv[2], argv[3]) != 0;
	fprintf(stderr, "Usage: %s [-c] INPUT\n\t%s -d INPUT.huff OUTPUT\n", argv[0], argv[0]);
	return 1;
}*/
