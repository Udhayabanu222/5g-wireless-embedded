#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

uint8_t g_arr[5] = {7,3,5,6,2};

typedef struct desc{
  uint8_t rnti;
  uint8_t priority;
}descMac;
 
descMac g_sarr[5]= {{1,9},{2,8},{3,7},{4,6},{5,2}};

void sorting (uint8_t *ptr, size_t len)
{
  for(uint8_t i = 0; i < len; i++)
  {
    for(uint8_t j = i+1; j < len; j++)
    {
      if(ptr[i] > ptr[j])
      {
        uint8_t temp = ptr[i];
        ptr[i] = ptr[j];
        ptr[j] = temp;
      }
    }
      //printf(" Sorted %u, %u, %u, %u, %u \n", g_arr[0], g_arr[1], g_arr[2], g_arr[3], g_arr[4]);

  }
  return;
}

void sortingStr (descMac *ptr,size_t len)
{
  for(uint8_t i = 0; i < len; i++)
  {
    for(uint8_t j = i+1; j < len; j++)
    {
      if(ptr[i].priority > ptr[j].priority)
      {
        descMac temp;
        temp.priority = ptr[i].priority;
        ptr[i].priority = ptr[j].priority;
        ptr[j].priority = temp.priority;
        
        temp.rnti = ptr[i].rnti;
        ptr[i].rnti = ptr[j].rnti;
        ptr[j].rnti = temp.rnti;
      }
    }
      //printf(" Sorted [%u  %u] , [%u  %u], [%u  %u], [%u  %u], [%u  %u] \n", ptr[0].rnti, ptr[0].priority, ptr[1].rnti, ptr[1].priority, ptr[2].rnti, ptr[2].priority, ptr[3].rnti, ptr[3].priority, ptr[4].rnti, ptr[4].priority);

  }
  return;
}

int main(void)
{
  printf(" Unsorted %u, %u, %u, %u, %u \n", g_arr[0], g_arr[1], g_arr[2], g_arr[3], g_arr[4]);
  sorting(&g_arr[0], 5);
  printf(" Sorted %u, %u, %u, %u, %u \n", g_arr[0], g_arr[1], g_arr[2], g_arr[3], g_arr[4]);

  descMac *ptr = &g_sarr[0];
        printf(" Unsorted [%u  %u] , [%u  %u], [%u  %u], [%u  %u], [%u  %u] \n", ptr[0].rnti, ptr[0].priority, ptr[1].rnti, ptr[1].priority, ptr[2].rnti, ptr[2].priority, ptr[3].rnti, ptr[3].priority, ptr[4].rnti, ptr[4].priority);
  sortingStr(&g_sarr[0], 5);
        printf(" Sorted [%u  %u] , [%u  %u], [%u  %u], [%u  %u], [%u  %u] \n", ptr[0].rnti, ptr[0].priority, ptr[1].rnti, ptr[1].priority, ptr[2].rnti, ptr[2].priority, ptr[3].rnti, ptr[3].priority, ptr[4].rnti, ptr[4].priority);
  return 0;
}
