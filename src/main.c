#include "../include/jrnl.h"

typedef int (*command_handler)(const char *arg);

typedef struct command {
    const char *name;
    const char *arg;
    const char *describe;
    command_handler run;
} command;

static int cmd_new(const char* arg) {
    (void)arg;
    return new_entry();
}

static int cmd_list(const char* arg) {
    (void)arg;
    return list_all_entries();
}

static int cmd_read(const char* arg) {
    return read_entry(arg);
}

static const command commands[] = {
    {"new", NULL, "Create a journal entry", cmd_new},
    {"list",NULL, "List journal entries", cmd_list},
    {"read","<name>", "Read a journal entry(upcoming)", cmd_read},
    {"edit","<id>", "Modify a journal entry(upcoming)", NULL},
    {"delete","<id>", "Delete a journal entry(upcoming)", NULL},
    {"search", "<word>", "Search journal contents(upcoming)", NULL},
};

static const size_t cmd_cnt = sizeof commands / sizeof commands[0];

static void print_help(FILE *out) {
    fprintf(out, "Usage: jrnl <command> [argument]\n\nCommands:\n");

    for (size_t i = 0; i < cmd_cnt; ++i) {
        const command *cmd = &commands[i];
        fprintf(out, "  %-8s %-9s %s\n", cmd->name,
                cmd->arg ? cmd->arg: "", cmd->describe);
    }

    fprintf(out, "  %-8s %-9s %s\n", "help", "", "Show this help");
}

static const command *find_command(const char *name) {
    for (size_t i = 0; i < cmd_cnt; ++i) {
        if (strcmp(name, commands[i].name) == 0)
            return &commands[i];
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        print_help(stdout);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "help") == 0 ||
        strcmp(argv[1], "--help") == 0 ||
        strcmp(argv[1], "-h") == 0) {
        print_help(stdout);
        return EXIT_SUCCESS;
    }

    const struct command *cmd = find_command(argv[1]);

    if (!cmd) {
        fprintf(stderr, "jrnl: unknown command '%s'\n", argv[1]);
        print_help(stderr);
        return EXIT_FAILURE;
    }

    int exp_argc = cmd->arg ? 3 : 2;

    if (argc != exp_argc) {
        fprintf(stderr, "Usage: jrnl %s%s%s\n", cmd->name,
                cmd->arg? " " : "",
                cmd->arg? cmd->arg: "");
        return EXIT_FAILURE;
    }

    if (!cmd->run) {
        fprintf(stderr, "jrnl: '%s' is not implemented yet\n", cmd->name);
        return EXIT_FAILURE;
    }

    /* TODO: initialize XDG paths, configuration and application state. */

    const char *arg = cmd->arg? argv[2] : NULL;
    int result = cmd->run(arg);

    /* TODO: release application state when initialization is added. */

    /* Assumes journal functions return 0 on success. */
    return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
