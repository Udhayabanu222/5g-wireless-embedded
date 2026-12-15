#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>

#define MAX_UES 4

typedef struct {
    uint16_t rnti;
    uint16_t requested_prbs; /* PRBs needed to empty UE buffer */
    uint16_t allocated_prbs; /* Output: PRBs granted by scheduler in this slot */
    uint8_t  priority;       /* 1 = highest priority, 16 = lowest */
} ue_sched_ctx_t;

/**
 * Priority-Based Greedy PRB Scheduler:
 * Allocates up to `total_cell_prbs` across `num_ues` UEs in strict `priority` order
 * (lowest `priority` number goes first; ties broken by smaller array index).
 * Each UE gets `min(ue->requested_prbs, remaining_prbs)`.
 *
 * @return Total PRBs allocated across all UEs.
 */

 int compare_func_ptr(const void *buff1, const void*buff2)
 {
  const ue_sched_ctx_t * ue1 = (const ue_sched_ctx_t *)buff1;
    const ue_sched_ctx_t * ue2 = (const ue_sched_ctx_t *)buff2;

    if(ue1->priority < ue2->priority) return -1;
    if(ue1->priority > ue2->priority) return 1;
    else return 0;
 }

uint16_t schedule_dl_prbs(ue_sched_ctx_t *ues, size_t num_ues, uint16_t total_cell_prbs) {
    /* TODO: Implement greedy priority scheduling without mutating input order if possible,
     * or by picking the highest-priority unscheduled UE each iteration (O(N^2) is totally
     * fine and clean for small N, or sort a local index array).
     */
     uint16_t used_prb = 0;
     uint16_t remaining_prb = total_cell_prbs;

     

     if ((num_ues == 0) || (remaining_prb == 0) || (ues == NULL)) return 0;

     qsort(ues, num_ues, sizeof(ue_sched_ctx_t), compare_func_ptr);

     uint16_t i = 0;
     while ((remaining_prb > 0) && (num_ues > i))
     {
          // decide full grant or partial grant
          ues[i].allocated_prbs = (ues[i].requested_prbs > remaining_prb) ? remaining_prb : ues[i].requested_prbs;

          remaining_prb -= ues[i].allocated_prbs;
          used_prb += ues[i].allocated_prbs;
          
          printf("UE RNTI 0x%04X, UsedPRB %u, remianing PRB %u, Allocated PRB %u \n", ues[i].rnti,used_prb, remaining_prb, ues[i].allocated_prbs);
          i++;

     }
     return used_prb;

}

int main(void) {
    ue_sched_ctx_t ues[MAX_UES] = {
        { .rnti = 0x1001, .priority = 5, .requested_prbs = 40, .allocated_prbs = 0 },
        { .rnti = 0x1002, .priority = 1, .requested_prbs = 30, .allocated_prbs = 0 },
        { .rnti = 0x1003, .priority = 3, .requested_prbs = 50, .allocated_prbs = 0 },
        { .rnti = 0x1004, .priority = 8, .requested_prbs = 20, .allocated_prbs = 0 }
    };

    /* Total budget = 100 PRBs:
     * 1st: RNTI 0x1002 (prio 1) gets 30 PRBs (70 left)
     * 2nd: RNTI 0x1003 (prio 3) gets 50 PRBs (20 left)
     * 3rd: RNTI 0x1001 (prio 5) gets 20 PRBs (0 left, partial grant!)
     * 4th: RNTI 0x1004 (prio 8) gets  0 PRBs
     */
    uint16_t used = schedule_dl_prbs(ues, MAX_UES, 100);

    assert(used == 100);
    assert(ues[1].allocated_prbs == 30);
    assert(ues[2].allocated_prbs == 50);
    assert(ues[0].allocated_prbs == 20);
    assert(ues[3].allocated_prbs == 0);

    printf("SCHEDULER DRILL PASSED! Total PRBs used = %u\n", used);
    return 0;
}
