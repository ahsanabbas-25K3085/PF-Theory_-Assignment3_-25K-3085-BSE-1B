#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int main(void)
 {
    int capacity, Q,i,qi;
    if (scanf("%d %d", &capacity, &Q) != 2) return 0;

    int *ids = malloc(sizeof(int) * capacity);
    int *pop = malloc(sizeof(int) * capacity);
    long long *lastAccess = malloc(sizeof(long long) * capacity);
    if (!ids || !pop || !lastAccess) { perror("malloc"); return 1; }

    for (i = 0; i < capacity; ++i)
	 {
        ids[i] = -1;
        pop[i] = 0;
        lastAccess[i] = -1;
    }

    long long globalCounter = 0;

    for (qi = 0; qi < Q; ++qi) 
	{
        char op[10];
        if (scanf("%s", op) != 1) break;
        if (strcmp(op, "ADD") == 0)
		 {
            int x, y;
            scanf("%d %d", &x, &y);
            int idx = -1;
            for (i = 0; i < capacity; ++i) if (ids[i] == x) { idx = i; break; }
            globalCounter++;
            if (idx != -1) {
                pop[idx] = y;
                lastAccess[idx] = globalCounter;
            } 
			else
			 {
        
                int i, empty = -1;
                for (i = 0; i < capacity; ++i) if (ids[i] == -1) { empty = i; break; }
                if (empty != -1) {
                    ids[empty] = x; pop[empty] = y; lastAccess[empty] = globalCounter;
                }
				 else 
				 {
                
                    long long minAccess = LLONG_MAX; int evict = -1;
                    for (i = 0; i < capacity; ++i) {
                        if (lastAccess[i] < minAccess) { minAccess = lastAccess[i]; evict = i; }
                    }
                
                    ids[evict] = x; pop[evict] = y; lastAccess[evict] = globalCounter;
                }
            }
        }
		 else if (strcmp(op, "ACCESS") == 0) 
		 {
            int i,x;
            scanf("%d", &x);
            int idx = -1;
            for (i = 0; i < capacity; ++i) if (ids[i] == x) { idx = i; break; }
            if (idx == -1)
			 {
                printf("-1\n");
            } else {
                globalCounter++;
                lastAccess[idx] = globalCounter;
                printf("%d\n", pop[idx]);
            }
        } 
		else 
		{
            
            char buffer[256];
            fgets(buffer, sizeof(buffer), stdin);
        }
    }

    free(ids); free(pop); free(lastAccess);
    return 0;
}

