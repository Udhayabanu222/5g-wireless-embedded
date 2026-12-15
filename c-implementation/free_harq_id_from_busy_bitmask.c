#include <stdint.h>
#include <stdio.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

#define MAX_HARQ_PROCESS 4
#define MAX_HARQ_PROCESS_MASK 0xf

uint16_t g_harq_id_busy_mask = 0;

int16_t allocate_harq_id(uint16_t *busy_harq_mask)
{
  uint16_t temp_busy_harq = (uint16_t) *busy_harq_mask;
  uint16_t i = 0;

  if(*busy_harq_mask == MAX_HARQ_PROCESS_MASK) 
  {
    printf("ALL HARQ is busy ERROR 0b%08b\n", MAX_HARQ_PROCESS_MASK);
    return -1;
  }

  while(i < MAX_HARQ_PROCESS)
  {
    if((temp_busy_harq & (0x1u << i)) != 0)
    {
      //printf("HARQ ID %u is busy \n", i);
    }
    else
    {
      *busy_harq_mask |= (uint16_t)(0x1u << i);
      printf(" HARQ ID %u is Allocated; Current Busy mask 0b%08b \n", i, g_harq_id_busy_mask);
      return i;
    }
    i++;
  }
  return 0;
}

int16_t free_harq_id (uint16_t harq_id)
{
  if(harq_id >= MAX_HARQ_PROCESS) return -1;

 // printf(" HARQ BIT MASK current 0b%08b \n", g_harq_id_busy_mask);
  if(((0x1u << harq_id) & g_harq_id_busy_mask) == 0)
  {
    printf("HARQ ID %u is alredy freed ERRRO \n", harq_id);
     return -1; //already freed
  }
  else
   {
     g_harq_id_busy_mask &= (uint16_t)(~(uint16_t)(0x1 << harq_id));
     printf(" HARQ BIT MASK after free Id %u  -  0b%08b \n", harq_id, g_harq_id_busy_mask);
     return 0;
   }
}
int main(void)
{

  int16_t harq_id = 0;
  harq_id = allocate_harq_id(&g_harq_id_busy_mask);
   harq_id = allocate_harq_id(&g_harq_id_busy_mask);
    harq_id = allocate_harq_id(&g_harq_id_busy_mask);
     harq_id = allocate_harq_id(&g_harq_id_busy_mask);
 printf("Last Allocated HARQ ID %u  \n", harq_id);
  free_harq_id(harq_id);
   harq_id = allocate_harq_id(&g_harq_id_busy_mask);
    harq_id = allocate_harq_id(&g_harq_id_busy_mask);

}
