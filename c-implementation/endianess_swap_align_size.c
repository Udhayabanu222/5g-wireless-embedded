#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

  uint32_t align_up_pow2(uint32_t size, uint32_t align)
  {
   uint8_t modulo = (size & (align-1)); //not aligned
   if(modulo != 0)
   {
    size += (align - modulo);
   }

   uint32_t temp = (size+align-1) & (~(align-1));
   return temp;
  }



int main(void)
{

  uint32_t little_end = 0x12345678;
  uint32_t big_end = 0;
  uint8_t bit_offset = 0, temp= 0;
  uint8_t mask = 0;

  mask = (uint8_t)((0x1u << 8) - 1); //0xff

  for (uint8_t i = 0; i < 32; i += 8) 
  {
  temp = (little_end >> i) & mask;
  big_end |= (uint32_t)(temp << (24 - i));
  }
  printf("Little endian 0x%x \n", little_end);
  printf("Big 0x%x \n", big_end);
  printf(" Size %u Align %u, updated size %u", 3, 4, align_up_pow2(3, 4));
  
}
