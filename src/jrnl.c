#include "../include/jrnl.h"

int new_entry() {
	int fd;
	char buffer[32];
	int len;
	time_t now;
	struct tm *ts;
	char line[64];
	long off;
	char restxt[256];
	char resjrnl[256];
	char reshuff[256];
	
	fd = open(PATH_DIR, O_TMPFILE | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	if (fd < 0) {
		perror("ERror in file opening\n");
		return -1;
	}

	now = time(NULL);
	ts = localtime(& now);

	char* fields[] = {"title", "day", "date","mood", "body"};
	for (int i = 0; i < 5; i++) {
		memset(&buffer, '\0', sizeof(buffer));
		printf("%s , %d\n", fields[i], strcmp(fields[i], "day"));
		if (strcmp(fields[i], "day") == 0) {
			len = strlen(fields[i]) + 2 + sizeof(ts->tm_wday);
			strftime (buffer, sizeof(buffer), "day: %a\n", ts);
		}else if (strcmp(fields[i], "date") == 0) {
			len = strlen(fields[i]) + 13 ;
			strftime (buffer, sizeof(buffer), "date: %Y-%m-%d\n", ts);
		}else {
			len = strlen(fields[i]) + 3;
			snprintf(buffer, sizeof(buffer), "%s :\n", fields[i]);
		}
		write(fd, buffer, len);
		//for (int j = 0; j < 32; j++) printf("%d ", buffer[j]);
		//printf("\n");
	}
	

	int lnk = linkat(fd, "", AT_FDCWD, PATH_FILE, AT_EMPTY_PATH);
	
	if (lnk!=0) {
		perror("Linking error\n");
		close(fd);
		return -1;
	}
	
	off = strlen("title : ");
	printf("offf : %ld\n", off);
	system("nvim ~/project/journal/1.txt");
	
	close(fd);
	// new saved file and my local fd sync issue happpened
	// So we opened the new modifieed file descriptor
	fd = open(PATH_FILE, O_RDONLY); 

	if (fd < 0) {
		perror("open");
		return 1;
	}

	//printf("offset before: %ld\n", (long)lseek(fd, 0, SEEK_CUR));
	lseek(fd, off, SEEK_SET);
	//printf("offset after: %ld\n", (long)lseek(fd, 0, SEEK_CUR));
	
	ssize_t n = read(fd, line, sizeof(line) - 1);

	if (n < 0) {
		perror("read");
		close(fd);
		return 1;
	}

	line[n] = '\0';
	printf("line - %s\n", line);
	line[strcspn(line, "\n")] = '\0';

	snprintf(restxt, sizeof(restxt),"/home/taran/project/journal/%s.txt", line);
	snprintf(resjrnl, sizeof(resjrnl),"/home/taran/project/journal/%s.jrnl", line);
	snprintf(reshuff, sizeof(reshuff),"/home/taran/project/journal/%s.txt.huff", line);
	if (rename(PATH_FILE, restxt) < 0) {
		perror("rename");
		close(fd);
	}
	close(fd);

	write_bin_file(restxt); // huff huff
	mangle_file(reshuff ,resjrnl, 0);
	system("rm *.txt.huff *.txt");

	return 0;
}

int read_entry(const char* fn) {
	mangle_file(fn, "open_entry.huff.txt", 1);
	read_bin_file("open_entry.huff.txt", "open_entry.txt");
	system("rm open_entry.huff.txt");
	system("nvim open_entry.txt");
	system("rm open_entry.txt");
	return 0;
}

int list_all_entries() {
	regex_t regey;
	struct dirent *de; // pointer for directory entries
	DIR *dr = opendir(PATH_DIR);
	if (dr == NULL) {
		perror("Opendir issue\n");
		return -1;
	}
	
	regcomp(&regey, "\\.jrnl$", REG_EXTENDED | REG_NOSUB);
	while((de = readdir(dr)) != NULL) {
		if (regexec(&regey, de->d_name, 0, NULL, 0) == 0)
			printf("%s\n", de->d_name);
	}
	return 0;
}
/*
int main(int argc, char *argv[]) {
	
	if (argc != 2) {
		printf("usage: %s new|list\n", argv[0]);
		return -1;
	}
	if (strcmp(argv[1], "new") == 0) {
		return new_entry();
	}
	if (strcmp(argv[1], "list") == 0) {
		return list_all_entries();
	}
	return -1;
}*/
