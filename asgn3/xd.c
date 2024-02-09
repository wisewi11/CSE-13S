#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc > 2) {
        return 1;
    } else if (argc == 2 || argc == 1) {

        int fd = 0;

        if (argc == 2) {
            fd = open(argv[1], O_RDONLY);
        }

        if (fd < 0) {
            return 1;
        }

        uint8_t readBuffer[16];
        int readBufferOffset = 0;
        int readBufferRemaining = 0;

        unsigned char writeBuffer[16];
        int writeBufferOffset = 0;
        int writeRowOffset = 0;

        while (1) {

            if (readBufferRemaining == 0) {
                ssize_t rc = read(fd, readBuffer, sizeof(readBuffer));
                if (rc == 0) {
                    break;
                }

                readBufferRemaining = (int) rc;
                readBufferOffset = 0;
            }

            unsigned char c = (unsigned char) readBuffer[readBufferOffset];

            readBufferOffset += 1;
            readBufferRemaining -= 1;

            if (writeBufferOffset == 16) {

                printf("%08x: ", writeRowOffset);

                for (int i = 0; i < 16; i++) {
                    printf("%02x", writeBuffer[i]);
<<<<<<< HEAD
                    if (i % 2 != 0) {
=======
                    if (i % 2 == 0) {
>>>>>>> abeb1c22edd8e55324e6a1432f765a789b3596a3
                        printf(" ");
                    }
                }

                printf(" ");

                for (int i = 0; i < 16; i++) {
                    unsigned char c = writeBuffer[i];
                    if (c < 32 || c > 126) {
                        c = '.';
                    }

                    printf("%c", c);
                }

                printf("\n");
                writeRowOffset += 16;
                writeBufferOffset = 0;
            }

            writeBuffer[writeBufferOffset] = c;
            writeBufferOffset += 1;
        }

        if (writeRowOffset > 0 || writeBufferOffset > 0) {
            printf("%08x: ", writeRowOffset);

            for (int i = 0; i < writeBufferOffset; i++) {
                printf("%02x", writeBuffer[i]);
<<<<<<< HEAD
                if (i % 2 != 0) {
=======
                if (i % 2 == 0) {
>>>>>>> abeb1c22edd8e55324e6a1432f765a789b3596a3
                    printf(" ");
                    ;
                }
            }

            for (int i = 0; i < 16 - writeBufferOffset; i++) {
                if (i % 2 == 0) {
<<<<<<< HEAD
                    printf("  ");
=======
                    printf(" ");
>>>>>>> abeb1c22edd8e55324e6a1432f765a789b3596a3
                } else {
                    printf(" ");
                }
            }

            printf(" ");

            for (int i = 0; i < writeBufferOffset; i++) {
                unsigned char c = writeBuffer[i];
                if (c < 32 || c > 126) {
                    c = '.';
                    ;
                }

                printf("%c", c);
            }

            printf("\n");
        }

        close(fd);
    }
    return 0;
}
