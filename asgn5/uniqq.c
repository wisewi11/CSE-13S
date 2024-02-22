#define MAX_LINE_LENGTH 1024

#include "hash.h"

#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {

    int fd = 0;

    uint8_t read_buffer[16];
    int read_buffer_offset = 0;
    int read_buffer_remaining = 0;

    char current_line[MAX_LINE_LENGTH] = { 0 };
    int current_line_offset = 0;
    int num_unique_lines = 0;

    Hashtable *h = hash_create();

    while (1) {

        if (read_buffer_remaining == 0) {
            ssize_t rc = read(fd, read_buffer, sizeof(read_buffer));
            if (rc == 0) {
                break;
            }

            read_buffer_remaining = (int) rc;
            read_buffer_offset = 0;
        }

        char c = (char) read_buffer[read_buffeer_offset];

        read_buffer_offset += 1;
        read_buffer_remaining -= 1;

        if (c == '\n') {

            int *hash_result = hash_get(h, current_line);
            if (hash_result == NULL) {
                hash_put(h, current_line, 0);

                num_unique_lines += 1;
            }

            memset(current_line, 0, sizeof(current_line));
            current_line_offset = 0;
        } else if (current_line_offset < MAX_LINE_LENGTH) {
            current_line[current_line_offset] = c;
            current_line_offset += 1;
        }
    }

    printf("%d\n", num_unique_lines);

    hash_destroy(&h);
    close(fd);
}
