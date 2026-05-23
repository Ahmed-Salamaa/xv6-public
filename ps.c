#include "types.h"
#include "stat.h"
#include "user.h"
#include "pstat.h"

int main(int argc, char *argv[])
{

    struct pstat ps;
    int i;

    if(getpinfo(&ps) < 0){
        printf(2, "getpinfo: failed\n");
        exit();
    }

    printf(1, "PID\tINUSE\tTIX\tTICKS\n");

    for(i = 0; i < NPROC; i++){
        if(ps.inuse[i] == 0)
            continue;
        printf(1, "%d\t%d\t%d\t%d\n",
               ps.pid[i], ps.inuse[i], ps.tickets[i], ps.ticks[i]);
    }
    

    exit();
}