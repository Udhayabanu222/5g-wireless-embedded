	#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>


/* only main should be in this file, to make all other functions in the project
testable by Check.  in order to test main(), use a whole program testing framework
like Autotest.
*/

/**
 * Reverses the 8 bits of `b` (MSB <-> LSB).
 * Example: 0xB0 (0b10110000) -> 0x0D (0b00001101)
 */
uint8_t reverse_bits_u8(uint8_t b);
/**
 * Reverses the 8 bits of `b` (MSB <-> LSB).
 * Example: 0xB0 (0b10110000) -> 0x0D (0b00001101)
 */
uint8_t reverse_bits_u8(uint8_t b)
{
  uint8_t reverse_order = 0;
  uint8_t mask = 0;
  for(int i = 0; i < 8; i++)
  {
     mask = (uint8_t) ((b >> i) & 0x1U);
     reverse_order |= (mask << (7-i));
  }
  return reverse_order;
}

/**
 * Replaces `width` bits starting at `start_bit` inside `reg_val` with the
 * lowest `width` bits of `field_val`, leaving all other bits untouched.
 */
uint32_t write_reg_field(uint32_t reg_val, uint8_t start_bit,
                         uint8_t width, uint32_t field_val);

/**
 * Replaces `width` bits starting at `start_bit` inside `reg_val` with the
 * lowest `width` bits of `field_val`, leaving all other bits untouched.
 */
uint32_t write_reg_field(uint32_t reg_val, uint8_t start_bit,
                         uint8_t width, uint32_t field_val)
{
/*
  uint32_t mask_val = 0;

  for(uint8_t i = 0; i < width; i++)
  {
    mask_val = ((reg_val >> i) & 0x1u);
    field_val &= (~(mask_val << (start_bit+i)));
    field_val |= (mask_val << (start_bit+i));
  }
  return field_val;
*/

 uint32_t mask = (width >= 32) ? 0xffffffffU : ((0x1u << width) - 1);
 reg_val &= (~(mask << start_bit));
 field_val &= mask;
 reg_val |= (field_val << start_bit);

 return reg_val;
}

int32_t read_field_val (uint32_t reg_val, uint8_t start_bit, uint8_t width)
{
  if((width == 0) || (start_bit >=32)) return -1;
  uint32_t field_val = ((reg_val >> start_bit) & ((0x1U << width) - 1));
  return field_val;
}
int main(void)
{
  uint8_t rev = 234, temp = 0;
  printf(" Actual bit 0b%08b \n", rev);
  temp = reverse_bits_u8(rev);
  printf(" Reverse order bit 0b%08b \n", temp);

  uint32_t reg_val = 0x5603ff08;
  uint32_t field_val = 0x15;
  printf(" Old Reg val current 0b%032b \n", reg_val);
  uint32_t new_field_val = write_reg_field(reg_val, 7, 5, field_val);
  printf(" New reg val current 0b%032b \n", new_field_val);
  printf(" REturn field val 0b%032b \n", read_field_val(new_field_val, 7, 5));
}
