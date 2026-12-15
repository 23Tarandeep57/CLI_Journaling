1 - jrnl -> date, time, title, mood, body ...
2 - Encryption
3 - compression
4 - for opening a journal we use the decryption key

## 
For now my plan for compression is using huffman tree, I can store the encoding in the compressed file itself. Structure will be of the following form:
1. Firstly 4 btyes - Number of bytes encoding is taking.
2. we can consider bytes are as pairs - each pair will contain character and corresponding encoding of it. 
3. Then our compressed journal.

##
Huffman encoding is done. ^_^ can't lie I had to take lot of implementation references from geeksforgeeks. although code was in C++ on site, simply writing it in C gave me issues too. cuz me dumb.

## Huffman Usage
```
int freqs[128] = {0};
freqs['a'] = 5;
freqs['b'] = 9;
freqs['c'] = 12;
int len = 3; // number of non-zero frequencies

char** codes = huffman_code(freqs, len);
for (int i = 0; i < 128; i++) {
	if (codes[i] != NULL) printf("%c : %s\n", i, codes[i]);
	free(codes[i]);
}
free(codes);
```
