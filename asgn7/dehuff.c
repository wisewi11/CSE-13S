#include "bitreader.h"
#include "bitwriter.h"
#include "node.h"
#include "pq.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define USAGE_MESSAGE                                                                              \
    "Usage: dehuff -i infile -o outfile\n"                                                         \
    "       dehuff -v -i infile -o outfile\n"                                                      \
    "       dehuff -h\n"

typedef struct Code {
    uint64_t code;
    uint8_t code_length;
} Code;

void dehuff_decompress_file(FILE *fout, BitReader *inbuf) {
    Node *stack[64];
    int stackSize = 0;

    uint8_t type1 = bit_read_uint8(inbuf);
    uint8_t type2 = bit_read_uint8(inbuf);

    uint32_t file_size = bit_read_uint32(inbuf);
    uint16_t num_leaves = bit_read_uint16(inbuf);

    assert(type1 == 'H');
    assert(type2 == 'C');

    Node *node;

    uint16_t num_nodes = 2 * num_leaves - 1;
    for (int i = 0; i < num_nodes; i++) {
        uint8_t bit = bit_read_bit(inbuf);
        if (bit) {
            uint8_t symbol = bit_read_uint8(inbuf);
            node = node_create(symbol, 0);
        } else {
            node = node_create(0, 0);
            node->right = stack[stackSize - 1];
            node->left = stack[stackSize - 2];

            stackSize -= 2;
        }

        stack[stackSize] = node;
        stackSize++;
    }

    Node *code_tree = stack[stackSize - 1];
    stackSize--;

    for (uint32_t i = 0; i < file_size; i++) {
        node = code_tree;
        while (true) {
            uint8_t bit = bit_read_bit(inbuf);
            if (!bit) {
                node = node->left;
            } else {
                node = node->right;
            }

            if (node->right == NULL && node->left == NULL)
                break;
        }

        fputc(node->symbol, fout);
    }

    node_free(&code_tree);
}

int main(int argc, char **argv) {
    int opt;

    bool giveHelp = false;
    char *finName = NULL;
    char *foutName = NULL;

    while ((opt = getopt(argc, argv, "o:i:h")) != -1) {
        switch (opt) {
        case 'i': finName = optarg; break;
        case 'o': foutName = optarg; break;
        case 'h': giveHelp = true; break;
        }
    }

    if (giveHelp) {
        printf(USAGE_MESSAGE);
        return 0;
    }

    FILE *fout;

    if (finName == NULL) {
        printf("dehuff:  -i option is required\n");
        printf(USAGE_MESSAGE);
        return 0;
    }

    if (foutName == NULL) {
        printf("dehuff:  -o option is required\n");
        printf(USAGE_MESSAGE);
        return 0;
    } else {
        fout = fopen(foutName, "w");
        if (!fout) {
            printf("dehuff:  error reading input file %s\n", foutName);
            printf(USAGE_MESSAGE);
            return 1;
        }
    }

    BitReader *bit_reader = bit_read_open(finName);
    if (!bit_reader) {
        fprintf(stderr, "dehuff: error opening read file\n");
        fclose(fout);
        return 1;
    }

    dehuff_decompress_file(fout, bit_reader);

    fclose(fout);
    bit_read_close(&bit_reader);

    return 0;
}
