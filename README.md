This project is not completed.

To compile: 
Linux:                  bash server.bat
Windows(Powershell):    ./server.bat

Run gts for server
Run goTree for clien

TCP Framework

# Message format

[ header ][ payload ]

header:
  uint32_t length  (payload size)
  uint16_t type


# Final Architecture

```sh

                     ┌──────────────────────────────────────────────────┐    
                     │                  server process                  │   
                     │                                                  │   
 clients ──TCP──► [Listener fd]                                         │   
                     │                                                  │   
                     ▼              new fd      ┌──────────────────┐    │   
               ┌───────────┐ ────────────────►  │   conn_t pool    │    │   
               │ Event Loop│                    │   (fd + rbuf +   │    │   
               │ (epoll /  │ ◄────────────────  │   wbuf + parser) │    │   
               │  kqueue / │    wake (pipe)     └──────────────────┘    │   
               │  IOCP)    │                                            │   
               └─────┬─────┘                                            │   
                     │ complete frame                                   │   
                     ▼                                                  │   
               ┌───────────┐                                            │   
               │ Command   │── SYNC handler ──► execute inline          │   
               │ Dispatch  │                                            │   
               │ Table     │── ASYNC handler ─► Job Queue ──┐           │   
               └─────▲─────┘                                │           │   
                     │                                      ▼           │   
               ┌─────┴─────┐                         ┌─────────────┐    │   
               │  Plugin   │                         │ Thread Pool │    │   
               │  Registry │                         │ (N workers) │    │   
               │ (dlopen'd │                         └──────┬──────┘    │   
               │ .so/.dll) │                                │ result    │   
               └─────▲─────┘                      write wbuf, wake EL   │   
                     │                                                  │   
               ┌─────┴─────┐      ┌───────────┐                         │   
               │  Config   │      │  Metrics  │                         │   
               │ (runtime) │      │ (atomics) │◄── STATS cmd            │   
               └─────┬─────┘      └─────┬─────┘                         │   
                     │                  │                               │   
                     └────────┬─────────┘                               │   
                              ▼                                         │   
                         Admin socket                                   │   
                       (127.0.0.1:9090)                                 │   
                                                                        │   
 SIGINT/SIGTERM ──► g_shutdown flag ──► graceful drain ──► exit         │   
                     └──────────────────────────────────────────────────┘   
```