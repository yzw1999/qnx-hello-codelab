/* ipc_server.c — QNX message-passing server (the "doubler" service).
 *
 * Part of the Hello QNX! codelab, Act 2: Your First QNX Message.
 * The server creates a channel, waits for messages, doubles the number
 * it receives, and replies. A message with value -1 asks it to quit.
 *
 * Build (on the development host, after running qnxsdp-env):
 *     qcc -o ipc_server ipc_server.c
 * Copy to the target, then run it in one terminal / SSH session:
 *     ./ipc_server
 * It prints its PID and channel ID; the client needs both.
 *
 * API references (QNX SDP 8.0, C Library Reference):
 *   ChannelCreate:  int ChannelCreate(unsigned flags);
 *   MsgReceive:     int MsgReceive(int chid, void *rmsg, int rbytes,
 *                                  struct _msg_info *info);
 *   MsgReply:       int MsgReply(int rcvid, int status,
 *                                const void *msg, int nbytes);
 *   MsgError:       int MsgError(int rcvid, int status);
 *   ChannelDestroy: int ChannelDestroy(int chid);
 * All in <sys/neutrino.h>. Message types 0.._IO_MAX (0..511) are
 * reserved for the system, so our message type is above that range.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>
#include <sys/neutrino.h>

#define IPC_MSG_TYPE 0x1000   /* our message type: above _IO_MAX (511) */

/* Every QNX message starts with a type field. */
typedef struct {
    uint16_t type;   /* message type */
    int value;       /* the number to double */
} ipc_msg_t;

int main(void)
{
    int chid;
    ipc_msg_t msg;
    int rcvid;

    chid = ChannelCreate(0);
    if (chid == -1) {
        perror("ChannelCreate");
        return EXIT_FAILURE;
    }

    printf("Server ready: pid=%d chid=%d\n", getpid(), chid);
    printf("Run the client as: ./ipc_client %d %d\n", getpid(), chid);
    fflush(stdout);

    for (;;) {
        rcvid = MsgReceive(chid, &msg, sizeof(msg), NULL);
        if (rcvid == -1) {
            perror("MsgReceive");
            break;
        }
        if (rcvid == 0) {
            /* A pulse, not a message — ignore it and keep waiting. */
            continue;
        }
        if (msg.type != IPC_MSG_TYPE) {
            /* Not one of ours (e.g. a system message) — reject it. */
            MsgError(rcvid, ENOSYS);
            continue;
        }
        if (msg.value == -1) {
            /* -1 is our "please quit" message. */
            printf("Server: quit requested, exiting.\n");
            MsgReply(rcvid, EOK, &msg, sizeof(msg));
            break;
        }
        printf("Server: received %d, replying %d\n",
               msg.value, msg.value * 2);
        msg.value *= 2;
        MsgReply(rcvid, EOK, &msg, sizeof(msg));
    }

    ChannelDestroy(chid);
    return EXIT_SUCCESS;
}
