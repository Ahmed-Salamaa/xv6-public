#include "types.h"
#include "stat.h"
#include "user.h"

lock_t mylock;
int shared_counter = 0;

const int N = 10000 ;

void worker(void *arg1, void *arg2) {
    int id = (int)arg1;
    int i;
    
    // Each thread increments the counter 10,000 times
    for (i = 0; i < N; i++) {
        lock_acquire(&mylock);
        shared_counter++;
        lock_release(&mylock);
    }
    
    printf(1, "Thread %d finished!\n", id);
    
    // Threads MUST call exit() because we gave them a fake return address!
    exit();
}

int main(void) {
    printf(1, "Starting thread test...\n");

    // 1. Initialize our ticket lock
    lock_init(&mylock);

    // 2. Spawn two threads
    int pid1 = thread_create(worker, (void*)1, 0);
    int pid2 = thread_create(worker, (void*)2, 0);

    if (pid1 < 0 || pid2 < 0) {
        printf(1, "Failed to create threads!\n");
        exit();
    }

    // 3. Wait for both threads to finish
    thread_join();
    thread_join();

    // 4. Verify the result
    printf(1, "Final counter value: %d (Expected: %d)\n", shared_counter , N * 2 );

    if (shared_counter == N * 2 ) {
        printf(1, "SUCCESS! Ticket locks and threads are working.\n");
    } else {
        printf(1, "FAILURE! Race condition detected.\n");
    }

    exit();
}
