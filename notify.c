#include<stdio.h>
#include<sys/inotify.h>
#include <unistd.h>
	
int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage : %s <DirectoryToWatch>\n", argv[0]);
		return 1;
	}

	char* directory = argv[1];
	int fd = inotify_init();
	if (fd < 0) {
		perror("initialization failed\n");
		close(fd);
		return -1;
	}

	int wd = inotify_add_watch(fd, directory, IN_CLOSE_WRITE | IN_DELETE);
	
	if (wd < 0) {
		perror("waatcher addding error\n");
		close(fd);
		return -1;
	}
	
	printf("Watching Driecctory %s\n", directory);
	char buffer[4096];
	while(1) {
		ssize_t len = read(fd, buffer, sizeof(buffer));
		if (len < 0) {
			perror("Couldn't read data\n");
			return -1;
		}
		for (size_t i =0; i <len;){
			struct inotify_event *event = (struct inotify_event*) &buffer[i];
			printf("%s: %s\n", (IN_CLOSE_WRITE & event->mask) == 0 ? "Deleted" : "Created", event->name);
			i+= sizeof(struct inotify_event) + event->len;
		}  
	}
}
