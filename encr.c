#include <stdio.h>

int main() {
	FILE *fr, *fw;
	int c;

	fw = fopen("1.txt", "r+");
	fr = fopen("1.txt", "r");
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
