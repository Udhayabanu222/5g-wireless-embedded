#include <stdio.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

#include <stdbool.h>
#include <stdint.h>
#include <assert.h>
#include <sys/types.h>

/* recent packet reception tracking Task (6 lines in CoderPad): Write a function that shifts the window left by 1 slot for each new TTI, records ack (1 = ACK, 0 = NACK) at bit 0, and returns true if at least 3 of the last 4 slots were ACKs (a quick Link Adaptation health check!).*/

uint32_t g_recent_pkt_32bit_mask = 0;

bool recent_pkt_received (uint8_t harq_status, uint8_t last_n_slot, uint8_t atlst_n_slot_ack)
{
    g_recent_pkt_32bit_mask <<= 0x1u;
    g_recent_pkt_32bit_mask |= (uint32_t)(harq_status & 0x1u);

    //check last 4 slot
    uint32_t mask = (uint32_t) (0x1u << last_n_slot) - 1; //gives bitmask like 1111

    uint32_t recent = g_recent_pkt_32bit_mask & mask;
    if(__builtin_popcount (recent) >= atlst_n_slot_ack) return true;
    //if(((g_recent_pkt_32bit_mask & mask) ^ mask) == 0) return true;
    else return false;
}

/**
 * Returns true if (inst_rate_a / avg_rate_a) > (inst_rate_b / avg_rate_b)
 * using overflow-safe integer math (assume avg_rate_a > 0 and avg_rate_b > 0).
 */
bool is_ue_a_better_pf(uint32_t inst_rate_a, uint32_t avg_rate_a,
                       uint32_t inst_rate_b, uint32_t avg_rate_b)
{
  if((avg_rate_a !=0) && (avg_rate_b != 0))
  {
    if (((uint64_t)inst_rate_a * avg_rate_b) > ((uint64_t)inst_rate_b * avg_rate_a)) return true;
  }
  return false;
}
int main(void)
{
  printf("Is UE A having high Proportional fair  %u \n ",is_ue_a_better_pf (2000000000u, 1000000000u, 1500000000u, 1000000000u));
  
  printf(" Last %u num of slot has at least 2 ACK? %u \n", 4, recent_pkt_received(1, 4, 2));
  printf("g_recent pkt bitmap 0b%032b \n", g_recent_pkt_32bit_mask);

  printf(" Last %u num of slot has at least 2 ACK? %u  \n", 4, recent_pkt_received(1, 4, 2));
  printf("g_recent pkt bitmap 0b%032b \n", g_recent_pkt_32bit_mask);
    
  printf(" Last %u num of slot has at least 3 ACK? %u  \n", 4, recent_pkt_received(1, 4, 3));
  printf("g_recent pkt bitmap 0b%032b \n", g_recent_pkt_32bit_mask);

  printf(" Last %u num of slot has ACK? %u  \n", 4, recent_pkt_received(1, 4, 3));
  printf("g_recent pkt bitmap 0b%032b \n", g_recent_pkt_32bit_mask);
  return 0;
}
