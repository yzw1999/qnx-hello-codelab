# Hello QNX! — A 45-Minute Quick Start on QNX SDP 8.0

From zero to your first program running on QNX SDP 8.0 in 45 minutes — and then, in an optional 15-minute second act, your first QNX message: the message-passing IPC that makes QNX a microkernel.

This codelab walks you through installing QNX SDP 8.0, building a virtual-machine target, and compiling and running your first C program — `Hello QNX!` — on QNX. Then it goes one step further than the official Quick Start Guide: you will build a tiny client/server pair that talks through the kernel with `ChannelCreate`, `ConnectAttach`, `MsgSend`, `MsgReceive`, and `MsgReply` — the mechanism every QNX driver and service is built on.

> Based on the official QNX SDP 8.0 Quick Start Guide: https://www.qnx.com/developers/docs/8.0/com.qnx.doc.qnxsdp.quickstart/topic/about.html
> Message-passing API verified against the QNX SDP 8.0 C Library Reference and the System Architecture guide (Synchronous message passing; Message handling).

## What you will learn

| Part | Time | You will learn |
| --- | --- | --- |
| Act 1 — Hello QNX! | 45 min | Set up the QNX development environment; build a virtual-machine target; write, compile, and run your first C program on QNX 8.0 |
| Act 2 — Your First QNX Message *(optional)* | ~15 min | How QNX message passing works; build a client/server pair with `ChannelCreate` / `ConnectAttach` / `MsgSend` / `MsgReceive` / `MsgReply`; why a microkernel talks through messages instead of system calls |

## Prerequisites

- A Windows or Linux PC on x86 (QNX SDP 8.0 does not support macOS or ARM hosts)
- A myQNX account and a valid QNX SDP 8 license (a free non-commercial license is available through QNX Everywhere)
- VMware (or another supported VM) for the target

## How the pieces fit together

There are two machines in this codelab:

- **Development host** — your Windows or Linux PC. It runs the QNX Tool Suite: the compiler (`qcc`), the VM image tool (`mkqnximage`), and optionally the QNX Toolkit for VS Code.
- **Target** — a virtual machine running the QNX OS itself, plus the programs you build. The host and the target talk over the network (`scp` to copy files, `ssh` for a remote terminal).

You write and compile on the host, then copy the binary to the target and run it there. That host/target split is how almost all embedded development works — and it is exactly what the official Quick Start Guide sets up.

---

# Act 1 — Hello QNX! (45 minutes)

## Install the tools

**Goal:** have the QNX tools installed. **Time:** ~15 min.

1. Install the QNX Software Center.
2. Use it to create a QNX SDP 8.0 installation.
3. Install the QNX Toolkit for VS Code (recommended) or the QNX Momentics IDE.

**Checkpoint:** the QNX Software Center shows an installed QNX SDP 8.0.

## Step 1 — Set up your environment

**Goal:** put the QNX tools on your path. **Time:** 2 min.

Run the environment script so the QNX tools are on your path. `base_directory` is wherever you installed QNX SDP.

On Windows:

```bat
base_directory\qnxsdp-env.bat
```

On Linux:

```sh
source base_directory/qnxsdp-env.sh
```

**Checkpoint:** running `qcc` prints its usage instead of "command not found".

## Step 2 — Build the virtual-machine target

**Goal:** a running QNX target you can reach over the network. **Time:** ~10 min.

Install VMware, then create a folder for the VM and generate, start, and find the target:

```sh
mkdir qnx-vm
cd qnx-vm
mkqnximage --type=vmware   # generate the VM image
mkqnximage --run           # start the VM
mkqnximage --getip         # retrieve the target's IP address
ping 192.168.91.128        # verify connectivity
```

`mkqnximage` generates and manages the virtual-machine image; `--getip` prints the target's IP address, which you use in the steps below. (Your IP may differ — use the address `mkqnximage --getip` reports.)

**Checkpoint:** `ping` gets replies from the target's IP.

## Step 3 — Create your project folder

**Goal:** a place for your first program. **Time:** 1 min.

```sh
mkdir hello-qnx
cd hello-qnx
```

## Step 4 — Write hello.c

**Goal:** your first QNX program. **Time:** 2 min.

Create `hello.c` in your editor:

```c
#include <stdio.h>

int main() {
    printf("Hello QNX!\n");
    return 0;
}
```

## Step 5 — Compile with qcc

**Goal:** a binary built for QNX. **Time:** 1 min.

`qcc` is the QNX compiler:

```sh
qcc -o hello hello.c
```

**Checkpoint:** a file called `hello` now exists in your project folder.

## Step 6 — Copy the binary to the target

**Goal:** get your program onto the target. **Time:** 1 min.

`scp` copies the compiled program onto the target:

```sh
scp hello root@192.168.91.128:/tmp
```

## Step 7 — Run it on the target

**Goal:** see your program run on QNX. **Time:** 1 min.

