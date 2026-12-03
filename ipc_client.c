/* ipc_client.c — QNX message-passing client (the "doubler" service).
 *
 * Part of the Hello QNX! codelab, Act 2: Your First QNX Message.
 * The client attaches to the server's channel, sends a few numbers
 * with MsgSend, and prints the doubled replies. Then it sends -1
 * to ask the server to quit.
 *
 * Build (on the development host, after running qnxsdp-env):
 *     qcc -o ipc_client ipc_client.c
 * Copy to the target, then run it in a second terminal / SSH session:
 *     ./ipc_client <server-pid> <server-chid>
 * (Use the pid and chid the server printed when it started.)
 *
 * API references (QNX SDP 8.0, C Library Reference):
 *   ConnectAttach: int ConnectAttach(uint32_t nd, pid_t pid, int chid,
 *                                    unsigned index, int flags);
 *   MsgSend:       int MsgSend(int coid, const void *smsg, int sbytes,
 *                              void *rmsg, int rbytes);
 *   ConnectDetach: int ConnectDetach(int coid);
 * <sys/neutrino.h> provides the calls; <sys/netmgr.h> provides
 * ND_LOCAL_NODE. nd = 0 means the local node. OR _NTO_SIDE_CHANNEL
 * into index so the connection is not treated as a file descriptor.
 * MsgSend blocks until the server replies; its return value is the
 * status the server passed to MsgReply (EOK, i.e. 0, on success).
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/netmgr.h>

#define IPC_MSG_TYPE 0x1000   /* must match the server's message type */

/* Every QNX message starts with a type field. */
typedef struct {
    uint16_t type;   /* message type */
    int value;       /* the number to double */
} ipc_msg_t;

int main(int argc, char *argv[])
{
    int coid;
    ipc_msg_t msg;
    ipc_msg_t reply;
    int numbers[] = { 7, 11, 21 };
    size_t i;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server-pid> <server-chid>\n", argv[0]);
        return EXIT_FAILURE;
    }

    coid = ConnectAttach(0, (pid_t)atoi(argv[1]), atoi(argv[2]),
                         _NTO_SIDE_CHANNEL, 0);
    if (coid == -1) {
        perror("ConnectAttach");
        return EXIT_FAILURE;
    }

    for (i = 0; i < sizeof(numbers) / sizeof(numbers[0]); i++) {
        msg.type = IPC_MSG_TYPE;
        msg.value = numbers[i];
        if (MsgSend(coid, &msg, sizeof(msg), &reply, sizeof(reply)) == -1) {
            perror("MsgSend");
            break;
        }
        printf("Client: sent %d, got %d\n", numbers[i], reply.value);
    }

    /* Tell the server to quit. */
    msg.type = IPC_MSG_TYPE;
    msg.value = -1;
    MsgSend(coid, &msg, sizeof(msg), &reply, sizeof(reply));

    ConnectDetach(coid);
    return EXIT_SUCCESS;
}
