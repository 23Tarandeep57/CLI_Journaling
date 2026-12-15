#include <stdio.h>

int main(int argc, char* argv[]) {
	FILE *fr, *fw;
	int c;
	
	if (argc != 2) {
		printf("usage: %s <file_Name>\n", argv[0]);
		return 1;
	}
	char* fn = argv[1];
	fw = fopen(fn, "r+");
	fr = fopen(fn, "r");
	if (fr == NULL || fw == NULL) {
		printf("Opening Error");
		return -1;
	}
	
	while(1) {
		c=fgetc(fr);
		if (feof(fr) || ferror(fr)) break;
		fputc((c+8)%128, fw);
	}
	fclose(fr);
	fclose(fw);
	printf("Encryption Done!!! \n");
	return 0;
}
