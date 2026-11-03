# `hello-jobstep` – training cluster version

This is the CPU-only version of `hello-jobstep` for the HLRS **training cluster**.
The Hunter (GPU) version is in the [top-level folder](../README.md).

The program tests process and thread binding. It prints the hardware thread ID that each MPI rank and OpenMP thread runs on.

## About the training cluster

| Node type | CPU | Cores | Memory |
|-----------|-----|-------|--------|
| `node_type=skl` | 2x Xeon Gold 6138 @ 2.0GHz (Skylake) | 40 (2 x 20) | 192 GB |

* Nodes are **shared**: you only get them through the `smp` queue, and up to 4 jobs run on one node at the same time.
* **MPI between nodes does not work.** A single MPI run must stay on one node; the jobscript starts one `mpirun` per node instead.

## Compiling

Load the compiler and MPI modules:
```
module load gcc
module load openmpi
```

## Setting Up the Tunnel

Choose a port number between **10000 and 60000** and connect:

```bash
local> MY_PROXY_PORT=XXXXX
local> ssh -R localhost:$MY_PROXY_PORT \
           -i ~/.ssh/HLRS_cs_XXXXXXXX \
           training.hlrs.de
```

The tunnel stays open as long as your SSH session is open.
Close the session when you are done.

## Using the Tunnel: Proxy Variables

On the training cluster, set the proxy environment variables using the same port:

```bash
training> MY_PROXY_PORT=XXXXX
training> export https_proxy=socks5://localhost:$MY_PROXY_PORT
training> export http_proxy=$https_proxy
```

### Clone and build

```
$ git clone https://github.com/jordan-hlrs/hello-cluster.git
$ cd hello-cluster/training
Inside jobscript.pbs, change <your email> to your email to get notified about job start and end.
$ make
```

## Usage

You should develop and build your projects inside your $HOME but run your program inside your workspace.
A typical workflow would be:

### 1. One-time setup: if the workspace doesn't exist yet:
ws_allocate hello_exercise 7
ln -s $(ws_find hello_exercise) $HOME/hello_exercise

### 1. (alternative) if the workspace already exists, check remaining time:
ws_list -s hello_exercise
#### if it's running low, extend it (max duration is 60):
ws_extend hello_exercise 7

### 2. Development cycle (repeat as needed)
cd $HOME/hello-cluster/training
#### ... edit source ...
make

### 3. Deploy
cp -r build $HOME/hello_exercise/hello-cluster-training

### 4. Submit
cd $HOME/hello_exercise/hello-cluster-training
qsub jobscript.pbs

The job uses **2 full nodes**: on each node 2 MPI ranks (one per socket) with 20 OpenMP threads each.
Because MPI between nodes does not work on this cluster, the jobscript starts **one separate `mpirun` per node**.
So the MPI ranks are numbered 0-1 on each node, and ranks on different nodes cannot talk to each other.

To change the layout, edit `select`, `mpiprocs` and `ompthreads` in `jobscript.pbs` and keep `PPN` and `OMP_NUM_THREADS` in sync.
Keep `mpiprocs x ompthreads = ncpus = 40`.

Example output (sorted by node, then rank, then thread):
```
MPI 000 - OMP 000 - HWT 000 - Node <node1>
MPI 000 - OMP 001 - HWT 001 - Node <node1>
...
MPI 000 - OMP 019 - HWT 019 - Node <node1>
MPI 001 - OMP 000 - HWT 020 - Node <node1>
...
MPI 001 - OMP 019 - HWT 039 - Node <node1>
MPI 000 - OMP 000 - HWT 000 - Node <node2>
...
MPI 001 - OMP 019 - HWT 039 - Node <node2>
```

### Explanation of Reported IDs

| ID     | Description                                              |
|:------:|----------------------------------------------------------|
| `MPI`  | MPI rank ID                                              |
| `OMP`  | OpenMP thread ID                                         |
| `HWT`  | CPU hardware thread the MPI rank or OpenMP thread ran on |
| `Node` | Compute node the MPI rank or OpenMP thread ran on        |
