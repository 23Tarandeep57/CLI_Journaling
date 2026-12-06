#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define PATH_DIR "/home/taran/project/journal/"
#define PATH_FILE "/home/taran/project/journal/1.txt"

int main(int argc, char* argv[]) {
	int fd;
	char buffer[32];
	int len;
	time_t now;
	struct tm *ts;
	
	
	fd = open(PATH_DIR, O_TMPFILE | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	if (fd < 0) {
		perror("ERror in file opening\n");
		return -1;
	}

	now = time(NULL);
	ts = localtime(& now);

	char* fields[] = {"day", "date","mood", "title", "body"};
	for (int i = 0; i < 5; i++) {
		memset(&buffer, '\0', sizeof(buffer));
		if (i == 0) {
			len = strlen(fields[0]) + 2 + sizeof(ts->tm_wday);
			strftime (buffer, sizeof(buffer), "day: %a\n", ts);
		}else if (i == 1) {
			len = strlen(fields[1]) + 13 ;
			strftime (buffer, sizeof(buffer), "date: %Y-%m-%d\n", ts);
		}else {
			len = strlen(fields[i]) + 3;
			snprintf(buffer, sizeof(buffer), "%s :\n", fields[i]);
		}
		write(fd, buffer, len);
		for (int j = 0; j < 32; j++) printf("%d ", buffer[j]);
		printf("\n");
	}
	

	int lnk = linkat(fd, "", AT_FDCWD, PATH_FILE, AT_EMPTY_PATH);
	
	if (lnk!=0) {
		perror("Linking error\n");
		close(fd);
		return -1;
	}
	system("nvim ~/project/journal/1.txt");
	return 0;
}