From the VM terminal (or a remote SSH terminal), run:

```sh
cd /tmp; ./hello
```

Expected output:

```
Hello QNX!
```

**Checkpoint:** you see `Hello QNX!` printed by the target. That is a program you wrote, compiled with the QNX toolchain, running on the QNX real-time operating system.

## Another way: QNX Toolkit for VS Code

If you prefer a graphical workflow, the QNX Toolkit for VS Code is the recommended option — it covers the same flow (create a project, build, and run on a target) from inside VS Code. The classic QNX Momentics IDE is also available. See the official Quick Start Guide's Toolkit section for the guided steps.

---

# Act 2 — Your First QNX Message (optional, ~15 minutes)

**Goal:** understand and use the one mechanism QNX is built on — synchronous message passing — by building a tiny client/server pair.
**Time:** ~15 min. **You need:** Act 1 finished (a working host, target, and `qcc`).

## Why messages? (2 minutes of reading)

QNX is a **microkernel**: the kernel itself does very little — scheduling, message passing, and little else. Everything a traditional OS puts inside the kernel (file systems, network stacks, device drivers) runs on QNX as ordinary user-space **servers**. Those servers can only talk to each other through the kernel, and the language they speak is **messages**.

That is the biggest difference from Linux. On Linux, a program asks the kernel to do things with system calls. On QNX, a program asks another program — a server — by sending it a message, and the kernel just delivers it. The whole OS is a set of servers passing messages.

The pattern is always the same three steps, called **Send / Receive / Reply**:

```
Client                    Kernel                   Server
  |                         |                        |
  |-- MsgSend(number) ----->|                        |
  |   (client blocks)       |-- MsgReceive() ------->|
  |                         |                        |  doubles it
  |                         |<-- MsgReply(answer) ---|
  |<-- unblocks, gets answer|                        |
```

1. The **client** calls `MsgSend()` and **blocks** — it does nothing until the reply arrives.
2. The **server** calls `MsgReceive()`, wakes up, reads the message, and does the work.
3. The server calls `MsgReply()`, which **unblocks** the client and hands it the answer.

Because the client blocks while it waits, the kernel knows exactly who is waiting on whom — and that is what lets QNX schedule everything predictably. This is the foundation of its real-time behavior.

Two concepts to hold on to:

- A **channel** is the server's mailbox. The server creates one with `ChannelCreate()` and receives on it. Each channel has a channel ID (`chid`).
- A **connection** is the client's link to that mailbox. The client creates one with `ConnectAttach()` — it needs the server's node, process ID, and channel ID (ND/PID/CHID) — and sends on it. Each connection has a connection ID (`coid`).

Try it in the interactive demo on the online version of this codelab: press "Send message" and watch the message travel from client, through the kernel, to the server, and back — with the client's blocked state changing at each step.

## The example: a "doubler" service

The server doubles any number you send it. The client sends 7, 11, and 21, and prints the answers. Two files, both complete and ready to compile.

### ipc_server.c

```c
/* ipc_server.c — QNX message-passing server (the "doubler" service). */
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
```

What the server does, line by line: `ChannelCreate(0)` creates its mailbox and returns a channel ID. It prints its own process ID (`getpid()`) and channel ID, because the client needs both to connect. Then it loops: `MsgReceive()` blocks until a message arrives and returns a **receive ID** (`rcvid`) — the kernel's handle for that one blocked client, which `MsgReply()` needs to answer it. A `rcvid` of 0 means a pulse arrived, not a message, so it is ignored. Messages whose type is not ours are rejected with `MsgError()`. Otherwise the server doubles the number and replies with `MsgReply(rcvid, EOK, ...)`, which unblocks the client. A value of `-1` is the agreed "quit" message.

### ipc_client.c

```c
/* ipc_client.c — QNX message-passing client (the "doubler" service). */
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
```

What the client does: it reads the server's PID and channel ID from its command line and calls `ConnectAttach(0, pid, chid, _NTO_SIDE_CHANNEL, 0)` — node 0 means the local node, and `_NTO_SIDE_CHANNEL` keeps the connection from being treated as a file descriptor. That returns a connection ID. Then for each number it calls `MsgSend()`, which blocks until the server replies, and prints the answer. The return value of `MsgSend()` is the status the server passed to `MsgReply()` (`EOK`, i.e. 0, on success). Finally it sends `-1` so the server exits, and detaches with `ConnectDetach()`.

## Build and run it

**Goal:** watch a real message round-trip on your target. **Time:** ~5 min.

On the host, in your project folder (after running `qnxsdp-env`):

```sh
qcc -o ipc_server ipc_server.c
qcc -o ipc_client ipc_client.c
scp ipc_server ipc_client root@192.168.91.128:/tmp
```

On the target, open **two** terminals (or two SSH sessions). In the first, start the server:

```sh
cd /tmp; ./ipc_server
```

You should see something like (your numbers will differ):

```
Server ready: pid=1234 chid=1
Run the client as: ./ipc_client 1234 1
```

