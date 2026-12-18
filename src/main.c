#include "jrnl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*command_handler)(const char *arg);

struct command {
    const char *name;
    const char *argument;
    const char *description;
    command_handler run;
};

static int cmd_new(const char *arg)
{
    (void)arg;
    return new_entry();
}

static int cmd_list(const char *arg)
{
    (void)arg;
    return list_all_entries();
}

/* Replace NULL handlers with wrappers as journal functions are implemented. */
static const struct command commands[] = {
    {"new",    NULL,   "Create a journal entry",       cmd_new},
    {"list",   NULL,   "List journal entries",         cmd_list},
    {"read",   "<id>", "Read a journal entry",         NULL},
    {"edit",   "<id>", "Modify a journal entry",       NULL},
    {"delete", "<id>", "Delete a journal entry",       NULL},
    {"search", "<word>", "Search journal contents",    NULL},
};

static const size_t command_count = sizeof commands / sizeof commands[0];

static void print_help(FILE *out)
{
    fprintf(out, "Usage: jrnl <command> [argument]\n\nCommands:\n");

    for (size_t i = 0; i < command_count; ++i) {
        const struct command *cmd = &commands[i];
        fprintf(out, "  %-8s %-9s %s\n", cmd->name,
                cmd->argument ? cmd->argument : "", cmd->description);
    }

    fprintf(out, "  %-8s %-9s %s\n", "help", "", "Show this help");
}

static const struct command *find_command(const char *name)
{
    for (size_t i = 0; i < command_count; ++i) {
        if (strcmp(name, commands[i].name) == 0)
            return &commands[i];
    }

    return NULL;
}

int main(int argc, char *argv[])
{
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

    int expected_argc = cmd->argument ? 3 : 2;

    if (argc != expected_argc) {
        fprintf(stderr, "Usage: jrnl %s%s%s\n", cmd->name,
                cmd->argument ? " " : "",
                cmd->argument ? cmd->argument : "");
        return EXIT_FAILURE;
    }

    if (!cmd->run) {
        fprintf(stderr, "jrnl: '%s' is not implemented yet\n", cmd->name);
        return EXIT_FAILURE;
    }

    /* TODO: initialize XDG paths, configuration and application state. */

    const char *arg = cmd->argument ? argv[2] : NULL;
    int result = cmd->run(arg);

    /* TODO: release application state when initialization is added. */

    /* Assumes journal functions return 0 on success. */
    return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
