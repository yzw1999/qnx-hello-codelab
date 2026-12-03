# Hello QNX! — QNX SDP 8.0 Quick Start Codelab

A 45-minute codelab that takes you from zero to your first program running on QNX SDP 8.0: install the tools, build a virtual-machine target, and compile and run `Hello QNX!`. An optional 15-minute second act then builds your first QNX message-passing service — the mechanism every QNX driver and service is built on.

- **Codelab (online):** https://muse.ai/s/hello-qnx-qnx-sdp-8-0-quick-start-xkxn6xlxubxlsxj3xc/OzjIuucBHDkeeP8mXf1MbgDcWce56EXE6_MtTrQrQPc
- **Codelab (Markdown):** [codelab.md](codelab.md)
- **Demo video:** a narrated walkthrough of the 7 steps plus the message-passing demo, 2 min 45 s (under the 3-minute limit). It is a slide-and-voiceover walkthrough with animated diagrams, not a recording of a live QNX target. The video is uploaded to YouTube separately for the submission.
- **Interactive demo:** the online codelab includes a message-passing visualizer that runs in the browser (send a message and watch it travel client → kernel → server → reply) and a priority-preemption mini-demo.

## What's in this repo

| File | What it is |
| --- | --- |
| `codelab.md` | The full tutorial (Act 1: Hello QNX!; Act 2: message passing) |
| `hello.c` | The 5-line first program from Act 1 |
| `ipc_server.c` | The Act 2 "doubler" server (`ChannelCreate` / `MsgReceive` / `MsgReply`) |
| `ipc_client.c` | The Act 2 "doubler" client (`ConnectAttach` / `MsgSend`) |
| `README.md` | This file |
| `LICENSE` | MIT |

## Build & run

- **QNX version:** QNX SDP 8.0
- **Target:** generated virtual machine (VMware / QEMU)
- **Toolchain:** `qcc` (QNX compiler)
- **Host:** Windows or Linux on x86

### Act 1 — Hello QNX!

1. Set up the environment — Windows: `base_directory\qnxsdp-env.bat`; Linux: `source base_directory/qnxsdp-env.sh`.
2. Build the VM target: `mkdir qnx-vm && cd qnx-vm && mkqnximage --type=vmware && mkqnximage --run && mkqnximage --getip`, then `ping <target-ip>`.
3. Compile: `qcc -o hello hello.c`
4. Copy to the target: `scp hello root@<target-ip>:/tmp`
5. Run on the target: `cd /tmp; ./hello`

Expected output:

```
Hello QNX!
```

### Act 2 — Your First QNX Message (optional, ~15 min)

1. Compile both programs: `qcc -o ipc_server ipc_server.c && qcc -o ipc_client ipc_client.c`
2. Copy to the target: `scp ipc_server ipc_client root@<target-ip>:/tmp`
3. On the target, in one terminal: `cd /tmp; ./ipc_server` (note the pid and chid it prints)
4. On the target, in a second terminal: `cd /tmp; ./ipc_client <server-pid> <server-chid>`

Expected client output:

```
Client: sent 7, got 14
Client: sent 11, got 22
Client: sent 21, got 42
```

Full step-by-step instructions are in [codelab.md](codelab.md). Act 1 is based on the official QNX SDP 8.0 Quick Start Guide; Act 2 is verified against the QNX SDP 8.0 C Library Reference and System Architecture guide.

## License

MIT — see [LICENSE](LICENSE).