In the second terminal, run the client with the pid and chid the server printed:

```sh
cd /tmp; ./ipc_client 1234 1
```

Expected output — client terminal:

```
Client: sent 7, got 14
Client: sent 11, got 22
Client: sent 21, got 42
```

Server terminal:

```
Server: received 7, replying 14
Server: received 11, replying 22
Server: received 21, replying 42
Server: quit requested, exiting.
```

**Checkpoint:** the client prints `got 14`, `got 22`, `got 42`, and the server exits. You have just run a message through the QNX kernel and back.

## What just happened — the round trip, step by step

1. `ConnectAttach()` gave the client a connection to the server's channel. Nothing was sent yet.
2. `MsgSend(7)` copied the number into the kernel and **blocked the client** (SEND-blocked). The kernel woke the server, which was blocked in `MsgReceive()`.
3. `MsgReceive()` returned with the message and a receive ID. The client moved to REPLY-blocked — it is now waiting specifically for this server to answer.
4. The server doubled the number and called `MsgReply()`. The kernel copied the answer back and made the client READY again.
5. `MsgSend()` returned, and the client printed the answer.

The key idea: the message never sits in a queue somewhere. It is copied directly from the client's address space to the server's, and the reply is copied directly back, with the kernel doing the scheduling in between. That direct copy is why QNX IPC is fast, and the blocking is why it is predictable.

## Finding the server by name (next step)

Passing a PID and channel ID by hand works, but it is not how real QNX systems do it. The usual way is the **name service**: the server registers a name with `name_attach()` (which creates a channel and publishes it under `/dev/name/local/`), and the client finds it with `name_open()`, which returns a connection ID ready for `MsgSend()`. See `name_attach()` and `name_open()` in the QNX SDP 8.0 C Library Reference — the `name_attach()` page carries a complete worked example, including how a server handles the connect message and disconnect pulses. Turning this doubler into a named service is a good first exercise.

---

# What you learned

- **Act 1:** the QNX development loop — install the tools, build a VM target, compile with `qcc`, copy with `scp`, run on the target.
- **Act 2:** the QNX way of building systems — a microkernel where servers talk through synchronous messages; channels (`ChannelCreate`), connections (`ConnectAttach`), and the Send / Receive / Reply trio (`MsgSend`, `MsgReceive`, `MsgReply`).

## Where to go next

1. **Make the doubler a named service.** Replace the hand-passed PID/CHID with `name_attach()` on the server and `name_open()` on the client (see above). Then any program on the target can find it by name.
2. **Turn the doubler into a resource manager.** Expose it as a file — say, `/dev/doubler` — so any program can `open()` it and `read()`/`write()` it like an ordinary device. The QNX Programmer's Guide chapter "Writing a Resource Manager" walks through exactly this; it is the same message passing underneath, with the kernel turning file operations into messages for you.
3. **Explore what others build on QNX.** The QNX Global Hackathon page links to QNX sample projects and open-source ports — a good place to see message passing, drivers, and resource managers in real code, and to pick up a project of your own.

## Troubleshooting

- **The target IP changed:** re-run `mkqnximage --getip` and use the new address.
- **ping fails:** check the virtual machine's network settings (make sure the VM is running and reachable).
- **qcc not found:** confirm you ran `qnxsdp-env` first — it puts the QNX tools on your path.
- **scp is refused:** check the target IP and that you can log in as `root`.
- **`ConnectAttach` fails with "No such process":** the server is not running, or you typed the wrong PID/CHID — check the numbers the server printed, and make sure the server is still waiting (it exits after the client sends `-1`).
- **`MsgSend` fails or the client hangs:** the server may have exited already; restart the server and run the client again. If the server printed nothing, check that you copied the binaries to `/tmp` and are running them from there.
- **The server prints "quit requested" immediately:** you ran the client twice — the first run already sent `-1`. Start the server again.

## Further reading

- QNX SDP 8.0 Quick Start Guide (official): https://www.qnx.com/developers/docs/8.0/com.qnx.doc.qnxsdp.quickstart/topic/about.html
- QNX SDP 8.0 C Library Reference — `ChannelCreate`, `ConnectAttach`, `MsgSend`, `MsgReceive`, `MsgReply`, `name_attach`, `name_open`: https://www.qnx.com/developers/docs/8.0/com.qnx.doc.neutrino.lib_ref/topic/about.html
- QNX System Architecture — Synchronous message passing: https://www.qnx.com/developers/docs/8.0/com.qnx.doc.neutrino.sys_arch/topic/ipc_Sync_messaging.html
- QNX Everywhere — free non-commercial SDP 8 license (linked from the official guide)
- QNX Global Hackathon on Devpost: https://qnx.devpost.com/

---
*Based on the official QNX SDP 8.0 Quick Start Guide. Act 2 (message passing) is verified against the QNX SDP 8.0 C Library Reference and System Architecture guide.*
