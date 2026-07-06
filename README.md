# Minitalk
### Core Focus:
- Inter-Process Communication (IPC), Unix signal handling, and bitwise synchronization.

### Technical Highlights:
- Designed a client-server architecture communicating exclusively through native Unix signals (`SIGUSR1` and `SIGUSR2`).
- Implemented low-level bitwise operations to deconstruct, transmit, and reconstruct characters bit-by-bit across processes.
- Handled process synchronization and data flow control using software-level acknowledgments to prevent signal loss.
- Guaranteed stability under heavy loads by properly managing execution flow and avoiding overlapping signal states.
