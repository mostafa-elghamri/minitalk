# `README.md` for **minitalk**

```markdown
# minitalk

*This project has been created as part of the 42 curriculum by moelgham.*

## Description

minitalk is a small client/server communication project from the 42 curriculum. The goal is to send a string from one process (the **client**) to another process (the **server**) using **only UNIX signals** — `SIGUSR1` and `SIGUSR2` — with no sockets, pipes, files, or shared memory.

The idea is simple: each character is 8 bits. The client converts every character of the message into a sequence of 8 signals (`SIGUSR1` = bit `1`, `SIGUSR2` = bit `0`) and sends them one by one to the server's PID. The server catches each signal, rebuilds the byte bit by bit, and prints the character once all 8 bits have been received. A `\0` is sent at the end to mark the end of the message.

This project is an introduction to:
- UNIX signals (`sigaction`, `kill`, `pause`)
- Bit manipulation (shifting and masking)
- Inter-process communication
- Building a robust server that never crashes, even with malformed input

### Mandatory part
- `server` prints its PID on startup, then waits for signals and prints the received message character by character.
- `client` takes the server PID and a string as arguments, validates them, and sends the message bit by bit.

### Bonus part
- The server sends an **acknowledgment signal** back to the client when the full message has been received.
- The client prints a confirmation message when it receives the acknowledgment from the server.
- Unicode / multi-byte characters are supported naturally, since each byte is handled independently.

## Instructions

### Compilation

```bash
make          # builds server and client
make bonus    # builds server_bonus and client_bonus
make clean    # removes object files
make fclean   # removes object files and executables
make re       # fclean + make
```

### Execution

**1. Start the server** in one terminal:

```bash
./server
```

It prints something like:

```
Server PID: 12345
```

**2. Run the client** in another terminal, using the PID printed by the server:

```bash
./client 12345 "Hello, 42!"
```

The server prints:

```
Hello, 42!
```

### Bonus

```bash
./server_bonus
./client_bonus 12345 "Hello from the bonus!"
```

The client will print:

```
✅ The message has been received. Waiting for new messages
```

### Error handling

The client validates its input and prints a clear error message when:
- The number of arguments is wrong (`Usage: ./client <server_pid> <message>`)
- The PID is not a positive integer, or is not a running process
- The message is empty

## How it works

### Client side (`client.c`)

1. `validate_input` checks `argc == 3`, parses the PID with a safe `ft_atoi` (with overflow protection), and verifies the process exists with `kill(pid, 0)`.
2. For each character, `ft_atob` iterates over the 8 bits (LSB first). If the bit is `1`, it sends `SIGUSR1`; otherwise `SIGUSR2`.
3. `usleep(500)` is used between signals so the server has time to process each one (this avoids signals being lost or coalesced).
4. After the string, a `'\0'` is sent to signal the end of the message.

### Server side (`server.c`)

1. On startup the server prints its PID.
2. It installs a handler for `SIGUSR1` and `SIGUSR2` using `sigaction` (the modern, reliable replacement for `signal`).
3. The handler `ft_btoa` keeps `static` variables `bit` and `c`. Each `SIGUSR1` sets the current bit in `c`, each `SIGUSR2` leaves it at `0`. When 8 bits have been received, the character is printed and the state is reset.
4. The main loop is just `while (1) pause();` — the process sleeps until a signal arrives, so the CPU usage is 0% while waiting.

### Why signals and not sockets?

Because that is the whole point of the project: **do the most with the least**. Signals are the most primitive IPC mechanism in UNIX, and using them to transfer data forces you to think in bits, bytes, and synchronization. It is also a great exercise in writing code that is correct under concurrency.

## Resources

- 42 minitalk subject.
- `man 2 sigaction` — the recommended way to install signal handlers.
- `man 2 kill` — sending signals to a process (`kill(pid, 0)` is a standard trick to check if a PID is alive).
- `man 2 pause` — suspend the process until a signal is delivered.
- [Beej's Guide to UNIX IPC](https://beej.us/guide/bgipc/) — excellent introduction to inter-process communication.
- [Linux signal(7) man page](https://man7.org/linux/man-pages/man7/signal.7.html) — a complete reference on UNIX signals.

### How AI was used

I used AI as a learning and debugging assistant, never as a code generator:
- **Understanding `sigaction` vs `signal`**: I asked why `sigaction` is preferred, then verified the answer against `man sigaction` before switching my implementation.
- **Debugging signal loss**: when some characters were missing, I asked for possible causes and then identified (with tests) that the client was sending signals too fast, which led me to add `usleep(500)`.
- **Documentation**: I used AI to help structure this README and to make my explanations clearer.

All code in this repository was written, reviewed, and tested by me. I can explain every function and every design decision during the evaluation.
```
