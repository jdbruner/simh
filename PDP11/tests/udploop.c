/*
 * UDP loopback (PDP-11 IMP test utility)
 */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/udp.h>
#include <arpa/inet.h>

/* UDP wrapper data structure ...
 *   This is the UDP packet which is actually transmitted or received.  It
 *   contains the actual IMP packet, plus whatever additional information we
 *   need to keep track of things.  NOTE THAT ALL DATA IN THIS PACKET, INCLUDING
 *   THE HEADER, ARE SENT AND RECEIVED WITH NETWORK BYTE ORDER!
 */
struct udp_packet {
  char      magic[4];           /* UDP "magic number" */
  uint32_t  sequence;           /* UDP packet sequence number */
  uint16_t  count;              /* number of H316 words to follow */
  uint16_t  data[16384];        /* and the actual H316 data words/IMP packet */
};

int
main(int argc, char **argv)
{
    int fd;
    int port = 54321;
    struct sockaddr_in6 sin = { AF_INET6, 0, 16309 };

    if (argc > 1) {
        int opt;
        while ((opt = getopt(argc, argv, "p:")) != -1) {
           switch (opt) {
           case 'p':
                if ((port = atoi(optarg)) <= 0 || port > 65535) {
                    fprintf(stderr, "bad port number %d\n", port);
                    return 1;
                }
                break;
            case '?':
                fprintf(stderr, "Usage: \"%s [-p port]\"\n", argv[0]);
                return 1;
            }
        }
    }

    /* create socket */
    if ((fd = socket(AF_INET6, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return 1;
    }
    
    /* bind to desired receiver port on all of our IPv4 addresses */
    sin.sin6_port = htons(port);
    if (bind(fd, (struct sockaddr *)&sin, sizeof sin) < 0) {
        perror("bind");
        return 1;
    }

    /* receive UDP packets and send them back */
    while (1) {
        static struct udp_packet packet;
        struct sockaddr_in6 src;
        socklen_t src_len = sizeof src;
        char srcname[INET6_ADDRSTRLEN];
        uint32_t sequence;
        uint16_t count;
        int len;

        if ((len = recvfrom(fd, (char *)&packet, sizeof packet, 0,
                            (struct sockaddr *)&src, &src_len)) > 0) {
            if (!inet_ntop(AF_INET6, &src.sin6_addr, srcname, sizeof srcname)) {
                perror("inet_ntop");
                continue;
            }
            printf("recvfrom: len = %d, host = %s, port %d\n",
                    len, srcname, ntohs(src.sin6_port));
            if (strncmp((char *)packet.magic, "H316", (size_t)4) != 0) {
                printf("  ** bad magic number - ignored **\n");
                continue;
            }
            sequence = ntohl(packet.sequence);
            count = ntohs(packet.count);
            printf("  sequence = %d, count = %d\n", sequence, count);
            if (len != (count * sizeof(uint16_t)) + offsetof(struct udp_packet, data)) {
                printf("  ** bad length **\n");
                continue;
            }
            {
                int i;

                if (count > 0)
                    printf("  flags = 0x%04X", ntohs(packet.data[0]));
                for (i = 1; i < count; i++) {
                    if (i % 8 == 1)
                        printf("\n%6d:", i - 1);
                    printf(" %06o", ntohs(packet.data[i]));
                }
                fputc('\n', stdout);
            }
            if (sendto(fd, (char *)&packet, len, 0,
                       (struct sockaddr *)&src, src_len) < 0) {
                perror("sendto");
                continue;
            }
            printf("sendto: len = %d, host = %s, port %d\n",
                    len, srcname, ntohs(src.sin6_port));
        }
    }
    perror("recvfrom");
    return 1;
}
