# minitalk

*This project has been created as part of the 42 curriculum by moelgham.*

## Description

minitalk is a small client and server project from the 42 curriculum. The goal is to send a string from one process to another using nothing but UNIX signals. No sockets, no pipes, no files, no shared memory. Just SIGUSR1 and SIGUSR2.

The idea is simple once you see it. A character is one byte, and a byte is eight bits. The client converts every character of the message into eight signals and sends them one by one to the server. SIGUSR1 means the bit is one, SIGUSR2 means the bit is zero. The server catches each signal, rebuilds the byte one bit at a time, and prints the character once all eight bits have arrived. A null byte is sent at the end so the server knows the message is done.

The project is an introduction to a few things that come up again and again in systems programming. UNIX signals and how to handle them safely, bit manipulation, inter-process communication, and the discipline of writing a server that never crashes no matter what the client sends it.

The mandatory part is two programs. The server prints its PID on startup, waits for signals, and prints each character as it comes. The client takes the server PID and a message, validates them, and sends the message bit by bit.

The bonus part adds a small acknowledgment. When the server has received the full message, it sends a signal back to the client, and the client prints a confirmation. Multi-byte characters work naturally because we never look at the character as a whole, we only look at one byte at a time.

## Instructions

### Compilation

```bash
make
```

This builds the server and the client. The Makefile also supports make bonus for the bonus versions, make clean to remove object files, make fclean to remove object files and executables, and make re to do a clean rebuild.

### Execution

Start the server in one terminal:

```bash
./server
```

It prints something like:

```
Server PID: 12345
```

Then run the client in another terminal, using the PID the server printed:

```bash
./client 12345 "Hello, 42!"
```

The server prints the message as it arrives:

```
Hello, 42!
```

For the bonus version, the setup is the same but you use the bonus binaries. The client prints a confirmation when the server acknowledges the message.

```bash
./server_bonus
./client_bonus 12345 "Hello from the bonus!"
```

### Errors

The client validates its input before sending anything and prints a clear error if something is wrong. This covers the wrong number of arguments, a PID that is not a positive integer, a PID that does not belong to a running process, and an empty message.

## How it works

The client side has one job. Before sending anything it checks that it has exactly three arguments, parses the PID with a safe atoi that detects overflow, and verifies the process exists by calling kill with signal zero. Then for each character it walks through the eight bits from the lowest to the highest, sends SIGUSR1 for a one and SIGUSR2 for a zero, and sleeps for half a millisecond between signals. The sleep is not decoration, it is essential. Signals sent too fast can be lost or coalesced by the operating system, and without the pause some characters never reach the server. After the whole message, the client sends a null byte so the server knows the message is done.

The server side is the mirror image. On startup it prints its PID so the user can pass it to the client. Then it installs a handler for both signals using sigaction, which is the modern and reliable replacement for the old signal function. The handler keeps two static variables, one for the current character and one for how many bits have been received so far. When SIGUSR1 arrives it sets the current bit in the character. When SIGUSR2 arrives it leaves the bit at zero. Once eight bits have been received the character is printed and both variables are reset for the next one. The main loop is just pause in a while loop, so the process uses no CPU while waiting.

The reason the project uses signals instead of something easier is that this is the whole point. Signals are the most primitive form of inter-process communication in UNIX, and using them to send actual data forces you to think in terms of bits, bytes, and timing. It is a small project but it teaches a lot about how the operating system actually delivers events between processes.

## What I learned

The first lesson was about timing. My first version sent signals as fast as the CPU could call kill, and the server missed characters. I spent an hour convinced the handler was broken before I realized the client was simply too fast. Adding the half millisecond sleep fixed it, and that was the moment I understood that "fast" is not always a virtue in concurrent code.

The second lesson was about sigaction. I started with signal because it was shorter, and it worked in most cases. But it is deprecated, and it does not give you control over things like whether the handler is reset after delivery. Switching to sigaction made the code more robust and taught me how to initialize a struct properly, mask signals, and set flags.

The third lesson was about static variables in signal handlers. They are the only safe way to keep state across handler calls, because a signal handler cannot receive arguments from the outside world. The bit counter and the current character have to survive between calls, and static is the right tool for that, even though it is usually frowned upon.

## Resources

The 42 minitalk subject. The manual pages for sigaction, kill, and pause, which I read carefully before writing the first line of the server. Beej's Guide to UNIX IPC, which has an excellent introduction to signals and explains the difference between reliable and unreliable delivery. The Linux signal man page, which is the complete reference for everything signals can do. And several conversations with peers at 42 about the sleep timing and about why SIGUSR1 and SIGUSR2 are the right signals for this project.

