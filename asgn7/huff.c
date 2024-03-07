#include "bitwriter.h"
#include "node.h"
#include "pq.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define USAGE_MESSAGE                                                                              \
    "Usage: huff -i infile -o outfile\n"                                                           \
    "       huff -v -i infile -o outfile\n"                                                        \
    "       huff -h\n"

typedef struct Code {
    uint64_t code;
    uint8_t code_length;
} Code;

uint32_t fill_histogram(FILE *fin, uint32_t *histogram) {
    for (uint32_t i = 0; i < 256; i++)
        histogram[i] = 0;

    histogram[0x00]++;
    histogram[0xFF]++;

    uint32_t file_size = 0;
    int byte = fgetc(fin);

    while (byte != EOF) {
        histogram[byte]++;
        file_size++;
        byte = fgetc(fin);
    }

    return file_size;
}

Node *create_tree(uint32_t *histogram, uint16_t *num_leaves) {
    PriorityQueue *pq = pq_create();
    uint16_t leaf_count = 0;

    for (uint32_t i = 0; i < 256; i++) {
        if (histogram[i] > 0) {
            Node *node = node_create((uint8_t) i, histogram[i]);
            enqueue(pq, node);

            leaf_count++;
        }
    }

    *num_leaves = leaf_count;

    while (!pq_size_is_1(pq)) {
        Node *left = dequeue(pq);
        Node *right = dequeue(pq);

        Node *parent_node = node_create(0, left->weight + right->weight);
        parent_node->left = left;
        parent_node->right = right;

        enqueue(pq, parent_node);
        leaf_count++;
    }

    Node *last_node = dequeue(pq);
    pq_free(&pq);

    return last_node;
}

void fill_code_table(Code *code_table, Node *node, uint64_t code, uint8_t code_length) {
    if (node->left != NULL || node->right != NULL) {
        fill_code_table(code_table, node->left, code, code_length + 1);
        code |= 1 << code_length;
        fill_code_table(code_table, node->right, code, code_length + 1);
    } else {
        code_table[node->symbol].code = code;
        code_table[node->symbol].code_length = code_length;
    }
}

void huff_write_tree(BitWriter *outbuf, Node *node) {
    if (node->left == NULL) {
        bit_write_bit(outbuf, 1);
        bit_write_uint8(outbuf, node->symbol);
    } else {
        huff_write_tree(outbuf, node->left);
        huff_write_tree(outbuf, node->right);
        bit_write_bit(outbuf, 0);
    }
}

void huff_compress_file(BitWriter *outbuf, FILE *fin, uint32_t file_size, uint16_t num_leaves,
    Node *code_tree, Code *code_table) {

    bit_write_uint8(outbuf, 'H');
    bit_write_uint8(outbuf, 'C');
    bit_write_uint32(outbuf, file_size);
    bit_write_uint16(outbuf, num_leaves);

    huff_write_tree(outbuf, code_tree);

    while (true) {
        int b = fgetc(fin);
        if (b == EOF)
            break;

        uint64_t code = code_table[b].code;
        uint8_t code_length = code_table[b].code_length;

        for (int i = 0; i < code_length; i++) {
            bit_write_bit(outbuf, code & 1);
            code >>= 1;
        }
    }
}

int main(int argc, char **argv) {
    int opt;

    bool show_help = false;
    char *fin_name = NULL;
    char *fout_name = NULL;

    while ((opt = getopt(argc, argv, "o:i:h")) != -1) {
        switch (opt) {
        case 'i': fin_name = optarg; break;
        case 'o': fout_name = optarg; break;
        case 'h': show_help = true; break;
        }
    }

    if (show_help) {
        printf(USAGE_MESSAGE);
        return 0;
    }

    FILE *fin;

    if (fin_name == NULL) {
        printf("huff:  -i option is required\n");
        printf(USAGE_MESSAGE);
        return 0;
    } else {
        fin = fopen(fin_name, "r");
        if (!fin) {
            printf("huff:  error reading input file %s\n", fin_name);
            printf(USAGE_MESSAGE);
            return 1;
        }
    }

    if (fout_name == NULL) {
        printf("huff:  -o option is required\n");
        printf(USAGE_MESSAGE);
        fclose(fin);
        return 0;
    }

    BitWriter *bit_writer = bit_write_open(fout_name);
    if (!bit_writer) {
        fprintf(stderr, "huff: error opening write file\n");
        fclose(fin);
        return 1;
    }

    uint32_t histogram[256];
    uint16_t num_leaves;

    uint32_t file_size = fill_histogram(fin, histogram);

    Node *code_tree = create_tree(histogram, &num_leaves);
    Code code_table[256];

    fill_code_table(code_table, code_tree, 0, 0);

    fseek(fin, 0, SEEK_SET);
    huff_compress_file(bit_writer, fin, file_size, num_leaves, code_tree, code_table);

    node_free(&code_tree);
    fclose(fin);
    bit_write_close(&bit_writer);

    return 0;
}
