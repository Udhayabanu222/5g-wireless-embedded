#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

int main(void)
{
  uint32_t val = 165;
  uint32_t temp = val;
  uint32_t count = 0, num_bit = 0; 
  /*
  while(val>0)
  {
    num_bit++;
    if ((val & 0x1u) == 1) count++;
    val = val >> 1;

  }
*/
 
  val = 165;
  uint32_t i;
  num_bit = 32 - __builtin_clz(val);
  printf("Num bit %u \n", num_bit);

  for(i= 0; i < num_bit; i++)
  {
    if((val & (0x1u << i)) != 0)
    { count++;
    }
    else {
    
      printf(" bit map is zero Idx %d \n", i);
    
    }
  }
 printf("num of 1's bitmap set in that value is %u, Val %u \n", count, temp);
  val = 165;
  count = 0;
  while(val > 0)
  {
    val &= (val - 1);
count++;
  }
printf("num of 1's bitmap set in that value is %u, Val %u \n", count, temp);
}
