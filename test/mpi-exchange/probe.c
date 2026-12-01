/* Profile the C entry points and the PMPI calls used by Open MPI's Fortran bindings. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <inttypes.h>
#include <mpi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { OTHER, PRESSURE, ADI, BOUNDARY, COARSE, STAGES };
static const char *phases[] = {"other", "pressure", "adi", "boundary", "pressure_coarse_solve"};
enum {
    Isend, Irecv, Send, Recv, Sendrecv, Wait, Waitall, Allreduce, Allgather, Reduce, Bcast,
    Barrier, Reduce_scatter_block, Win_sync, SHARED_ALL, SHARED_PEER, ADI_FACE, STAGE_TIME, OPERATIONS
};
static const char *names[] = {
    "Isend", "Irecv", "Send", "Recv", "Sendrecv", "Wait", "Waitall", "Allreduce", "Allgather",
    "Reduce", "Bcast", "Barrier", "Reduce_scatter_block", "Win_sync",
    "shared_all", "shared_peer", "adi_face", "stage_elapsed"
};
struct counter { uint64_t calls, sends, bytes, ns; };
static struct counter totals[STAGES][OPERATIONS];
static _Thread_local int stage, nested;
static _Thread_local uint64_t stage_start;

uint64_t lmn_clock(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000 + t.tv_nsec;
}

int lmn_set_stage(int next) {
    int previous = stage;
    uint64_t now = lmn_clock();
    if (previous != OTHER) {
        totals[previous][STAGE_TIME].ns += now - stage_start;
        totals[previous][STAGE_TIME].calls++;
    }
    stage = next;
    stage_start = now;
    return previous;
}

void lmn_phase_(const int *next) { lmn_set_stage(*next); }

void lmn_shared_end(uint64_t start, int peer) {
    struct counter *c = &totals[stage][peer ? SHARED_PEER : SHARED_ALL];
    c->ns += lmn_clock() - start;
    c->calls++;
}

void lmn_shared_face(size_t bytes) {
    totals[stage][ADI_FACE].bytes += bytes;
    totals[stage][ADI_FACE].calls++;
}

static void record_send(struct counter *c, int dest, int count, MPI_Datatype datatype) {
    if (dest != MPI_PROC_NULL && count > 0) {
        int size;
        PMPI_Type_size(datatype, &size);
        c->sends++;
        c->bytes += (uint64_t)count * size;
    }
}

#define TRACE(name, signature, args, outgoing)                                            \
    int MPI_##name signature {                                                            \
        static __typeof__(&MPI_##name) real;                                              \
        if (!real) real = dlsym(RTLD_NEXT, "PMPI_" #name);                                \
        if (!real) abort();                                                               \
        if (nested) return real args;                                                     \
        nested = 1;                                                                       \
        uint64_t start = lmn_clock();                                                     \
        int result = real args;                                                           \
        uint64_t elapsed = lmn_clock() - start;                                           \
        struct counter *c = &totals[stage][name];                                         \
        c->calls++;                                                                       \
        c->ns += elapsed;                                                                 \
        if (result == MPI_SUCCESS) { outgoing; }                                          \
        nested = 0;                                                                       \
        return result;                                                                    \
    }                                                                                     \
    extern __typeof__(MPI_##name) PMPI_##name __attribute__((alias("MPI_" #name)));

TRACE(Isend, (const void *b, int n, MPI_Datatype dt, int dest, int tag, MPI_Comm comm, MPI_Request *r),
      (b, n, dt, dest, tag, comm, r), record_send(c, dest, n, dt))
TRACE(Irecv, (void *b, int n, MPI_Datatype dt, int src, int tag, MPI_Comm comm, MPI_Request *r),
      (b, n, dt, src, tag, comm, r), (void)0)
TRACE(Send, (const void *b, int n, MPI_Datatype dt, int dest, int tag, MPI_Comm comm),
      (b, n, dt, dest, tag, comm), record_send(c, dest, n, dt))
TRACE(Recv, (void *b, int n, MPI_Datatype dt, int src, int tag, MPI_Comm comm, MPI_Status *s),
      (b, n, dt, src, tag, comm, s), (void)0)
TRACE(Sendrecv, (const void *b, int n, MPI_Datatype dt, int dest, int tag, void *out, int rn,
                 MPI_Datatype rt, int src, int rtag, MPI_Comm comm, MPI_Status *s),
      (b, n, dt, dest, tag, out, rn, rt, src, rtag, comm, s), record_send(c, dest, n, dt))
TRACE(Wait, (MPI_Request *r, MPI_Status *s), (r, s), (void)0)
TRACE(Waitall, (int n, MPI_Request r[], MPI_Status s[]), (n, r, s), (void)0)
TRACE(Allreduce, (const void *b, void *out, int n, MPI_Datatype dt, MPI_Op op, MPI_Comm comm),
      (b, out, n, dt, op, comm), (void)0)
TRACE(Allgather, (const void *b, int n, MPI_Datatype dt, void *out, int rn, MPI_Datatype rt, MPI_Comm comm),
      (b, n, dt, out, rn, rt, comm), (void)0)
TRACE(Reduce, (const void *b, void *out, int n, MPI_Datatype dt, MPI_Op op, int root, MPI_Comm comm),
      (b, out, n, dt, op, root, comm), (void)0)
TRACE(Bcast, (void *b, int n, MPI_Datatype dt, int root, MPI_Comm comm), (b, n, dt, root, comm), (void)0)
TRACE(Barrier, (MPI_Comm comm), (comm), (void)0)
TRACE(Reduce_scatter_block, (const void *b, void *out, int n, MPI_Datatype dt, MPI_Op op, MPI_Comm comm),
      (b, out, n, dt, op, comm), (void)0)
TRACE(Win_sync, (MPI_Win win), (win), (void)0)

__attribute__((destructor)) static void save_counters(void) {
    const char *rank = getenv("OMPI_COMM_WORLD_RANK");
    if (!rank) return;
    char path[80];
    snprintf(path, sizeof(path), "exchange-%s.tsv", rank);
    FILE *f = fopen(path, "w");
    if (!f) { perror(path); return; }
    fprintf(f, "stage\toperation\tcalls\tsends\tbytes\tns\n");
    for (int s = 0; s < STAGES; s++) {
        for (int o = 0; o < OPERATIONS; o++) {
            struct counter c = totals[s][o];
            if (c.calls)
                fprintf(f, "%s\t%s\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",
                        phases[s], names[o], c.calls, c.sends, c.bytes, c.ns);
        }
    }
    fclose(f);
}
