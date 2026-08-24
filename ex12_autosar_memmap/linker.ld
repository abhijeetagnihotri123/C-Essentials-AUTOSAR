MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text*)
    *(.rodata*)
  } > FLASH

  .appl_code : { *(.appl_code) } > FLASH
  .appl_const : { *(.appl_const) } > FLASH

  .appl_code_fast : { *(.appl_code_fast) } > RAM

  .bss :
  {
    *(.bss*)
    *(.appl_bss)
  } > RAM
}
